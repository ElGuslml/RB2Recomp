# The characters' faces

**Symptom.** In songs the band members' faces, and some instruments' finishes, showed a mosaic of colored noise
instead of skin.

**Cause.** The game builds those textures at run time. It draws them on the GPU into a texture (a render-to-texture
copy, a "resolve") and then reads the result with the CPU. The runtime keeps a resolve's pixels in the GPU's copy of
memory and by default never writes them back to the game's memory, so the CPU read whatever was there before.

**Fix.** `src/startup.cpp` sets `readback_resolve = "full"` in the game's defaults (`rb2.toml`; added to an existing
file that lacks it). Each resolve's pixels are copied back to the game's memory as soon as it is done. The faces come
out right. It costs about 0.1 CPU core in a song, and the frame rate stays at 60 FPS. The delayed modes (`fast`,
`some`) hand the CPU the previous copy of the same memory, which is wrong for a texture built once.

**Turning it off.** `readback_resolve = "none"` in `rb2.toml` (the runtime's default).
