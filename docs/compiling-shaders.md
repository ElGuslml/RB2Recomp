# Stutters the first time something is shown (NativeXRenderer)

**Symptom.** With NativeXRenderer, the first time the game shows something (a menu, a venue, an effect) it can stutter.
The next time it plays smoothly.

**Cause.** NativeXRenderer translates the game's shaders to Vulkan, and the graphics driver compiles each combination of
them with the drawing state (a pipeline) the first time a draw needs it. The renderer keeps every pipeline it compiled
(`userdata\cache\native_x_renderer\45410869.pipelines`) and prepares them at the next start, so only a first time
stutters.

**Fix (NativeXRenderer D129-D136, as in the Guitar Hero games).** The game ships a list of the pipelines found while
playing it, `45410869.pipelines.list` beside `RB2Recomp.exe`. It names each shader by a hash of its code: the code itself
comes from the player's own game files, so nothing of the game is in it. Rock Band 2 keeps all of its compiled shaders in
one file inside its archives (`xbox_shaders` in `gen\main_xbox_0.ark`, 4,478 shaders); NativeXRenderer cannot read the
archives, so the game's side reads that file for it (`src/ark.cpp`). The first time Play is pressed, the launcher shows
"Compiling shaders" while the game's executable, without a window, compiles every listed pipeline for this graphics card
and driver; the game then creates them at its start.

**The list** (2026-11-16, from the menus, the song list and three songs): 257 shaders (22 more the game draws are not in
its files: they compile at their draws), 419 pipelines. "Compiling shaders" took 0.7 s on an RTX 4070 Ti. It will grow
with a full play test.

**Every shader found (NativeXRenderer D189, 2026-11-28).** Harmonix packs `xbox_shaders` with a 4-byte key and a size
before each shader, so a shader can start on any byte; the library looked only at dword offsets and found 4,142 of the
4,478. Those 22 "not in its files" were among the missed ones. Since D189 the list tool finds all of them: a list made
from the same storage on 2026-11-28 (by then with Gustavo's play tests) names 519 of 519 shaders and 996 pipelines.

**How to turn it off.** Skip on that screen starts the game at once; it then compiles at its draws. Without the list file,
or with the Xenos renderer, the launcher does not show it. The tool can be run by hand:
`RB2Recomp.exe --native_x_renderer=true --native_x_renderer_prepare_pipelines=progress.txt`.
