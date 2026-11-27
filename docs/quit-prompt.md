# Quitting from the title screen

**Status: built (2026-11-27), not yet checked in the game.**

## What it does

On the title screen ("PRESS START") B asks whether to quit the game (the SDK's quit prompt): A quits, B closes the
dialog. B does nothing there on the console. On the main menu B still goes back to the title, as on the console; B
again then asks.

## How

`src/quit_prompt.cpp` gives the SDK's prompt a condition (`rex::ui::SetQuitPromptCondition`), tested when a press of B
begins: the game's UI manager (TheUI, a static object at `0x82A62F80`) has no transition (+40 is 0), no screen pushed
over the current one (the list at +48 is empty), and its current screen (+64) is named `splash_screen` (its
Hmx::Object name at +24). The title's script (`ui/splash/splash.dta`) handles only Start; the main menu (`main_screen`)
has `(back splash_screen)`.

## Turning it off

`--quit_prompt=false` (the SDK's switch): the dialog never opens.
