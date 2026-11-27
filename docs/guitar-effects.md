# The guitar's sound effects without a Rock Band guitar

**Status: built (2026-11-27), not yet checked in the game.**

## Symptom

A Rock Band guitar has a five-way effects switch: wah, flanger, echo, chorus or none for the guitar's track during a
song, its icon on the note highway. With any other guitar (a Guitar Hero one, an adapter) or a controller the effect
never changes from "none".

## Cause

The game reads the switch in `sub_825BD500`, called in every frame by the guitar player's part (`sub_825DBFA0`, unless
the mode turns the effects off: `disable_guitar_fx`, `practice_mode_fx`). It answers -1 (no change) unless the
controller is one of `joypad.dta`'s `five_way_controllers` (Harmonix's own guitars: `strat_xbox`, `strat_xbox_rb2`,
`hx_guitar_ps3`). For those it reads the left trigger, where they give the switch, at five notches: 0 wah, 1 flanger,
2 delay (echo), 3 chorus, 4 none. A value other than the player's effect (4 at a song's start) goes to `sub_825D9B00`,
which sets the effect and its icon.

## Fix

`src/guitar_fx.cpp`, `REX_HOOK_RAW(sub_825BD500)`: the game's answer first, then

- `rb2_guitar_fx` (Rock Band 2 Launcher's Mods > Sound > "Guitar effect"): `switch` (the default: the guitar's switch,
  as on the console), or `wah`, `flanger`, `echo`, `chorus`, `none` for every guitar;
- `rb2_guitar_fx_dpad` (on; Mods > Sound > "Change effects with the D-pad"): during a song a new press of the D-pad's
  left or right steps through the five effects from the one in use (on the keyboard: Shift + Left / Right). The
  buttons are the game's own (`JoypadData+0`: left bit 15, right bit 13, from `sub_82484080`'s table at `0x8207F598`)
  of the pad whose user is the player's (`sub_8247A030`).

The choice is kept per pad from song to song; a Rock Band guitar's switch, moved to another notch, takes over again.
The log says once per pad whether the game reads a switch on it (`[guitar_fx] pad N: ...`) and each change made with
the D-pad.

## Turning it off

`rb2_guitar_fx = "switch"` and `rb2_guitar_fx_dpad = false` (the launcher's two rows, or `--rb2_guitar_fx_dpad=false`):
the hook then returns the game's own answer.
