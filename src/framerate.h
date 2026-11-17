// rb2 - frame rates above 60 (src/framerate.cpp, docs/frame-rate.md).
#pragma once

namespace rb2 {

// The emulated vertical blanks per second, which the game presents on: video_mode_refresh_rate with V-Sync (60 unless
// rb2_frame_rate raised it), one a millisecond without. Read once a second.
double VblankRate();

}  // namespace rb2
