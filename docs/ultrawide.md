# Ultrawide displays

**Status: a first version (2026-11-16).** Checked at 3440×1440 with NativeXRenderer and on the Xenos path: the title
screen, the main menu, the song list and a song (the band, the note highway, the HUD). The menus' 16:9 art does not
reach the sides (a later version can cover them with black bars, as GH Metallica's does outside a song).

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

## With NativeXRenderer

NativeXRenderer renders at the screen's aspect ratio when its image format is "fill the screen"
(`native_x_renderer_fill_screen`, on by default): 3440×1440 from the game's 1280×720 (scale 2.69 × 2), the hook following
its factor whatever `rb2_ultrawide` says. 60 FPS.

## Turning it off

Choose 16:9 in Rock Band 2 Launcher's image format (it writes `rb2_ultrawide = false` and, for NativeXRenderer,
`native_x_renderer_fill_screen = false`), or start the game with `--rb2_ultrawide=false`
(`--native_x_renderer_fill_screen=false` with NativeXRenderer).
