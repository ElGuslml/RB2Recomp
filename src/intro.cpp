// rb2 - skipping the intro (rb2_skip_intro; docs/intro.md).
//
// Before the title the game shows, while App::App (sub_821D08C8) loads, four logos (a C++ Splash: ESRB, MTV Games,
// Harmonix, EA; each `ui/splash/startup_*.milo` drawn as a still frame), each for at least ui.dta's `min_splash_time`, 3
// s: Splash's WaitForMinTime (sub_822B6BF0, called only by its Show and its End) spins on the time base until then. Then
// the UI's first screen, `intro_movie_screen`, plays the intro cinematic (`intro_movie_panel`, a MoviePanel;
// config/videos.dta's `intro`, rb2_cinematic.bik, 97.8 s) and goes to the title (`splash_screen`) on its panel's
// `movie_done`, or when Start or A is pressed (the same goto). Together about two minutes.
//
// With rb2_skip_intro:
// - the logos' minimum time is not waited for (what the developers' `fast` option does, without its skipped preloads):
//   each logo stays as long as the loading after it;
// - the cinematic is seen as ended once its screen is up: MoviePanel::Poll (sub_825687C8, r3 the panel) asks its movie
//   whether it plays (sub_82618F28 at 0x8256880C) and, on 0 with no transition in TheUI (+40 at 0x82A62FA8), runs the
//   panel's `movie_done`: the path of the movie's own end and of a press of Start. The answer is made 0 once, for the
//   panel named `intro_movie_panel` (its Hmx::Object is a virtual base: panel + 4 + [[panel + 4] + 4], its name at +24),
//   only while TheUI has no transition (a `movie_done` during one would be lost).

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <cstdint>
#include <cstring>

REXCVAR_DEFINE_BOOL(rb2_skip_intro, false, "RB2",
                    "Skip the intro: the logos end as soon as the game has loaded and the intro cinematic is not "
                    "played, so the title screen comes right away; false = as on the console");

namespace {

constexpr uint32_t kTheUITransition = 0x82A62FA8;
constexpr uint32_t kObjectName = 24;
constexpr char kIntroPanel[] = "intro_movie_panel";

bool g_cinematic_pending = true;          // main thread
thread_local bool t_intro_panel_polling = false;

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

bool IsIntroPanel(const uint8_t* base, uint32_t panel) {
  const uint32_t vbtable = Load32(base, panel + 4);
  if (vbtable == 0) return false;
  const uint32_t object = panel + 4 + Load32(base, vbtable + 4);
  const uint32_t name = Load32(base, object + kObjectName);
  return name != 0 && std::memcmp(base + name, kIntroPanel, sizeof(kIntroPanel)) == 0;
}

}  // namespace

REX_EXTERN(__imp__sub_822B6BF0);
REX_EXTERN(__imp__sub_825687C8);
REX_EXTERN(__imp__sub_82618F28);

// Splash::WaitForMinTime (r3 the splash): the logos' minimum time.
REX_HOOK_RAW(sub_822B6BF0) {
  if (REXCVAR_GET(rb2_skip_intro)) return;
  __imp__sub_822B6BF0(ctx, base);
}

// MoviePanel::Poll (r3 the panel).
REX_HOOK_RAW(sub_825687C8) {
  const bool skip = g_cinematic_pending && REXCVAR_GET(rb2_skip_intro) && Load32(base, kTheUITransition) == 0 &&
                    IsIntroPanel(base, ctx.r3.u32);
  t_intro_panel_polling = skip;
  __imp__sub_825687C8(ctx, base);
  t_intro_panel_polling = false;
}

// The movie wrapper's Poll (r3 the wrapper): 1 while the movie plays or loads, 0 when it has ended.
REX_HOOK_RAW(sub_82618F28) {
  if (t_intro_panel_polling) {
    t_intro_panel_polling = false;
    g_cinematic_pending = false;
    ctx.r3.u64 = 0;
    REXLOG_INFO("[intro] the intro cinematic skipped (rb2_skip_intro)");
    return;
  }
  __imp__sub_82618F28(ctx, base);
}
