// rb2 - autoplay: the game plays a part itself (rb2_autoplay; docs/autoplay.md, local_docs/evidence/16/debug-bots.md).
//
// Rock Band 2's autoplay is in the retail executable (the tutorials use it to demonstrate): a player's
// SetAutoPlay (vtable slot 43: GemPlayer sub_825D8FF0 for guitar, bass and drums, VocalPlayer sub_825FAD58) makes its
// beat matcher's track watchers hit every gem at its time (autoplay_accuracy 100), or the vocals score each phrase. Each
// player's config, its BandUser ([player + 136]), keeps the choice in its `autoplay` property, the byte at +176, which
// the player applies at each song's start: slot 34, GemPlayer sub_825D8E38 and VocalPlayer sub_825FA930, call
// SetAutoPlay([[this + 136] + 176]). The hooks set that byte just before, from rb2_autoplay:
// - none: left as it is (the console);
// - others: on for every player but the first one's config (BandUserMgr [0x82B0787C]'s users, a vector at +40: the
//   game's player 1 config), off for it;
// - all: on for every player.
// The players come from the band's slots (controllers joined in Quickplay's band, the microphone): with one player,
// "others" changes nothing.

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <cstdint>
#include <cstring>
#include <string>

REXCVAR_DEFINE_STRING(rb2_autoplay, "none", "RB2",
                      "Autoplay: none (as on the console), others (every player but the first one plays by itself), "
                      "all (every player, vocals included)");

namespace {

constexpr uint32_t kBandUserMgr = 0x82B0787C;
constexpr uint32_t kMgrUsers = 40;
constexpr uint32_t kPlayerBandUser = 136;
constexpr uint32_t kBandUserAutoplay = 176;

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

enum class Mode { kNone, kOthers, kAll };

Mode GetMode() {
  static const Mode mode = [] {
    const std::string value = REXCVAR_GET(rb2_autoplay);
    const Mode m = value == "all" ? Mode::kAll : value == "others" ? Mode::kOthers : Mode::kNone;
    if (m != Mode::kNone) REXLOG_INFO("[autoplay] {}", m == Mode::kAll ? "every player" : "every player but the first");
    return m;
  }();
  return mode;
}

// The index of a player's config among the band's users, or -1.
int UserIndex(const uint8_t* base, uint32_t band_user) {
  const uint32_t mgr = Load32(base, kBandUserMgr);
  if (mgr == 0) return -1;
  const uint32_t begin = Load32(base, mgr + kMgrUsers), end = Load32(base, mgr + kMgrUsers + 4);
  for (uint32_t at = begin, i = 0; at < end && i < 16; at += 4, ++i) {
    if (Load32(base, at) == band_user) return int(i);
  }
  return -1;
}

void Apply(uint8_t* base, uint32_t player, const char* part) {
  const Mode mode = GetMode();
  if (mode == Mode::kNone) return;
  const uint32_t band_user = Load32(base, player + kPlayerBandUser);
  if (band_user == 0) return;
  const int index = UserIndex(base, band_user);
  const bool on = mode == Mode::kAll || index > 0;  // not found (-1): left to the player
  if (base[band_user + kBandUserAutoplay] != uint8_t(on)) {
    REXLOG_INFO("[autoplay] player {} ({}): {}", index + 1, part, on ? "plays by itself" : "the player's");
  }
  base[band_user + kBandUserAutoplay] = on ? 1 : 0;
}

}  // namespace

REX_EXTERN(__imp__sub_825D8E38);
REX_EXTERN(__imp__sub_825FA930);

// A song starts (slot 34): GemPlayer (guitar, bass, drums) and VocalPlayer, r3 the player.
REX_HOOK_RAW(sub_825D8E38) {
  Apply(base, ctx.r3.u32, "an instrument");
  __imp__sub_825D8E38(ctx, base);
}
REX_HOOK_RAW(sub_825FA930) {
  Apply(base, ctx.r3.u32, "vocals");
  __imp__sub_825FA930(ctx, base);
}
