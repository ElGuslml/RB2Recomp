// rb2 - the launcher's Mods > Gameplay: how the game takes the player's input (docs/gameplay.md, local_docs/17,
// evidence/16/gameplay-hit-window.md). Every option at its default is the console's behavior.
//
// The beat matcher (Milo's, Harmonix): a GuitarController turns the guitar's buttons into calls of its sink, the
// BeatMatcher (BeatMatchControllerSink at +4: Swing sub_82654088, NonStrumSwing sub_826541F8, FretDown / FretUp), which
// forwards them to the track's watcher. GuitarTrackWatcherImpl (vtable 0x820DE32C, guitar and bass) judges them: +12 the
// gem list (16-byte gems at [list+8]: +0 time in ms, +12 fret mask, +13 flags, 0x80 a HOPO), +24 the hit window's slop
// (beatmatcher.dta's `(watcher (slop 100))`, written by the base constructor sub_82664820 for every watcher, drums
// too), +36 active, +40 the gem being sustained (-1 none), +48 the sync offset, +53 enabled, +96 cheating, +144 the
// frets held, +152 the gem whose hammer-on is locked, +160 the last hit's time, +180 60 ms. Input is read once a frame,
// so "now" is the frame's song time.
//
// - The strum limit (rb2_no_strum_limit): Swing drops a strum within 52 ms of the last one accepted
//   (`[164] + 52 >= now`, the 52.0 at 0x8209DD2C loaded into f12 just before 0x826540D4). RB2StrumLimitHook sets f12
//   to -1: no strum is dropped, two in the same frame included. The bounce rule after it (a strum 52-150 ms after the
//   last, the same direction, within 50 ms of the strum bar's release, forgiven when it hits nothing) stays.
// - The hit window (rb2_hit_window): a strum hits a gem when `-slop <= offset + now - gem <= slop` (sub_826630E8); a
//   hammer-on from -slop to slop + 60 (sub_82667E58: 0x82667EEC, 0x82667EF8); a gem is missed slop (+ 60 for a hammer-on
//   in a chain, sub_82667E10) after its time. The presets set the slop to the window's late side for every watcher
//   (the base constructor's hook) and the early side apart (the hit test's hook, RB2HammerEarlyHook).
// - Sustain drop leniency (rb2_sustain_leniency_ms, Clone Hero's setting): FretButtonUp (sub_82667D80) drops the
//   sustain at 0x82667DD8 when a fret of its gem is let go (sub_82663C10); FretButtonDown (sub_82667CE0) at 0x82667D40
//   when the press does not fit the note (on a chord, any press). RB2SustainReleaseHook skips the drop and records it;
//   the watcher's poll (sub_82667858, its PollHook) gives it a deadline of now + the leniency, forgets it when the gem's
//   frets are held again or the sustain ended otherwise (completed, a new hit, an overstrum), and drops it at the
//   deadline. RB2SustainPressHook lets a fret of the chord be pressed again while it waits. Song time: a pause does
//   not run it down.
// - Infinite front-end (rb2_infinite_front_end; Clone Hero's and YARG's): a hammer-on is tried only on a fret event
//   (sub_82667E58), so a fret pressed before the window opens is forgotten. In the watcher's poll, when the frets held
//   already make the next gem (a HOPO that can be hammered: the game's own checks), the attempt is made every frame
//   (r6 = 0: never the hammer-on lock); it hits as the gem enters the window. Only when the frets match, so the
//   attempt's other paths (a mismatch inside a fill) never run from here.
// - RB2's own: the hammer-on lock (rb2_anti_ghosting; a wrong fret pressed inside the window locks the gem's hammer-on,
//   0x82668064), the strum leniency (rb2_strum_leniency_ms; a strum with the wrong frets in a gem's window waits 60 ms
//   for them, 0x82667C24), the hammer-on's late margin (rb2_hopo_leniency_ms; the 60 ms after the window,
//   0x82667EF8 and 0x82667E34), an overstrum keeping the sustain (rb2_overstrum_keeps_sustain; the overstrum's
//   sub_82663398 ends it at 0x82663408, guitar and bass only), HOPOs on chords (rb2_chord_hopos; the developers'
//   `$chord_hopos`, read by IsHopo sub_82640DB0 when the song's notes are built: any gem within the HOPO threshold
//   whose frets differ from the previous one's).

#include "controller_layout.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

REXCVAR_DEFINE_BOOL(rb2_no_strum_limit, false, "RB2",
                    "No strum limit: the guitar's strums are all taken (the console drops a strum within 52 ms of the "
                    "last one); false = as on the console");
REXCVAR_DEFINE_STRING(rb2_hit_window, "original", "RB2",
                      "The hit window for guitar, bass and drums: original (100 ms early, 100 late), wor (GH Warriors "
                      "of Rock's 116 / 100), yarg (70 / 70), wide (130 / 130)");
REXCVAR_DEFINE_INT32(rb2_sustain_leniency_ms, 0, "RB2",
                     "Sustain drop leniency in milliseconds (0-200 by 5 in the launcher): a sustained note's fret let "
                     "go is still held for that long, so letting go a moment early or lifting a fret for an instant "
                     "does not drop the sustain; 0 = as on the console");
REXCVAR_DEFINE_BOOL(rb2_infinite_front_end, false, "RB2",
                    "HOPOs fretted before they reach the hit window count as they enter it, as in Clone Hero and YARG "
                    "(a miss clears it); false = as on the console");
REXCVAR_DEFINE_BOOL(rb2_anti_ghosting, true, "RB2",
                    "A wrong fret pressed while a HOPO is in the hit window locks its hammer-on (it must be strummed), "
                    "as on the console; false = never locked");
REXCVAR_DEFINE_INT32(rb2_strum_leniency_ms, 60, "RB2",
                     "How long a strum with the wrong frets inside a note's window waits for the right ones, in "
                     "milliseconds (60 = as on the console)");
REXCVAR_DEFINE_INT32(rb2_hopo_leniency_ms, 60, "RB2",
                     "How long after the hit window a HOPO can still be hammered, in milliseconds (60 = as on the "
                     "console)");
REXCVAR_DEFINE_BOOL(rb2_overstrum_keeps_sustain, false, "RB2",
                    "An overstrum while a sustain is held does not end it (guitar and bass); false = it ends, as on "
                    "the console");
REXCVAR_DEFINE_BOOL(rb2_chord_hopos, false, "RB2",
                    "HOPOs on chords (the developers' chord_hopos): any note close enough to the previous one whose "
                    "frets differ from it is a HOPO; false = single notes only, as on the console");

namespace {

constexpr uint32_t kGuitarWatcherVtable = 0x820DE32C;
constexpr uint32_t kWatcherGems = 12;
constexpr uint32_t kWatcherSlop = 24;
constexpr uint32_t kWatcherFirstPlayable = 32;
constexpr uint32_t kWatcherActive = 36;
constexpr uint32_t kWatcherSustainGem = 40;
constexpr uint32_t kWatcherOffset = 48;
constexpr uint32_t kWatcherEnabled = 53;
constexpr uint32_t kWatcherCheating = 96;
constexpr uint32_t kWatcherFretsHeld = 144;
constexpr uint32_t kGemSize = 16;
constexpr uint32_t kGemMask = 12;
constexpr uint32_t kGemFlags = 13;
constexpr uint8_t kGemHopo = 0x80;
constexpr int32_t kConsoleLeniency = 60;

// The guest's memory, for the mid-function hooks (the raw hooks get it as `base`).
const uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

float LoadFloat(const uint8_t* base, uint32_t address) {
  const uint32_t bits = Load32(base, address);
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

void StoreFloat(uint8_t* base, uint32_t address, float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  bits = __builtin_bswap32(bits);
  std::memcpy(base + address, &bits, sizeof(bits));
}

struct HitWindow {
  const char* name;
  float early;
  float late;
};

constexpr HitWindow kHitWindows[] = {
    {"original", 100.0f, 100.0f},
    {"wor", 116.0f, 100.0f},
    {"yarg", 70.0f, 70.0f},
    {"wide", 130.0f, 130.0f},
};

// The options, read once (the launcher writes them before the game starts).
struct Options {
  bool no_strum_limit;
  const HitWindow* window;  // null: the console's
  int32_t sustain_leniency;
  bool infinite_front_end;
  bool anti_ghosting;
  int32_t strum_leniency;
  int32_t hopo_leniency;
  bool overstrum_keeps_sustain;
  bool chord_hopos;
};

const Options& Get() {
  static const Options options = [] {
    Options o{};
    o.no_strum_limit = REXCVAR_GET(rb2_no_strum_limit);
    const std::string window = REXCVAR_GET(rb2_hit_window);
    for (const HitWindow& w : kHitWindows) {
      if (window == w.name && std::string_view(w.name) != "original") o.window = &w;
    }
    o.sustain_leniency = std::clamp(REXCVAR_GET(rb2_sustain_leniency_ms), 0, 500);
    o.infinite_front_end = REXCVAR_GET(rb2_infinite_front_end);
    o.anti_ghosting = REXCVAR_GET(rb2_anti_ghosting);
    o.strum_leniency = std::clamp(REXCVAR_GET(rb2_strum_leniency_ms), 0, 500);
    o.hopo_leniency = std::clamp(REXCVAR_GET(rb2_hopo_leniency_ms), 0, 500);
    o.overstrum_keeps_sustain = REXCVAR_GET(rb2_overstrum_keeps_sustain);
    o.chord_hopos = REXCVAR_GET(rb2_chord_hopos);
    REXLOG_INFO("[gameplay] strum limit {}; hit window {} ({} ms early, {} late); sustain leniency {} ms; infinite "
                "front-end {}; hammer-on lock {}; strum leniency {} ms; HOPO leniency {} ms; overstrum keeps the "
                "sustain {}; chord HOPOs {}",
                o.no_strum_limit ? "off" : "52 ms (console)", o.window ? o.window->name : "original",
                o.window ? o.window->early : 100.0f, o.window ? o.window->late : 100.0f, o.sustain_leniency,
                o.infinite_front_end ? "on" : "off", o.anti_ghosting ? "on" : "off", o.strum_leniency,
                o.hopo_leniency, o.overstrum_keeps_sustain ? "yes" : "no", o.chord_hopos ? "on" : "off");
    return o;
  }();
  return options;
}

uint32_t GemAddress(const uint8_t* base, uint32_t watcher, int32_t gem) {
  const uint32_t list = Load32(base, watcher + kWatcherGems);
  return Load32(base, list + 8) + kGemSize * uint32_t(gem);
}

int32_t GemCount(const uint8_t* base, uint32_t watcher) {
  const uint32_t list = Load32(base, watcher + kWatcherGems);
  return int32_t((Load32(base, list + 12) - Load32(base, list + 8)) / kGemSize);
}

// A sustain whose drop waits for the leniency (main thread only: input and the watchers' polls).
struct LenientSustain {
  uint32_t watcher = 0;
  int32_t gem = -1;
  double deadline = -1.0;  // song ms; < 0: set at the next poll
};
std::array<LenientSustain, 8> g_lenient;

LenientSustain* FindLenient(uint32_t watcher) {
  for (LenientSustain& entry : g_lenient) {
    if (entry.watcher == watcher) return &entry;
  }
  return nullptr;
}

}  // namespace

REX_EXTERN(__imp__sub_82664820);
REX_EXTERN(__imp__sub_826630E8);
REX_EXTERN(__imp__sub_82667858);
REX_EXTERN(sub_826641F8);
REX_EXTERN(sub_82667E58);
REX_EXTERN(sub_82663C10);

// 0x826540D4 (BeatMatcher::Swing, a strum): f12 = 52, the strum limit, added to the last strum's time next.
void RB2StrumLimitHook(PPCRegister& f12) {
  if (Get().no_strum_limit) f12.f64 = -1.0;
}

// TrackWatcherImpl's constructor (every watcher: guitar, bass, drums): the slop at +24 = the window's late side.
REX_HOOK_RAW(sub_82664820) {
  const uint32_t watcher = ctx.r3.u32;
  __imp__sub_82664820(ctx, base);
  if (const HitWindow* window = Get().window) StoreFloat(base, watcher + kWatcherSlop, window->late);
}

// A strum's hit test: r3 the watcher, f1 the gem's time, f2 now; true when within the window.
REX_HOOK_RAW(sub_826630E8) {
  const HitWindow* window = Get().window;
  if (!window) {
    __imp__sub_826630E8(ctx, base);
    return;
  }
  const float offset = LoadFloat(base, ctx.r3.u32 + kWatcherOffset);
  const float distance = (offset + float(ctx.f2.f64)) - float(ctx.f1.f64);
  ctx.r3.u64 = (distance >= -window->early && distance <= window->late) ? 1 : 0;
}

// 0x82667EEC (a hammer-on's attempt): f12 = -slop, the window's early edge.
void RB2HammerEarlyHook(PPCRegister& f12) {
  if (const HitWindow* window = Get().window) f12.f64 = -double(window->early);
}

// 0x82667EF8 (a hammer-on's attempt) and 0x82667E34 (when a hammer-on gem is missed): the 60 ms past the window.
void RB2HammerLateHook(PPCRegister& f12) {
  if (Get().hopo_leniency != kConsoleLeniency) f12.f64 = double(Get().hopo_leniency);
}
void RB2HammerMissHook(PPCRegister& f0) {
  if (Get().hopo_leniency != kConsoleLeniency) f0.f64 = double(Get().hopo_leniency);
}

// 0x82667C24 (a strum with the wrong frets inside a gem's window): f0 = 60, how long it waits for the right frets.
void RB2StrumLeniencyHook(PPCRegister& f0) {
  if (Get().strum_leniency != kConsoleLeniency) f0.f64 = double(Get().strum_leniency);
}

// 0x82668064 (a wrong fret inside a HOPO's window): true skips the hammer-on lock.
bool RB2HammerLockHook() { return !Get().anti_ghosting; }

// 0x82663408 (an overstrum, r31 the watcher): true skips the end of the sustain, for guitar and bass.
bool RB2OverstrumSustainHook(PPCRegister& r31) {
  if (!Get().overstrum_keeps_sustain) return false;
  const uint8_t* base = GuestBase();
  return base && Load32(base, r31.u32) == kGuitarWatcherVtable;
}

// 0x82640E3C (IsHopo, the song's notes being built): r3 = $chord_hopos.
void RB2ChordHoposHook(PPCRegister& r3) {
  if (Get().chord_hopos) r3.u64 = 1;
}

// 0x82667DD4 (FretButtonUp, a fret of the sustained gem let go): true skips the drop, which waits for the leniency.
bool RB2SustainReleaseHook(PPCRegister& r31, PPCRegister& r11) {
  if (Get().sustain_leniency <= 0) return false;
  LenientSustain* entry = FindLenient(r31.u32);
  if (entry && entry->gem == r11.s32) return true;  // already waiting
  if (!entry) entry = FindLenient(0);
  if (!entry) return false;  // more than eight at once: as on the console
  *entry = {r31.u32, r11.s32, -1.0};
  return true;
}

// 0x82667D3C (FretButtonDown, a press that would drop the sustained gem r4): true while its drop waits and the fret is
// one of the gem's (a chord's fret pressed again).
bool RB2SustainPressHook(PPCRegister& r31, PPCRegister& r30, PPCRegister& r4);

// The guitar watcher's PollHook: r3 the watcher, f1 now.
REX_HOOK_RAW(sub_82667858) {
  const uint32_t watcher = ctx.r3.u32;
  const double now = ctx.f1.f64;
  rb2::NoteGuitarPoll(now);  // a song runs (src/controller_layout.cpp)
  __imp__sub_82667858(ctx, base);
  const Options& options = Get();

  if (options.sustain_leniency > 0) {
    if (LenientSustain* entry = FindLenient(watcher)) {
      const int32_t gem = entry->gem;
      const uint32_t mask = base[GemAddress(base, watcher, gem) + kGemMask];
      if (int32_t(Load32(base, watcher + kWatcherSustainGem)) != gem ||
          (Load32(base, watcher + kWatcherFretsHeld) & mask) == mask) {
        *entry = {};  // ended otherwise, or held again
      } else if (entry->deadline < 0.0) {
        entry->deadline = now + options.sustain_leniency;
      } else if (now >= entry->deadline) {
        *entry = {};
        ctx.r3.u64 = watcher;
        ctx.r4.u64 = uint64_t(int64_t(gem));
        sub_82663C10(ctx, base);
      }
    }
  }

  if (options.infinite_front_end) {
    const uint32_t held = Load32(base, watcher + kWatcherFretsHeld);
    if (held == 0 || held > 0xFF || !base[watcher + kWatcherEnabled] || !base[watcher + kWatcherActive] ||
        base[watcher + kWatcherCheating]) {
      return;
    }
    ctx.r3.u64 = watcher;
    ctx.f1.f64 = now;
    sub_826641F8(ctx, base);
    const int32_t gem = ctx.r3.s32;
    if (gem < int32_t(Load32(base, watcher + kWatcherFirstPlayable)) || gem >= GemCount(base, watcher)) return;
    const uint32_t address = GemAddress(base, watcher, gem);
    if (!(base[address + kGemFlags] & kGemHopo)) return;
    const uint32_t mask = base[address + kGemMask];
    const int32_t highest = 31 - std::countl_zero(held);
    const bool matches = std::popcount(mask) == 1 ? mask == (1u << highest) : held == mask;
    if (!matches) return;
    ctx.r3.u64 = watcher;
    ctx.f1.f64 = now;
    ctx.r5.u64 = uint64_t(highest);
    ctx.r6.u64 = 0;
    sub_82667E58(ctx, base);
  }
}

bool RB2SustainPressHook(PPCRegister& r31, PPCRegister& r30, PPCRegister& r4) {
  if (Get().sustain_leniency <= 0) return false;
  LenientSustain* entry = FindLenient(r31.u32);
  if (!entry || entry->gem != r4.s32) return false;
  const uint8_t* base = GuestBase();
  if (!base) return false;
  const uint32_t mask = base[GemAddress(base, r31.u32, entry->gem) + kGemMask];
  return r30.u32 < 8 && (mask & (1u << r30.u32)) != 0;
}
