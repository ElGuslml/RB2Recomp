# The waits for the GPU without a busy core

**Symptom.** The game kept one CPU core at 99 % all the time: at the title screen, in the menus and in a song,
with nothing to do.

**Cause.** The game's graphics library (the console's Direct3D) waits for the GPU in six loops: the present, a fence
and four others. Each loop checks again and again until the GPU is done, calling `sub_826BC0A0` on every check. On
the console that costs nothing, but here the main thread spent all its idle time in those loops.

**Fix.** `src/gpu_wait.cpp`, a hook at the entry of `sub_826BC0A0`: a wait spins for its first 100 µs (a short wait is
unchanged), then sleeps in slices of 200 µs. The same approach is used in the other recompilations. Measured at
1280x720 and 60 FPS:

| Where | Before | After |
|---|---|---|
| Title screen | 1.13 cores | 0.19 |
| Main menu | 1.15 | 0.30 |
| A song | 1.24 | 0.28 |

**Turning it off.** `rb2_gpu_wait_sleep_us = 0` in `rb2.toml` (or `--rb2_gpu_wait_sleep_us=0`) waits as the console
does. `rb2_gpu_wait_spin_us` sets how long a wait spins before it sleeps.
