// rb2 - quitting from the title screen with B (src/quit_prompt.cpp, docs/quit-prompt.md).
#pragma once

namespace rb2 {

// Gives the SDK's quit prompt its condition: the title screen is up (once; from Rb2App::OnPostSetup).
void RegisterQuitPrompt();

}  // namespace rb2
