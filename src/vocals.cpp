// rb2 - the singer's pitch: its detector's input filtered, its smoothing and vibrato by time above 60 FPS
// (docs/microphone.md, local_docs/29-microphone-research.md, local_docs/30).
//
// The vocal player's microphone processor (VocalPlayer +284, its pass sub_825E82F0 once a frame, in step with
// VocalPlayer::Poll) hands what the microphone recorded since the last frame (48 kHz) to the pitch detector,
// sub_829A3498(detector, samples, count, &pitch, &energy): a normalized autocorrelation on the signal low-passed and
// decimated by 8 (6 kHz). Its low-pass, a 4th-order filter, is only -4 dB at 10 kHz at 48 kHz (made for a lower rate,
// it seems): what a PC microphone records between 3 and 10 kHz (harmonics, breath, sibilants) folds into the band it
// analyses. A voice-like tone through a virtual cable (196 Hz, harmonics to 12 kHz) read with a deviation of 0.12-0.13
// semitones and octave errors at each note's start; low-passed first at 2.7 kHz, 0.05-0.07 and few octave errors
// (local_docs/29). The hook filters a copy of the samples for the detector (a Butterworth of 4th order at 2.7 kHz) and
// puts the game's back after it: whatever else reads them gets them as recorded.
//
// Above 60 FPS, what the console does once a frame of 60 is done more often:
// - The voice's energy (0x825E8458): smoothed toward each frame's by 0.3 when it rises, 0.1 when it falls; also the
//   tambourine's input. Given 1 - (1 - k)^(60 / rate): the same smoothing in time.
// - The pitch arrow (sub_829C0B78, 0x829C0DB0 back to rest, 0x829C0F04 toward the detected pitch): keeps the
//   `arrow_smoothing` part (+204) of where it was each frame. Given k^(60 / rate).
// - Vibrato (sub_829A55E0, VocalPlayer +1208, once a frame with the detected pitch): the pitch smoothed 0.7 / 0.3 a
//   frame, its turns counted in frames; sub_829A5468 accepts four intervals between turns of 3 to 8 frames within 2 of
//   their mean, and the caller credits the scores of that many frames again (VocalPlayer's history of 100 frames). At
//   160 FPS a 5-6 Hz vibrato turns every 15 frames: never accepted. The hook runs it 60 times a second of real time (0,
//   1 or more steps a frame) and gives its credit back in frames of the real rate.
//
// The monitor (rb2_mic_monitor): the game plays the singer's voice back through its sound (with reverb, local_docs/29):
// a voice of its own (MicXbox +20, StartPlayback sub_822A5060) loops over a 128 ms ring the microphone writes, and
// MicXbox::SyncPlayback (sub_822A5850, every poll) gives it its volume, 0 while the mute byte (+36968) is set (vtable
// [11]; StartPlayback clears it). With speakers a sensitive PC microphone hears it and feeds back. Off, the voice gets
// volume 0 when it is made (SetVolume sub_822AB560) and the mute byte before every SyncPlayback: it still runs (the
// vocal player asks for it), silent. The pitch detection reads its own rings: unchanged.

#include "framerate.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/ppc/context.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>

REXCVAR_DEFINE_BOOL(rb2_mic_prefilter, true, "RB2",
                    "The pitch detector's input low-passed at 2.7 kHz first (false: as the game reads it, with what a PC "
                    "microphone records above 3 kHz folded into the detector's band)");
REXCVAR_DEFINE_BOOL(rb2_mic_monitor, true, "RB2",
                    "The singer's voice played back through the game's sound, as on the console (false: silent, so that "
                    "a microphone near speakers does not feed back; singing and scoring unchanged)");

namespace {

bool AboveSixty() { return rb2::VblankRate() > 60.5; }

// The exponent that turns a once-a-frame factor at 60 FPS into the same one in time at the current rate.
double FramesOf60() { return 60.0 / rb2::VblankRate(); }

// A 4th-order Butterworth low-pass at 48 kHz, two biquads (Q 0.5412 and 1.3066), direct form II transposed.
constexpr double kCutoffHz = 2700.0;
constexpr double kRate = 48000.0;

struct Biquad {
  double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
  double Run(double x) {
    const double y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    return y;
  }
};

Biquad LowPass(double q) {
  const double w = 2.0 * 3.14159265358979323846 * kCutoffHz / kRate;
  const double c = std::cos(w), alpha = std::sin(w) / (2.0 * q), a0 = 1.0 + alpha;
  Biquad f;
  f.b0 = (1.0 - c) / 2.0 / a0;
  f.b1 = (1.0 - c) / a0;
  f.b2 = f.b0;
  f.a1 = -2.0 * c / a0;
  f.a2 = (1.0 - alpha) / a0;
  return f;
}

struct PreFilter {
  Biquad first = LowPass(0.5412), second = LowPass(1.3066);
};

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return _byteswap_ulong(value);
}

constexpr uint32_t kMaxSamples = 8192;  // the processor's buffer (sub_825E82F0 caps the count)

}  // namespace

REX_EXTERN(__imp__sub_829A3498);
REX_EXTERN(__imp__sub_829A55E0);

// sub_829A3498(r3 detector, r4 samples (big-endian 16-bit), r5 count, r6 &pitch, r7 &energy).
REX_HOOK_RAW(sub_829A3498) {
  const uint32_t samples = ctx.r4.u32;
  const uint32_t count = std::min(ctx.r5.u32, kMaxSamples);
  if (!REXCVAR_GET(rb2_mic_prefilter) || !samples || !count) {
    __imp__sub_829A3498(ctx, base);
    return;
  }
  // One filter for each detector; a detector always runs on its processor's thread.
  thread_local std::unordered_map<uint32_t, PreFilter> filters;
  thread_local std::vector<uint8_t> recorded;
  PreFilter& filter = filters[ctx.r3.u32];
  uint8_t* data = base + samples;
  recorded.assign(data, data + count * 2);
  for (uint32_t i = 0; i < count; ++i) {
    const int16_t x = static_cast<int16_t>((data[i * 2] << 8) | data[i * 2 + 1]);
    const double y = filter.second.Run(filter.first.Run(x));
    const int32_t v = std::clamp(static_cast<int32_t>(std::lround(y)), -32768, 32767);
    data[i * 2] = static_cast<uint8_t>((v >> 8) & 0xFF);
    data[i * 2 + 1] = static_cast<uint8_t>(v & 0xFF);
  }
  __imp__sub_829A3498(ctx, base);
  std::memcpy(data, recorded.data(), recorded.size());
}

// sub_829A55E0(r3 the vibrato counter, f1 the pitch, 0 without one) -> the frames to credit again, 0 for none.
REX_HOOK_RAW(sub_829A55E0) {
  if (!AboveSixty()) {
    __imp__sub_829A55E0(ctx, base);
    return;
  }
  const uint32_t counter = ctx.r3.u32;
  const double pitch = ctx.f1.f64;
  thread_local std::unordered_map<uint32_t, double> owed;
  double& steps = owed[counter];
  steps += FramesOf60();
  const int whole = static_cast<int>(std::min(std::floor(steps), 4.0));
  steps -= whole;
  int64_t credited = 0;
  for (int i = 0; i < whole; ++i) {
    ctx.r3.u64 = counter;
    ctx.f1.f64 = pitch;
    __imp__sub_829A55E0(ctx, base);
    const int32_t frames = static_cast<int32_t>(ctx.r3.u32);
    if (frames > 0) credited += frames;
  }
  // The caller re-adds that many of its once-a-frame scores: the same time at this rate.
  const int64_t real_frames = std::llround(static_cast<double>(credited) / FramesOf60());
  ctx.r3.u64 = static_cast<uint64_t>(std::min<int64_t>(real_frames, 100));
}

namespace {
constexpr uint32_t kMicVoice = 20;    // MicXbox: its playback voice (a 64-byte wrapper), 0 without one
constexpr uint32_t kMicMute = 36968;  // MicXbox: the monitor's mute byte
}  // namespace

REX_EXTERN(__imp__sub_822A5060);
REX_EXTERN(__imp__sub_822A5850);
REX_EXTERN(sub_822AB560);

// MicXbox::StartPlayback (r3 = MicXbox): makes the monitor's voice; off, silent from the start.
REX_HOOK_RAW(sub_822A5060) {
  const uint32_t mic = ctx.r3.u32;
  __imp__sub_822A5060(ctx, base);
  if (REXCVAR_GET(rb2_mic_monitor)) return;
  base[mic + kMicMute] = 1;
  const uint32_t voice = LoadWord(base, mic + kMicVoice);
  if (voice) {
    const uint64_t result = ctx.r3.u64;
    const double f1 = ctx.f1.f64;
    ctx.r3.u64 = voice;
    ctx.f1.f64 = 0.0;
    sub_822AB560(ctx, base);
    ctx.r3.u64 = result;
    ctx.f1.f64 = f1;
  }
}

// MicXbox::SyncPlayback (r3 = MicXbox): off, the monitor's volume 0 at every poll.
REX_HOOK_RAW(sub_822A5850) {
  if (!REXCVAR_GET(rb2_mic_monitor)) base[ctx.r3.u32 + kMicMute] = 1;
  __imp__sub_822A5850(ctx, base);
}

// 0x825E8458 (sub_825E82F0, fsubs f13,f13,f0): f0 the energy's smoothing factor this frame (0.3 rising, 0.1 falling).
void RB2VocalEnergyHook(PPCRegister& f0) {
  if (AboveSixty()) f0.f64 = 1.0 - std::pow(1.0 - f0.f64, FramesOf60());
}

// 0x829C0DB0 and 0x829C0F04 (sub_829C0B78, fmadds with f13): f13 the part of its place the pitch arrow keeps a frame.
void RB2VocalArrowHook(PPCRegister& f13) {
  if (AboveSixty() && f13.f64 > 0.0) f13.f64 = std::pow(f13.f64, FramesOf60());
}
