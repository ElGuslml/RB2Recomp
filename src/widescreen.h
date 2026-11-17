// rb2 - ultrawide displays (docs/ultrawide.md): the game's 3D cameras widened for a screen wider than 16:9.
#pragma once

#include <cstdint>

namespace rb2 {

// The window's (or NativeXRenderer's output's) size in pixels, at startup and whenever it changes: sets the factor the
// cameras are widened by. With NativeXRenderer drawing, its own factor (it fills the output when the profile says the
// cameras are widened); else rb2_ultrawide and the window's aspect ratio.
void SetOutputSize(uint32_t width, uint32_t height);

}  // namespace rb2
