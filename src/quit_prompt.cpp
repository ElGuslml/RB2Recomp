// rb2 - quitting from the title screen with B (the SDK's quit prompt, rex/ui/overlay/quit_prompt.h; docs/quit-prompt.md).
//
// The title ("PRESS START") is the UI screen `splash_screen` (ui/splash/splash.dta): its panel takes only Start, and the
// screen has no `back`, so B does nothing there on the console. The main menu, `main_screen`, has `(back
// splash_screen)`: B goes back to the title, as on the console (no prompt there; B again on the title asks).
//
// The screens are Milo's UIManager, TheUI, a static object at 0x82A62F80 (its handler sub_822BA3E8 answers
// `current_screen`, `in_transition`, `bottom_screen` from these fields): +40 the transition's state (0 none), +48 the
// pushed screens (a std::list whose sentinel is itself while empty: dialogs pushed over a screen), +64 the current
// screen, whose Hmx::Object name is the char* at +24 (Object's handler sub_8261F4A8). The SDK tests the condition when
// a press of B begins, on the thread that reads the pads (the game's main loop), so the fields are read where they are
// written.

#include "quit_prompt.h"

#include <rex/logging.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>
#include <rex/ui/overlay/quit_prompt.h>

#include <cstdint>
#include <cstring>
#include <mutex>

namespace {

constexpr uint32_t kTheUI = 0x82A62F80;
constexpr uint32_t kTransitionState = kTheUI + 40;
constexpr uint32_t kPushedScreens = kTheUI + 48;
constexpr uint32_t kCurrentScreen = kTheUI + 64;
constexpr uint32_t kObjectName = 24;
constexpr char kTitleScreen[] = "splash_screen";

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

bool OnTitleScreen() {
  auto* kernel = rex::system::kernel_state();
  const uint8_t* base = kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
  if (!base) return false;
  if (Load32(base, kTransitionState) != 0) return false;            // going to another screen
  if (Load32(base, kPushedScreens) != kPushedScreens) return false;  // a dialog pushed over it
  const uint32_t screen = Load32(base, kCurrentScreen);
  if (screen == 0) return false;
  const uint32_t name = Load32(base, screen + kObjectName);
  return name != 0 && std::memcmp(base + name, kTitleScreen, sizeof(kTitleScreen)) == 0;
}

}  // namespace

namespace rb2 {

void RegisterQuitPrompt() {
  static std::once_flag once;
  std::call_once(once, [] {
    rex::ui::SetQuitPromptCondition(OnTitleScreen);
    REXLOG_INFO("[quit_prompt] B on the title screen (splash_screen) asks whether to quit");
  });
}

}  // namespace rb2
