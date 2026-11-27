# Screen effects that can be turned off

**What.** Six of the game's post-processing effects can be turned off one by one in Rock Band 2 Launcher (Settings >
Graphics, the screen effects) or with their cvars in `rb2.toml`: on by default as on the console, but the film frame
rate, off by default (Gustavo, 2026-11-16: the stage as smooth as the note highway). They are turned off in the game,
so with both renderers.

| Switch | Cvar | What it is |
|---|---|---|
| Bloom | `rb2_fx_bloom` | The glow around lights and bright surfaces |
| Depth of field | `rb2_fx_depth_of_field` | The background blurred in some camera shots |
| Color looks | `rb2_fx_color` | The venues' looks: black and white, sepia, negative, photocopy, posterized colors, tints, contrast |
| Film grain | `rb2_fx_grain` | The grain over the image |
| Trails | `rb2_fx_trails` | Ghost images behind what moves |
| Film frame rate | `rb2_fx_low_fps` | Looks that update the stage only about 24 times a second |

**How the game does them.** A look is a `RndPostProc` (Milo's post-processing settings); the venues switch between 28
of them during a song (`world/shared/fx/gen/post_process_fx.milo`: `film_16mm`, `video_bw`, `film_sepia_ink`,
`photo_negative`, `photocopy`, `video_trails`, `failing`, `all_deploy`...). Every frame the selected look hands its
values to the shader manager as constants and feature flags (`sub_8297FA28`): the noise if its intensity is set, the
color transform unless it is the identity, the posterize, the luminance map, the trails ("hall of time") if their rate
is set, the bloom's passes if its intensity is above 0. The depth of field is a pass of its own (`sub_822F7CC0`) with an
on byte. The film frame rate is the look's `emulate_fps` (24 in the looks seen), which the main loop reads to decide
whether to draw the stage again (`sub_821E3A58`).

**Fix** (`src/screen_fx.cpp`, a `[[midasm_hook]]` in `rb2_functions.toml`). For each effect turned off, that call is
given neutral values (the bloom's, the noise's intensity and the trails' rate 0; the color transform's identity, no
posterize, no luminance map; the depth of field's byte clear), and the look's own values are put back when it returns:
the game's blends between looks never see them, and an effect turned back on shows from the next frame. The film frame
rate is read as 0. Checked in a song with NativeXRenderer: with every effect on, the selected look had bloom 1.5, grain
0.3 and saturation -10, and the shader manager got the depth of field, the color transform and the noise on; with them
off, none. With the film frame rate on, most frames drew 33-37 calls (the HUD over the held stage); off, 600-680 (the
stage in every frame), 60 FPS either way.

**Note.** With the color looks off, the grey image while the band is failing and Overdrive's look are gone too: they
are looks as well. The film frame rate off draws the stage in every frame: more work for the processor and the
graphics card. With the film frame rate on and the game above 60 FPS (`docs/frame-rate.md`), the look's rate is scaled
to the frame rate, so the stage stays at 24 a second.

**The depth of field's strength** (2026-11-27; the row under its switch, `rb2_fx_depth_of_field_strength`: 100, 75,
50, 25 %). Each camera shot's keyframes give the blur: `max_blur` is 1 in 73 % of the venues' keyframes and `min_blur`
0.25 or more in a third (the subject in focus blurred too). `REX_HOOK_RAW(sub_822F7B68)` (NgDOFProc::Set, the only
way the shots' values get in) scales `max_blur` and `min_blur` by the strength; the focal plane stays where the shot
puts it. And on a screen wider than 16:9 the blur's horizontal reach is the console's again: its passes place seven
taps at fixed fractions of the screen (`sub_822F7610`), so with the cameras widened the horizontal blur covered 1.34
times more of the scene than the vertical one at 3440x1440; the horizontal pass gets the game's width scale
(`0x82A05534`) divided by the ultrawide factor.

**Turning them on again.** The switches in the launcher, or `rb2_fx_<effect> = true`.
