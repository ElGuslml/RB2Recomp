// rb2 - the guitar's effects without a Rock Band guitar (docs/guitar-effects.md).
//
// A Rock Band guitar has a five-way switch that picks the sound effect on its track during a song: wah, flanger, delay
// (echo), chorus, or none. The game reads it in sub_825BD500(joypad manager, the player's user), called by the guitar
// player's per-frame part (sub_825DBFA0; for guitar and bass, unless the mode sets disable_guitar_fx or
// practice_mode_fx). It returns -1 unless the controller's type is one of joypad.dta's five_way_controllers
// (strat_xbox, strat_xbox_rb2, hx_guitar_ps3: Harmonix's guitars); else the left trigger, where those guitars give
// the switch (JoypadData+28, 0..1), times 30, through a table: 0-4 wah (0), 7-10 flanger (1), 13-18 delay (2), 19-22
// chorus (3), 25-29 none (4), -1 between the notches. A value other than -1 and other than the player's effect
// (player+444, 4 at a song's start) goes to sub_825D9B00, which sets the effect and its icon on the track. So with any
// other guitar, or a gamepad, the effect stays "none" for good.
//
// The hook keeps the game's answer for a Rock Band guitar and adds:
//   - rb2_guitar_fx: the effect for every guitar, instead of the guitar's switch ("switch" keeps it);
//   - rb2_guitar_fx_dpad: the D-pad's left and right step through the five effects during a song, from the one in use.
// The choice is kept per pad from song to song; a Rock Band guitar's switch, moved to another notch, takes over again.
// The D-pad: JoypadData+0, the pad's buttons in the game's numbering (sub_82484080's table at 0x8207F598: XInput's
// left 15, right 13); JoypadData = 0x82A812B8 + 104 * the pad, the pad whose user (+80) is the player's
// (sub_8247A030, the eight pads).

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <array>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>

REXCVAR_DEFINE_STRING(rb2_guitar_fx, "switch", "RB2",
                      "The guitar's sound effect in a song: switch (a Rock Band guitar's own effects switch, as on the "
                      "console; other guitars have none), wah, flanger, echo, chorus or none (for every guitar)");
REXCVAR_DEFINE_BOOL(rb2_guitar_fx_dpad, true, "RB2",
                    "The D-pad's left and right change the guitar's sound effect during a song (wah, flanger, echo, "
                    "chorus, none), with any guitar or controller");

namespace {

constexpr int kNoEffect = 4;  // The game's "none", a player's effect at a song's start.
constexpr int kEffects = 5;   // wah, flanger, delay, chorus, none.
constexpr const char* kEffectNames[kEffects] = {"wah", "flanger", "echo", "chorus", "none"};

constexpr uint32_t kJoypadData = 0x82A812B8;
constexpr uint32_t kJoypadDataSize = 104;
constexpr uint32_t kJoypadUser = 80;
constexpr uint32_t kJoypadSkipped = 0x82A8125C;  // A byte per pad, 0 for the pads sub_8247A030 looks at.
constexpr uint32_t kPads = 8;
constexpr uint32_t kButtonLeft = 1u << 15;
constexpr uint32_t kButtonRight = 1u << 13;

struct PadState {
  int chosen = -1;     // The effect the hook gives, -1: none yet (the game's own value stays).
  int last_base = -1;  // The switch's (or the launcher's) last effect.
  uint32_t buttons = 0;
  bool logged = false;
};

std::mutex g_mutex;
std::array<PadState, kPads> g_pads;

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

// sub_8247A030: the pad whose user is `user`, or -1.
int PadOf(const uint8_t* base, uint32_t user) {
  for (uint32_t i = 0; i < kPads; ++i) {
    if (base[kJoypadSkipped + i] == 0 && LoadWord(base, kJoypadData + kJoypadDataSize * i + kJoypadUser) == user) {
      return int(i);
    }
  }
  return -1;
}

// The launcher's effect: -1 for the guitar's switch.
int ChosenEffect() {
  const auto& value = REXCVAR_GET(rb2_guitar_fx);
  for (int i = 0; i < kEffects; ++i) {
    if (value == kEffectNames[i]) return i;
  }
  if (value == "delay") return 2;
  return -1;
}

}  // namespace

REX_EXTERN(__imp__sub_825BD500);

// The guitar's effects switch: r3 the joypad manager, r4 the player's user; returns the effect, or -1 (no change).
REX_HOOK_RAW(sub_825BD500) {
  const uint32_t user = ctx.r4.u32;
  __imp__sub_825BD500(ctx, base);
  const int switch_effect = int32_t(ctx.r3.u32);

  const int pad = PadOf(base, user);
  if (pad < 0) return;
  const int fixed = ChosenEffect();
  const bool dpad = REXCVAR_GET(rb2_guitar_fx_dpad);
  if (fixed < 0 && !dpad) return;  // The console's behavior.

  std::lock_guard<std::mutex> lock(g_mutex);
  PadState& state = g_pads[size_t(pad)];
  if (!state.logged) {
    state.logged = true;
    REXLOG_INFO("[guitar_fx] pad {}: {} (rb2_guitar_fx = {}, D-pad {})", pad,
                switch_effect >= 0 ? "a Rock Band guitar's effects switch" : "no effects switch the game reads",
                REXCVAR_GET(rb2_guitar_fx), dpad ? "on" : "off");
  }

  // The switch, moved to another notch, or the launcher's effect: that one.
  const int base_effect = fixed >= 0 ? fixed : switch_effect;
  if (base_effect >= 0 && base_effect != state.last_base) {
    state.chosen = base_effect;
    state.last_base = base_effect;
  }

  // The D-pad: a new press of left or right steps from the effect in use.
  const uint32_t buttons = LoadWord(base, kJoypadData + kJoypadDataSize * uint32_t(pad));
  const uint32_t pressed = buttons & ~state.buttons;
  state.buttons = buttons;
  if (dpad && (pressed & (kButtonLeft | kButtonRight))) {
    const int from = state.chosen >= 0 ? state.chosen : kNoEffect;
    const int step = (pressed & kButtonRight) ? 1 : kEffects - 1;
    state.chosen = (from + step) % kEffects;
    REXLOG_INFO("[guitar_fx] pad {}: {} (D-pad)", pad, kEffectNames[state.chosen]);
  }

  ctx.r3.s64 = state.chosen;
}
