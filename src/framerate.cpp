// rb2 - frame rates above 60: the emulated vertical blank at the chosen rate (docs/frame-rate.md).
//
// No patch for a higher frame rate exists for Rock Band 2 (it runs at 60 on the console). The game presents once per
// vertical blank, so with the SDK's emulated vertical blank at a higher rate (video_mode_refresh_rate, which
// src/options.cpp sets from rb2_frame_rate) it presents at that rate. Its clocks are real time: a song's time comes from
// its audio, and at 120 and 240 Hz a song progressed and failed at the same point as at 60 (12 % into Eye of the Tiger
// with nobody playing), the band and the crowd at their speed; at 120 Hz 120 FPS, 0.58 cores; at 240 Hz the 160 Hz
// display's V-Sync held it at ~158 FPS, 0.77 cores (2026-11-16).
//
// What counts frames instead of time is corrected here, where it is found (local_docs/10-frame-rate.md):
// - The looks' emulated film frame rate (the screen effects' "Film frame rate", src/screen_fx.cpp) holds the stage for
//   120 / fps frames of a 60 Hz console, so it is given fps * 60 / VblankRate(). While it holds the stage the
//   characters are not updated either (the main loop's process command, [TheRnd+284]): the hair and the camera shake
//   below then step at the look's rate, which is what they assume when they read its emulate_fps.
// - The characters' hair (CharHair::Poll, sub_823E06E8): one simulation step a frame (Simulate, sub_823DEF90, given the
//   60 frames a second it assumes, or the look's emulate_fps), its stiffness, inertia and friction applied per step.
//   RB2HairPoll runs it once per 1/60 s of frames (0, 1 or 2 times a frame at 120 FPS), and with the film frame rate
//   off it is given 60, not the look's 24, since the characters are then updated in every frame (at 60 FPS too: the
//   hair of the looks with an emulated rate moved 2.5 times too fast with that rate off).
// - The camera shake (sub_82328590, a shot's): its spring steps by 60 / fps a call (0x823287C0, fps the look's
//   emulate_fps or 60) and kicks with a fixed chance a call (its f1, compared at 0x823285FC). Given the rate it is
//   really called at: the vertical blank's, unless the film frame rate holds the characters at the look's.
// - The menus' button legend (HelpBarPanel, sub_824E10B0 -> sub_824DFFF8 for each of its 9 slots): its icons switch
//   after switch_frames calls and fade by fade_anim_speed a call. RB2HelpBarSlot runs a slot once per 1/60 s of frames.

#include "framerate.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <unordered_map>

REXCVAR_DEFINE_INT32(rb2_frame_rate, 60, "RB2",
                     "Frame rate: 60 as on the console, or 120, 144, 160, 165 or 240: the emulated vertical blank runs "
                     "at that rate (video_mode_refresh_rate, set at startup) and the game presents on every one; its "
                     "clocks are real time, so it keeps its speed");

REXCVAR_DECLARE(bool, rb2_fx_low_fps);  // src/screen_fx.cpp: the looks' emulated film frame rate

namespace rb2 {

double VblankRate() {
  thread_local double rate = 60.0;
  thread_local std::chrono::steady_clock::time_point read;
  const auto now = std::chrono::steady_clock::now();
  if (read == std::chrono::steady_clock::time_point{} || now - read > std::chrono::seconds(1)) {
    read = now;
    rate = rex::cvar::Query<bool>("vsync") ? std::clamp(rex::cvar::Query<double>("video_mode_refresh_rate"), 24.0, 240.0)
                                           : 1000.0;
  }
  return rate;
}

}  // namespace rb2

namespace {

uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

constexpr uint32_t kCurrentLook = 0x82A5DDB4;  // RndPostProc's selected look (sub_821E3270)
constexpr uint32_t kLookEmulateFps = 336;
constexpr uint32_t kHairUsesLookRate = 61;  // CharHair (Poll's this): byte, the look's emulate_fps taken as its rate

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

float LoadFloat(const uint8_t* base, uint32_t address) {
  uint32_t bits = LoadWord(base, address);
  float value;
  std::memcpy(&value, &bits, 4);
  return value;
}

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

// The selected look's emulated frame rate, 0 without one.
float LookFps(const uint8_t* base) {
  const uint32_t look = LoadWord(base, kCurrentLook);
  return look ? LoadFloat(base, look + kLookEmulateFps) : 0.0f;
}

// Whether the characters are updated at the look's emulated rate (the film frame rate on and the look has one), not in
// every frame.
bool CharactersAtLookRate(const uint8_t* base) { return REXCVAR_GET(rb2_fx_low_fps) && LookFps(base) > 0.0f; }

bool AboveSixty() { return rb2::VblankRate() > 60.5; }

// The 60 Hz steps a once-a-frame update owes this frame, kept per object: 1 at 60 FPS, alternately 0 and 1 at 120.
uint32_t StepsAt60(uint32_t object) {
  thread_local std::unordered_map<uint32_t, double> owed;
  double& steps = owed[object];
  steps += 60.0 / rb2::VblankRate();
  const double whole = std::min(std::floor(steps), 4.0);
  steps = std::min(steps - whole, 1.0);
  return uint32_t(whole);
}

}  // namespace


REX_EXTERN(__imp__sub_823E06E8);
REX_EXTERN(__imp__sub_824DFFF8);

// CharHair::Poll (sub_823E06E8): one simulation step.
REX_HOOK_RAW(sub_823E06E8) {
  const uint32_t hair = ctx.r3.u32;
  if (CharactersAtLookRate(base) && base[hair + kHairUsesLookRate]) {
    __imp__sub_823E06E8(ctx, base);  // updated at the look's rate, the rate it is given
    return;
  }
  // Updated in every frame: given 60 (the look's rate hidden for the call), and stepped 60 times a second.
  const uint32_t look = LoadWord(base, kCurrentLook);
  const bool hide = look && base[hair + kHairUsesLookRate] && LoadFloat(base, look + kLookEmulateFps) > 0.0f;
  const uint32_t look_fps = hide ? LoadWord(base, look + kLookEmulateFps) : 0;
  if (hide) StoreWord(base, look + kLookEmulateFps, 0);
  const uint32_t steps = AboveSixty() ? StepsAt60(hair) : 1;
  for (uint32_t i = 0; i < steps; ++i) {
    ctx.r3.u32 = hair;
    __imp__sub_823E06E8(ctx, base);
  }
  if (hide) StoreWord(base, look + kLookEmulateFps, look_fps);
}

// 0x823285FC (sub_82328590, fcmpu cr6,f1,f29): a shake's chance of a kick in this call, meant for the rate the game
// expects to call it at (the look's emulated rate, else 60), given for the rate it is called at.
void RB2ShakeKickHook(PPCRegister& f29) {
  const uint8_t* base = GuestBase();
  if (!base || CharactersAtLookRate(base)) return;
  const double look = LookFps(base), expected = look > 0.0 ? look : 60.0, rate = rb2::VblankRate();
  if (std::abs(rate - expected) < 0.5) return;
  const double chance = std::clamp(f29.f64, 0.0, 1.0);
  f29.f64 = 1.0 - std::pow(1.0 - chance, expected / rate);
}

// 0x823287C4 (sub_82328590, after fdivs f30,f31,f0): the shake's spring step in 60 Hz steps a call, 60 / the rate it
// is called at.
void RB2ShakeStepHook(PPCRegister& f30) {
  const uint8_t* base = GuestBase();
  if (!base || CharactersAtLookRate(base)) return;
  f30.f64 = 60.0 / rb2::VblankRate();
}

// HelpBarPanel's slot (sub_824DFFF8): one 60 Hz step of its icon switch and fades.
REX_HOOK_RAW(sub_824DFFF8) {
  const uint32_t slot = ctx.r3.u32;
  if (!AboveSixty()) {
    __imp__sub_824DFFF8(ctx, base);
    return;
  }
  const uint32_t steps = StepsAt60(slot);
  for (uint32_t i = 0; i < steps; ++i) {
    ctx.r3.u32 = slot;
    __imp__sub_824DFFF8(ctx, base);
  }
}
