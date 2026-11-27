# Ultrawide displays

**Status: a first version (2026-11-16).** Checked at 3440×1440 with NativeXRenderer and on the Xenos path: the title
screen, the main menu, the song list and a song (the band, the note highway, the HUD). Black bars in the menus
(2026-11-27, `rb2_menu_bars`): the first version's bars stayed in the songs (the panel's wrong byte, below); corrected,
to be checked again.

## Symptom

On a screen wider than 16:9 (21:9, 32:9) the game shows its 16:9 image with black bars at the sides. Stretching the
image over the whole screen distorts everything horizontally.

## Cause

The game renders a 1280×720 frame, and its cameras (Milo's `RndCam`) build their projection from a vertical field of
view and the view's height over its width: 0.5625 for the screen.

## Fix

`src/widescreen.cpp` and a `[[midasm_hook]]` in `rb2_functions.toml`, active with `rb2_ultrawide` (the launcher's image
format on a screen or window wider than 16:9) or, with NativeXRenderer, when it fills the screen. The 1280×720 frame is
stretched over the screen (the Xenos path's presenter with `present_letterbox = false`; NativeXRenderer renders at the
screen's aspect ratio itself), and the cameras are widened by the same factor (the screen's aspect ratio over 16:9,
1.34 on 3440×1440):

- `sub_821E1470` updates a camera's projection: it takes the view's height over its width (its screen rectangle's, times
  its target texture's when it renders to one, else the renderer's), then builds the culling frustum and the projection
  from it at `0x821E14EC`. `RB2CameraAspectHook` divides it there by the factor for the perspective cameras that draw to
  the screen: they see more at the sides and keep their vertical field of view (Hor+), and the culling follows.
- The game's menus and HUD are drawn with perspective cameras too, so they keep their proportions in the middle of the
  screen. Cameras that render to textures (the faces, the song list's panels) and parallel projections are left as
  they are.

## Black bars outside a song

The menus are 3D scenes, widened as the rest, but their art was made for 16:9 and ends before the sides; the loading
screens and the videos are 16:9 too. With `rb2_menu_bars` (on; the launcher's Settings > Game) a dialog of the SDK's
ImGui layer covers everything beside the image's 16:9 middle, with either renderer (GH Warriors of Rock's
`ghwor_menu_bars`), except during a song.

A song is told by the note highway's UI panel, `TrackPanel` (`ui/gen/track_panel.dtb`): the game screen polls it in
every frame; it is hidden while the song loads (`finish_load`: `set_showing FALSE`) and shown from the song's intro
(`intro_start`: `set_showing {gamemode get show_track}`). `REX_HOOK_RAW(sub_829BC048)` (TrackPanel's Poll) marks the
time when the panel it polls is shown (its byte at +45: where UIPanel's handler `sub_822BE308` stores `set_showing`,
and what UIScreen's Draw `sub_822BB5C8` tests); the bars stay off while that was in the last 250 ms. A mode without
the track (`show_track` false) keeps the bars. The first version read +44, a flag UIScreen's Poll (`sub_822BC3E0`)
wants clear before it polls a panel: never set in a polled panel, so the bars stayed in the songs.

## With NativeXRenderer

NativeXRenderer renders at the screen's aspect ratio when its image format is "fill the screen"
(`native_x_renderer_fill_screen`, on by default): 3440×1440 from the game's 1280×720 (scale 2.69 × 2), the hook following
its factor whatever `rb2_ultrawide` says. 60 FPS.

## Turning it off

The bars alone: Rock Band 2 Launcher's Settings > Game > "Black bars in the menus", or `--rb2_menu_bars=false`.

Choose 16:9 in Rock Band 2 Launcher's image format (it writes `rb2_ultrawide = false` and, for NativeXRenderer,
`native_x_renderer_fill_screen = false`), or start the game with `--rb2_ultrawide=false`
(`--native_x_renderer_fill_screen=false` with NativeXRenderer).
