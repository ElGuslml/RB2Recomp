# The main loop started from the game's exception filter

**Symptom.** Without this fix the game closed about 13 seconds after it started, before the intro video. The log
showed `Unhandled guest access violation: write of guest 0x00000000` on the main thread (`lr=821D062C`).

**Cause.** The game crashes on purpose. Its `main` (`sub_821D3570`) builds the application object and passes it to
`sub_821D0608`. That function makes `sub_821D05E0` the top-level exception filter, then writes to address 0. On the
console the kernel hands that access violation to the filter. The filter removes itself and calls the game's main loop
(`sub_821D0368`), which never returns, so the whole game runs inside the exception filter.

The filter is the game's own code (the XDK's `SetUnhandledExceptionFilter`, statically linked, `sub_826833C0`). The
runtime cannot deliver a guest access violation to it, so the write ended the game.

**Fix.** `src/boot.cpp` replaces `sub_821D0608` with what the console does, without the fault. It stores the
application object where the filter reads it (`0x82A5D9C0`) and runs the filter's body (`sub_821D05E0`) directly, on
the same thread. The log line `[boot] the main loop started as the game's exception filter would` shows that it ran.

**Turning it off.** There is no switch: the game cannot start without it.
