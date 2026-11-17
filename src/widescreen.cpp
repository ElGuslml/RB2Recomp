// rb2 - ultrawide displays (see widescreen.h, docs/ultrawide.md).
//
// The game renders a 1280x720 frame. On a wider screen the frame is stretched over it (the Xenos path's presenter with
// present_letterbox = false; NativeXRenderer renders at the screen's aspect ratio itself, native_x_renderer_fill_screen),
// and the game's cameras are widened by the same factor (the screen's aspect ratio over 16:9): they see more at the
// sides and keep their proportions (Hor+), and the game's culling follows, since the frustum is built from the same
// numbers.
//
// The cameras: Milo's RndCam. sub_821E1470 updates a camera's projection: f31 = the view's height over its width (its
// screen rectangle's, [cam+724] / [cam+720], times its target texture's height over width when it renders to one,
// [cam+736], else times the renderer's, TheRnd's virtual at +148: 0.5625 at 1280x720), then at 0x821E14EC it builds
// the culling frustum (sub_82443408 with the near plane [cam+692], the far plane [cam+696], the vertical field of view
// [cam+700] and f31) and the projection (its horizontal scale from f31 over the half angle's tangent). A vertical field
// of view of 0 is a parallel projection. RB2CameraAspectHook divides f31 there by the factor, for the perspective
// cameras that draw to the screen (no target texture): a 16:9 view's width grows by the factor, its height stays.

#include "widescreen.h"

#include <native_x_renderer/native_x_renderer.h>
#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <atomic>
#include <cstring>

REXCVAR_DEFINE_BOOL(rb2_ultrawide, false, "RB2",
                    "Ultrawide on the Xenos path: the game's 3D cameras see as much more at the sides as the window "
                    "is wider than 16:9 (the presenter stretches the 1280x720 image: needs present_letterbox = false, "
                    "which src/options.cpp sets). With NativeXRenderer, native_x_renderer_fill_screen does this instead");

namespace {

constexpr double kGuestAspect = 16.0 / 9.0;

// The factor the cameras are widened by (1 = unchanged).
std::atomic<double> g_aspect_factor{1.0};

uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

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

// RndCam fields (sub_821E1470).
constexpr uint32_t kCamYFov = 700;
constexpr uint32_t kCamTargetTexture = 736;

}  // namespace

namespace rb2 {

void SetOutputSize(uint32_t width, uint32_t height) {
  double factor = 1.0;
  if (native_x_renderer::Renders()) {
    // NativeXRenderer renders at the output's aspect ratio when it fills it (the profile says these hooks widen the
    // cameras): the hooks follow its factor, whatever rb2_ultrawide says. They widen views only.
    double native = native_x_renderer::AspectFactor();
    if (native > 1.0) {
      factor = native;
    } else if (native < 1.0) {
      static std::atomic<bool> warned{false};
      if (!warned.exchange(true)) {
        REXLOG_WARN("[ultrawide] NativeXRenderer fills an output taller than 16:9 ({:.4f}); the game's hooks only "
                    "widen views, so the image is stretched vertically (native_x_renderer_fill_screen = false "
                    "keeps 16:9 with bars)",
                    native);
      }
    }
  } else if (REXCVAR_GET(rb2_ultrawide) && width > 0 && height > 0) {
    double aspect = double(width) / double(height);
    if (aspect > kGuestAspect) factor = aspect / kGuestAspect;
  }
  if (g_aspect_factor.exchange(factor) != factor) {
    REXLOG_INFO("[ultrawide] output {}x{}: aspect factor {:.4f}", width, height, factor);
  }
}

}  // namespace rb2

// 0x821E14EC (sub_821E1470, a camera's projection update): r31 the camera, f31 its view's height over width, which the
// frustum and the projection are built from next.
void RB2CameraAspectHook(PPCRegister& r31, PPCRegister& f31) {
  const double factor = g_aspect_factor.load(std::memory_order_relaxed);
  if (factor <= 1.0) return;
  const uint8_t* base = GuestBase();
  if (!base) return;
  const uint32_t camera = r31.u32;
  if (LoadWord(base, camera + kCamTargetTexture) != 0) return;  // renders to a texture: its own aspect ratio
  if (LoadFloat(base, camera + kCamYFov) == 0.0f) return;        // a parallel projection (2D)
  f31.f64 /= factor;
}
