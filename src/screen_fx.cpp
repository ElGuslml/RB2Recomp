// rb2 - the game's post-processing effects, each of which can be turned off (docs/screen-effects.md).
//
// Milo's RndPostProc holds a look's settings; the venues' looks are the 28 presets of
// world/shared/fx/gen/post_process_fx.milo (film_16mm, video_bw, film_sepia_ink, photo_negative, video_trails,
// failing, all_deploy...), which the camera director selects and blends section by section. Its fields
// (RndPostProc::SyncProperty, sub_821E46A8): bloom color +44, alpha +56, threshold +60, size +64, intensity +68; the
// luminance map +72 (an ObjPtr, its object at +80); the color transform hue +84, saturation +88, lightness +92,
// contrast +96, brightness +100, the levels in_lo +104, in_hi +120, out_lo +136, out_hi +152 (colors, r g b a); the
// posterize's levels +232 and +236, the mirror +240; the noise's base scale +280, intensity +292, map +300 (its object
// at +308); emulate_fps +336; the hall of time's rate +352, color +356, mix +372; the distortion +376.
//
// Every frame NgPostProc (the Xbox 360 RndPostProc) hands the selected look to the shader manager as constants and
// feature flags (sub_8297FA28, its PostProcessor::DoPost: the luminance map, the color transform unless it is the
// identity, sub_821E37D0, the posterize, the noise if its intensity and map are set, the hall of time if its rate is
// set, sub_821E3408, the bloom's passes if its intensity is above 0, sub_8297E9F0). RB2PostProcHook gives that call
// neutral values for the effects turned off and puts the look's own back when it returns: the game's blends and
// selections never see them, and an effect turned back on shows from the next frame. The depth of field is a
// PostProcessor of its own (NgDOFProc, sub_822F7CC0): with its byte at +4 clear it skips its passes and tells the
// shader manager so, as the game does when a shot has none. The emulated low frame rate (emulate_fps: the venue's
// looks update the stage's picture 24 times a second) is read by sub_821E3A58 from the selected look ([0x82A5DDB4])
// when the main loop decides whether to draw the scene again: RB2LowFpsHook reads it as 0, and the scene is drawn in
// every frame (a song's frames then had 600-680 draw calls instead of the 33-37 of the frames that only composite).
//
// The depth of field's strength (rb2_fx_depth_of_field_strength): each camera shot's keyframes carry blur_depth,
// max_blur and min_blur (0-1; max_blur is 1 in 73 % of the venues' keyframes, min_blur 0.25 or more in a third, which
// blurs the subject in focus too), handed every frame to NgDOFProc::Set (sub_822F7B68: f1 the focal distance, f2 the
// blur depth, f3 max_blur, f4 min_blur; the only way they get in; it clamps them to 0-1). The hook scales max and min
// by the strength: the focal plane and the zone in focus stay where the shot puts them, the background is blended less
// with the blurred copy. And on a screen wider than 16:9 (src/widescreen.cpp) the blur's horizontal reach: its passes
// (sub_822F7610(pass, w, h): r3 0 the horizontal pass, else the vertical) place seven taps at fixed fractions of the
// screen, times the game's width scale (0x82A05534, 1), so with the cameras widened the horizontal blur covered the
// factor more of the scene's proportions (1.34 times at 3440x1440) than the vertical one. The horizontal pass gets the
// width scale divided by the factor for its call.

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include "framerate.h"
#include "widescreen.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <string>

REXCVAR_DEFINE_BOOL(rb2_fx_bloom, true, "RB2",
                    "Screen effects: the bloom, the glow around lights and bright surfaces; false = off");
REXCVAR_DEFINE_BOOL(rb2_fx_depth_of_field, true, "RB2",
                    "Screen effects: the depth of field, the background blurred in some camera shots; false = off");
REXCVAR_DEFINE_BOOL(rb2_fx_color, true, "RB2",
                    "Screen effects: the venues' color looks (black and white, sepia, negative, photocopy, posterize, "
                    "tints and contrast), the grey image while the band is failing and Overdrive's look; false = off");
REXCVAR_DEFINE_BOOL(rb2_fx_grain, true, "RB2", "Screen effects: the film grain over the image; false = off");
REXCVAR_DEFINE_BOOL(rb2_fx_trails, true, "RB2",
                    "Screen effects: the trails, ghost images left behind what moves (the venues' video looks); "
                    "false = off");
REXCVAR_DEFINE_BOOL(rb2_fx_low_fps, false, "RB2",
                    "Screen effects: the emulated film frame rate of the venues' looks (the stage's picture updated "
                    "about 24 times a second, as on the console); false (the default) = the full frame rate, the "
                    "stage drawn in every frame as the note highway");
REXCVAR_DEFINE_INT32(rb2_fx_depth_of_field_strength, 100, "RB2",
                     "Screen effects: the depth of field's strength in percent (100, 75, 50 or 25 in the launcher): "
                     "how much the camera shots blur what is out of focus; 100 = as on the console");

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

uint32_t FloatBits(float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, 4);
  return bits;
}

// The fields a call is given, and the look's own values to put back.
class Overrides {
 public:
  Overrides(uint8_t* base, uint32_t object) : base_(base), object_(object) {}
  ~Overrides() {
    while (count_ > 0) {
      --count_;
      StoreWord(base_, object_ + saved_[count_].offset, saved_[count_].value);
    }
  }
  void Set(uint32_t offset, uint32_t value) {
    if (count_ == saved_.size()) return;
    saved_[count_++] = {offset, LoadWord(base_, object_ + offset)};
    StoreWord(base_, object_ + offset, value);
  }
  void SetFloat(uint32_t offset, float value) { Set(offset, FloatBits(value)); }

 private:
  struct Saved {
    uint32_t offset, value;
  };
  uint8_t* base_;
  uint32_t object_;
  std::array<Saved, 32> saved_{};
  size_t count_ = 0;
};

// RndPostProc fields (above).
constexpr uint32_t kBloomIntensity = 68;
constexpr uint32_t kLuminanceMapObject = 80;
constexpr uint32_t kHue = 84, kSaturation = 88, kLightness = 92, kContrast = 96, kBrightness = 100;
constexpr uint32_t kInLo = 104, kInHi = 120, kOutLo = 136, kOutHi = 152;
constexpr uint32_t kPosterizeLevels = 232;
constexpr uint32_t kNoiseIntensity = 292;
constexpr uint32_t kHallOfTimeRate = 352;
// NgPostProc's PostProcessor part (sub_8297FA28's this).
constexpr uint32_t kPostProcessorOffset = 40;
// NgDOFProc's PostProcessor (sub_822F7CC0's this): the depth of field on.
constexpr uint32_t kDofEnabled = 4;

void LogSettings() {
  static std::atomic<bool> logged{false};
  if (logged.exchange(true)) return;
  std::string off;
  auto add = [&](bool on, const char* name) {
    if (!on) off += off.empty() ? name : std::string(", ") + name;
  };
  add(REXCVAR_GET(rb2_fx_bloom), "bloom");
  add(REXCVAR_GET(rb2_fx_depth_of_field), "depth of field");
  add(REXCVAR_GET(rb2_fx_color), "color looks");
  add(REXCVAR_GET(rb2_fx_grain), "grain");
  add(REXCVAR_GET(rb2_fx_trails), "trails");
  add(REXCVAR_GET(rb2_fx_low_fps), "low frame rate");
  REXLOG_INFO("[screen fx] {}", off.empty() ? std::string("every effect on") : "off: " + off);
}

}  // namespace

REX_EXTERN(__imp__sub_8297FA28);
REX_EXTERN(__imp__sub_822F7CC0);

// NgPostProc's DoPost: the selected look handed to the shader manager.
REX_HOOK_RAW(sub_8297FA28) {
  LogSettings();
  const uint32_t look = ctx.r3.u32 - kPostProcessorOffset;
  Overrides overrides(base, look);
  if (!REXCVAR_GET(rb2_fx_bloom)) overrides.SetFloat(kBloomIntensity, 0.0f);
  if (!REXCVAR_GET(rb2_fx_grain)) overrides.SetFloat(kNoiseIntensity, 0.0f);
  if (!REXCVAR_GET(rb2_fx_trails)) overrides.SetFloat(kHallOfTimeRate, 0.0f);
  if (!REXCVAR_GET(rb2_fx_color)) {
    // The identity sub_821E37D0 tests for: no hue, saturation, lightness, contrast or brightness change, the levels
    // from black to white in and out; no posterize, no luminance map.
    for (uint32_t offset : {kHue, kSaturation, kLightness, kContrast, kBrightness}) overrides.SetFloat(offset, 0.0f);
    for (uint32_t i = 0; i < 3; ++i) {
      overrides.SetFloat(kInLo + 4 * i, 0.0f);
      overrides.SetFloat(kInHi + 4 * i, 1.0f);
      overrides.SetFloat(kOutLo + 4 * i, 0.0f);
      overrides.SetFloat(kOutHi + 4 * i, 1.0f);
    }
    overrides.SetFloat(kPosterizeLevels, 0.0f);
    overrides.Set(kLuminanceMapObject, 0);
  }
  __imp__sub_8297FA28(ctx, base);
}

// NgDOFProc's DoPost: the depth of field's passes.
REX_HOOK_RAW(sub_822F7CC0) {
  const uint32_t dof = ctx.r3.u32;
  if (REXCVAR_GET(rb2_fx_depth_of_field) || base[dof + kDofEnabled] == 0) {
    __imp__sub_822F7CC0(ctx, base);
    return;
  }
  const uint8_t enabled = base[dof + kDofEnabled];
  base[dof + kDofEnabled] = 0;
  __imp__sub_822F7CC0(ctx, base);
  base[dof + kDofEnabled] = enabled;
}

REX_EXTERN(__imp__sub_822F7B68);
REX_EXTERN(__imp__sub_822F7610);

// NgDOFProc::Set (r3 the object, r4 the camera, f1 focal distance, f2 blur depth, f3 max_blur, f4 min_blur): the
// strength scales the blur.
REX_HOOK_RAW(sub_822F7B68) {
  const int32_t strength = std::clamp(REXCVAR_GET(rb2_fx_depth_of_field_strength), 0, 100);
  if (strength != 100) {
    const double scale = strength / 100.0;
    ctx.f3.f64 *= scale;
    ctx.f4.f64 *= scale;
  }
  __imp__sub_822F7B68(ctx, base);
}

// The depth of field's blur taps (r3 the pass: 0 horizontal; r4, r5 the blur texture's size): the horizontal pass's
// reach divided by the ultrawide factor.
REX_HOOK_RAW(sub_822F7610) {
  constexpr uint32_t kWidthScale = 0x82A05534;
  const double factor = rb2::AspectFactor();
  if ((ctx.r3.u32 & 0xFF) != 0 || factor <= 1.0) {
    __imp__sub_822F7610(ctx, base);
    return;
  }
  uint32_t bits = LoadWord(base, kWidthScale);
  float width_scale;
  std::memcpy(&width_scale, &bits, sizeof(width_scale));
  const float narrowed = float(width_scale / factor);
  uint32_t narrowed_bits;
  std::memcpy(&narrowed_bits, &narrowed, sizeof(narrowed_bits));
  narrowed_bits = __builtin_bswap32(narrowed_bits);
  std::memcpy(base + kWidthScale, &narrowed_bits, sizeof(narrowed_bits));
  __imp__sub_822F7610(ctx, base);
  bits = __builtin_bswap32(bits);
  std::memcpy(base + kWidthScale, &bits, sizeof(bits));
}

// 0x821E3AC4 (sub_821E3A58, after lfs f0,336(r11)): the selected look's emulated frame rate. Off, 0. On, scaled to the
// vertical blank's rate: sub_821E3970 holds the stage for 120 / fps frames, alternating 2 and 3 for 24, which is 24 a
// second at 60 frames a second only (src/framerate.cpp).
void RB2LowFpsHook(PPCRegister& f0) {
  if (!REXCVAR_GET(rb2_fx_low_fps)) {
    f0.f64 = 0.0;
    return;
  }
  const double rate = rb2::VblankRate();
  if (f0.f64 > 0.0 && rate > 60.0) f0.f64 *= 60.0 / rate;
}
