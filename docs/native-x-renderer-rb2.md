# NativeXRenderer in Rock Band 2

The game's side of NativeXRenderer (`native_x_renderer/`, the library that hooks a game's Direct3D calls and draws on
the host with Vulkan). The hooks and the profile are in [`src/native_x_renderer_rb2.cpp`](../src/native_x_renderer_rb2.cpp);
the library's checklist is `native_x_renderer/docs/integrating-a-game.md`.

**Status (2026-11-16):** NativeXRenderer draws the title, the menus, the song list and songs as the Xenos path does
(screenshots compared at the same spots at 1x; also run at 2x), the characters' faces and instruments included; 60 FPS. The
observer matches every draw call. **The default renderer** since Gustavo's play test (2026-11-16,
`kNativeXRendererDefault` in `launcher/game.h`): a launcher without a renderer chosen draws with it.

## The addresses

- The game links the XDK Direct3D library of 2.0.7645 at about `0x826B0000`-`0x826D9xxx`. No mapped game had this XDK;
  each function was paired with GH Metallica's (2.0.7978) by instruction similarity and read in this executable.
- **The device layout** is GH Metallica's for the draw flush (the dirty masks, the constants, the fetch and bool/loop
  constants, the seven register groups, the fence `+10908`, the write-back block `+10896`, the flags `+10940`). The
  block of current objects is 8 bytes lower (index buffer `+12436` ... tile rectangles `+12752`), the vertex declaration
  4 lower (`+11820`); the inline draw's end is `+13444`. The resource objects are GH Metallica's.
- EndVertices (`sub_826BE568`) is not hooked: the profile's `inline_draw_end` commits the engine's BeginVertices and
  BeginIndexedVertices draws and DrawVerticesUP's inline end.
- `TextureLock` (`sub_826B3B10`, the library's common texture lock) is hooked for the faces (below).

## The frame

The 3D scene is drawn outside any tiling (a clear, about 165 draws into a 1280x720 target, a depth and a color resolve).
The final composite (the scene, the HUD, the note highway, the menus) is a tiled pass: **two tiles side by side**,
640x720 each, 2x MSAA, which EndTiling resolves into the front buffer. NativeXRenderer draws a tiled pass once into
targets of the whole image (its D60); this game's pass needed four library changes (`native_x_renderer/docs/decisions.md`):

| | What the game does | The library |
|---|---|---|
| D167 | EndTiling resolves the tiles into the front buffer itself | one copy of the whole area (black screen before) |
| D168 | The tile surface's pitch is 640, the tile's width | the scissor clamped to the host target, not the pitch (only the left half before) |
| D169 | The song list's rows and panel are rendered to 256x256 and 256x512 textures inside the tiled pass | a surface smaller than a tile keeps its own size |
| D170 | BeginTiling clears the first tile itself, depth included | that clear clears the whole pass (the song list's panels and the score meter missing before: their depth test failed) |

## The faces and instruments

The game builds its characters' faces and its instruments' finishes on the GPU and locks the resolved textures
read-only (`sub_82610690`) to read them on the CPU at a song's load ([character-faces.md](character-faces.md): the Xenos
path needs `readback_resolve = "full"` for the same reason). NativeXRenderer keeps resolves on the host, so it copies a
resolve back into guest memory when the game locks its texture (D171): 12 textures at a song's load, 0.25-2.4 ms each
at 1x, up to 4.2 ms at 2x; none while playing. `native_x_renderer_read_back_locks = false` turns it off (the faces then
show colored noise).

## Antialiasing

FXAA and SMAA (`native_x_renderer_antialiasing`, SMAA by default; the launcher's antialiasing row) are applied to the
copy of the 3D scene before the game's post-processing: the profile's `scene_resolve_caller = 0x8260C9D4`, the scene
renderer's color resolve of the 1280x720 scene target (flags `0x300`), once a frame in every frame with a 3D scene (the
menus' venue, songs; none in the loading screens). The post-processing that follows (the film grain, a blend with the
previous frame's image, resolved at `0x8260CA24`) is not antialiased, so its grain is not taken for edges, and the
HUD, the highway and the menus are drawn after it, sharp. Checked: applied 600 times in 600 frames with each, 60 FPS.

## Ambient occlusion

2026-11-27 (built, to be tuned in the game). The library's XeGTAO (`native_x_renderer_ao`, its D178 and D184; the
launcher's Graphics row, off by default) needs the game's main 3D view: the profile names the scene's color copy
before the post-processing as the upscale point (`upscale_resolve_caller = 0x8260C9D4`, the antialiasing's copy, once
in every frame with a scene), and the library finds the view's start and camera from the draws (D119). The highway
and the HUD are drawn after it, in the tiled composite: no occlusion on them. The game has none of its own. The
radius, `ao_radius = 18`, is in the game's units, inches (a character is about 72 units tall): about 46 cm, GH
Warriors of Rock's 0.5 m; `native_x_renderer_ao_radius` overrides it and `native_x_renderer_ao_debug` shows it.
Computed at half resolution (`src/startup.cpp`'s `native_x_renderer_ao_resolution = "half"`). The log's camera line
in a song: near 6, far 6000, fields of view 73.2 x 34.5 degrees at 3440x1440 (ultrawide), applied in every frame
with a scene.

Without DLSS or FSR 3.1 (this game has neither) XeGTAO's noise is the same in every frame and only its spatial
denoise removes it: two passes left grain on the characters' skin at every quality and at full resolution
(Gustavo's captures of the occlusion alone, `native_x_renderer_ao_debug`). The library's D187 lets a game choose:
here (`src/startup.cpp`) four passes, each blurring more (`native_x_renderer_ao_denoise_blur = 0.5`, XeGTAO's 1.2),
and above 60 FPS the noise changed every frame (`src/options.cpp`: `native_x_renderer_ao_noise_moves`), which the
eye averages away; the strength 1.5 (`native_x_renderer_ao_strength`). Gustavo, 2026-11-27, Ultra at half resolution
at 160 FPS: smooth in a song. The launcher's quality row only changes XeGTAO's samples (Low 1 slice x 2 steps,
Medium 2 x 2, High 3 x 3, Ultra 9 x 3); the rest is the same for all.

Since the library's D188 (2026-11-28) the light that translucent draws add over a surface (the venues' light beams,
haze, glows) is not darkened with the surface behind it: the view's color is copied before each run of them and the
occlusion takes only the surface's share. On by default; `native_x_renderer_ao_spare_translucent = false` gives the
whole pixel darkened, as before. Nothing of the game's is needed for it.

## Ultrawide

`src/widescreen.cpp` widens the game's cameras ([ultrawide.md](ultrawide.md)) and the profile says so
(`widens_cameras`): NativeXRenderer fills a screen wider than 16:9 (3440x1440 rendered from the game's 1280x720, scale
2.69 x 2), 60 FPS.

## Pipeline list

`45410869.pipelines.list` ([compiling-shaders.md](compiling-shaders.md)): the game's shaders are read out of its archive
(`xbox_shaders` in `main_xbox_0.ark`) by `src/ark.cpp` for the profile's `read_shader_archives`; `title_id` 0x45410869.

## D3D's fence stamps

`src/fence_stamps.cpp`, [fence-stamps.md](fence-stamps.md): in a song, about 15 buffer copies a frame instead of 27.

## Measured

A song at 1280x720, 60 FPS on both paths (RTSS), the process's CPU over 15 s (`threadcpu.ps1`):

| | Cores | Busiest threads |
|---|---|---|
| Xenos path | 0.48 | GPU Commands 20 %, main 11 % |
| NativeXRenderer | 0.40 | main 12 %, NativeXRenderer 9 %, GPU Commands 1 % |

The renderer's own CPU time is about 1.2 ms a frame in songs. At 2x (2560x1440 in a 3440x1440 screen) 60 FPS.

## Not done yet

- DLSS and FSR 3.1 need the game's views marked (`kHasDlaa` false); the shadow quality row.
- The pipeline list from a full play (now from the menus and three songs).

## Turning it off

`--native_x_renderer=false`, or the launcher's Xenos card: the Xenos path draws.
