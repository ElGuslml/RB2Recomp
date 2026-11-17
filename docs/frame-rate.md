# Frame rates above 60

**Status: first version (2026-11-16).** `rb2_frame_rate` (Rock Band 2 Launcher's frame rate row: 60, 120, 144, 160,
165, 240) runs the game at that rate. Checked at 120 and 240 Hz with NativeXRenderer: menus and songs at the chosen
rate (240 held at the display's 160 Hz by V-Sync), a song progressing and failing at the same point as at 60.

## How

The game presents once per vertical blank, and the SDK emulates the console's (60 a second). `src/options.cpp` sets
the SDK's `video_mode_refresh_rate` from `rb2_frame_rate` at startup (with V-Sync off, just under the display's own
rate when the choice is that rate, as in the Guitar Hero games), and the game presents on every vertical blank. Its
clocks are real time: a song's time comes from its audio, the band and the crowd follow it.

What counts frames instead of time is corrected where it is found:
- The venues' film frame rate (the screen effects' "Film frame rate", `docs/screen-effects.md`) holds the stage for
  `120 / fps` frames, 24 a second at 60 frames a second only: it is given `fps × 60 / rate`, so it stays 24 at any rate
  (at 120 FPS the stage was drawn 120 times in 600 frames, 24 a second, as at 60). It is off by default. While it
  holds the stage the characters are not updated either, and the hair and the camera shake below take the look's rate
  as theirs.
- The characters' hair (`CharHair::Poll`, `sub_823E06E8`): one simulation step a frame, its stiffness and friction
  applied per step. It is run once per 1/60 s of frames (half the frames at 120 FPS). With the film frame rate off it
  is given 60 steps a second, not the look's 24: the characters are then updated in every frame, and in the looks with
  a film rate the hair moved 2.5 times too fast, at 60 FPS too.
- The camera shake of some shots (`sub_82328590`): its spring steps by 60 / fps a call and kicks with a fixed chance a
  call. Both are given the rate it is really called at (two `[[midasm_hook]]`s, `0x823285FC` and `0x823287C4`).
- The menus' button legend (HelpBarPanel, `sub_824DFFF8` for each of its 9 slots): its icons switch after a number of
  calls and fade by a step a call. Each slot is run once per 1/60 s of frames.

Checked at 60 and 120 FPS by counting the calls (a temporary probe): the hair 420 steps a second of 420 calls at 60
(7 characters' hair) and 360 of 720 at 120 (6), the legend's slots 540 steps a second at both, the shake's step 1.0 at
60 and 0.5 at 120.

Known to count frames, not corrected yet (a read of the code, 2026-11-17): the vocals' detection of a sung wobble (3 to
8 frames), the lens flares' fades, the sustained notes' tail fading; likely the trails and the lag calibration's one
frame. Everything else the read covered (songs, the band's animation, particles, lights, whammy, Overdrive, the HUD's
meters) is real time.

## Measured

A song with NativeXRenderer at 1280×720:

| Frame rate | FPS | Process |
|---|---|---|
| 60, film frame rate on | 60 | 0.40 cores |
| 120, film frame rate on | 120 | 0.55 cores |
| 120, film frame rate off (the stage in every frame) | 120 | 0.84 cores |
| 240 (V-Sync, 160 Hz display) | ~158 | 0.77 cores |

## Turning it off

60 in the launcher's frame rate row, or `rb2_frame_rate = 60`.
