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
  (at 120 FPS the stage was drawn 120 times in 600 frames, 24 a second, as at 60). It is off by default.

Known to count frames, not corrected yet (a read of the code, 2026-11-17): the characters' hair physics (one
simulation step a frame, twice as fast at 120), the camera shake of some shots, the menus' button legend (its icons
cycle and fade per frame), the vocals' detection of a sung wobble (3 to 8 frames), the lens flares' fades and the
sustained notes' tail fading. Everything else the read covered (songs, the band's animation, particles, lights,
whammy, Overdrive, the HUD's meters) is real time.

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
