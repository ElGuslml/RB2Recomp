// rb2 - frame rates above 60: the emulated vertical blank at the chosen rate (docs/frame-rate.md).
//
// No patch for a higher frame rate exists for Rock Band 2 (it runs at 60 on the console). The game presents once per
// vertical blank, so with the SDK's emulated vertical blank at a higher rate (video_mode_refresh_rate, which
// src/options.cpp sets from rb2_frame_rate) it presents at that rate. Its clocks are real time: a song's time comes from
// its audio, and at 120 and 240 Hz a song progressed and failed at the same point as at 60 (12 % into Eye of the Tiger
// with nobody playing), the band and the crowd at their speed; at 120 Hz 120 FPS, 0.58 cores; at 240 Hz the 160 Hz
// display's V-Sync held it at ~158 FPS, 0.77 cores (2026-11-16).
//
// What counts frames instead of time is corrected where it is found: the looks' emulated film frame rate (the screen
// effects' "Film frame rate", src/screen_fx.cpp) holds the stage for 120 / fps frames of a 60 Hz console, so it is given
// fps * 60 / VblankRate().

#include "framerate.h"

#include <rex/cvar.h>

#include <algorithm>
#include <chrono>

REXCVAR_DEFINE_INT32(rb2_frame_rate, 60, "RB2",
                     "Frame rate: 60 as on the console, or 120, 144, 160, 165 or 240: the emulated vertical blank runs "
                     "at that rate (video_mode_refresh_rate, set at startup) and the game presents on every one; its "
                     "clocks are real time, so it keeps its speed");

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
