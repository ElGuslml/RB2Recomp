// rb2 - NativeXRenderer for Rock Band 2: the game's profile (src/native_x_renderer_rb2.cpp).

#pragma once

#include <native_x_renderer/native_x_renderer.h>

namespace rb2 {

// The D3D device and object layouts, and the engine calls the library needs (docs/native-x-renderer-rb2.md).
const native_x_renderer::Profile& NativeXRendererProfile();

}  // namespace rb2
