# The Xenos path at 1x

**Symptom.** With the launcher's render scale above 1x (its "auto" chose 2x), the image was no sharper than at 1x,
and the GPU worked harder (about 26 % against 17 % on an RTX 4070 Ti).

**Cause.** The game presents each frame from a copy that the runtime does not scale. The runtime says so at start:
`D3D12 draw resolution scaling is enabled, but the swap source is unscaled (1280x720)`. So the scaled drawing never
reaches the screen, and edges step at the window's pixels exactly as at 1x.

(The broken characters' faces seen at 2x had another cause, found later: see `character-faces.md`. They broke at 1x
too.)

**Fix.** `src/options.cpp`: on the Xenos path (NativeXRenderer off) a draw resolution scale above 1 is set to 1x when
the game starts. The log says `[options] draw resolution scale 2x2 set to 1x1 on the Xenos path`. NativeXRenderer,
when this game has it, scales in its own way and is not affected.

**Turning it off.** `rb2_xenos_render_scale = true` in `rb2.toml` (or `--rb2_xenos_render_scale=true`) keeps the
launcher's scale.
