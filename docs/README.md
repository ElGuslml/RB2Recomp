# Documentation

Short notes on each problem found while making the game run, and what was done about it. Each one gives
the symptom, the cause, the fix and how to turn the fix off, so that you can check it on your own machine.
Building the game, its configuration and how the SDK is modified: [development.md](development.md).

| Note | Status |
|---|---|
| [boot-exception-filter.md](boot-exception-filter.md): the game closed at its start (a deliberate write to address 0 that the console turns into the start of the main loop) | Fixed (`src/boot.cpp`) |
| [song-audio-key.md](song-audio-key.md): some songs never finished loading, their previews silent (the encrypted audio's key) | Fixed (`src/song_key.cpp`, SDK `XeKeysSetKey` / `XeKeysAesCbc`) |
| [cpu-gpu-waits.md](cpu-gpu-waits.md): a core at 99 % at all times (the graphics library's waits for the GPU) | Fixed (`src/gpu_wait.cpp`) |
| [character-faces.md](character-faces.md): the band's faces as a mosaic of colored noise (textures the game builds on the GPU and reads back) | Fixed (`readback_resolve = "full"` in `src/startup.cpp`) |
| [xenos-render-scale.md](xenos-render-scale.md): the launcher's render scale above 1x gave no sharper image on the Xenos path, only more GPU work | Changed (`src/options.cpp`: 1x on the Xenos path) |
| [controller-gh3-layout.md](controller-gh3-layout.md): a controller or the keyboard plays guitar as in Guitar Hero III (a fret pressed strums), on the game's own joypad guitar controller | Built, not played yet (`src/controller_layout.cpp`, the launcher's Play style) |
| [instruments.md](instruments.md): a controller or the keyboard as a guitar or drums, the PC's microphone for the vocals | Set up (`src/startup.cpp`, `launcher/game.h`) |
| [native-x-renderer-rb2.md](native-x-renderer-rb2.md): NativeXRenderer, the native renderer, draws the game (its tiled final image, the faces the game reads back) | The default renderer (`src/native_x_renderer_rb2.cpp`; the launcher's renderer cards) |
| [fence-stamps.md](fence-stamps.md): the graphics library's fence stamps made the renderers copy and compare memory every frame | Fixed (`src/fence_stamps.cpp`) |
| [ultrawide.md](ultrawide.md): black bars at the sides on a screen wider than 16:9 | First version (`src/widescreen.cpp`; the launcher's image format); the menus' own black bars (`rb2_menu_bars`) |
| [compiling-shaders.md](compiling-shaders.md): with NativeXRenderer, stutters the first time something is shown | Pipeline list (`src/ark.cpp`; the launcher's "Compiling shaders") |
| [screen-effects.md](screen-effects.md): the bloom, depth of field, color looks, film grain, trails and film frame rate | Switches (`src/screen_fx.cpp`; the launcher's screen effects) |
| [frame-rate.md](frame-rate.md): 120, 144, 160, 165 or 240 FPS | First version (`src/framerate.cpp`; the launcher's frame rate row) |
| [audio-mixer-barrier.md](audio-mixer-barrier.md): the sound stops, two processors stay at 100 % and a song never ends (a race between the audio library's two mixing threads) | Fixed (`src/audio_barrier.cpp`) |
| [guitar-effects.md](guitar-effects.md): the guitar's sound effects without a Rock Band guitar (its effects switch) | The launcher's effect and the D-pad (`src/guitar_fx.cpp`) |
| [highway.md](highway.md): the note highway's size, length and perspective, as in GH Warriors of Rock | The launcher's Mods > Highway (`src/highway.cpp`) |
| [gameplay.md](gameplay.md): Mods > Gameplay: no strum limit, the hit window's presets, sustain leniency, infinite front-end, RB2's own margins | Options (`src/gameplay.cpp`) |
| [quit-prompt.md](quit-prompt.md): B on the title screen asks whether to quit | The SDK's prompt (`src/quit_prompt.cpp`) |
| [intro.md](intro.md): the logos and the intro cinematic before the title | A launcher switch (`src/intro.cpp`) |
| [autoplay.md](autoplay.md): the game plays a part itself | A launcher row (`src/autoplay.cpp`) |
| [audio-latency.md](audio-latency.md): the sound about 90 ms late (measured) | 4 frames queued; Low latency audio about 21 ms (`src/startup.cpp`) |
| [dlc.md](dlc.md): the songs of downloadable content | The launcher's DLC page, packages read in place (`launcher/game.h`) |
