# The audio stops and two processors stay at 100 %

**Symptom.** At some point (seen 40 seconds after the start, and at the end of a song) two of the game's threads go
to 100 % of a processor each and stay there. The sound stops. The menus go on working; a song stops where it is and
never ends (its time is the audio's): the highway still answers the frets, nothing else moves.

**Cause.** A race in the game's audio library (XAudio2, linked into the executable), which the console's scheduling
never loses. The library mixes on two threads, on processors 4 and 5. In a pass (`sub_8269C008`) both run the mixing
graph's stages and meet after each one at a barrier (`sub_8269B4F0`): eight bytes of the engine, one for each
processor. A thread sets its byte and reads the eight until they are every mixing thread's (it clears them and goes
on) or all zero (the other cleared them). There are two such barriers, used in turn, and with an even count of stages
after the first (20 in the menus) the last barrier of a pass is also the first of the next.

So the second thread, waiting at a pass's last barrier, has to see the bytes while they are zero: after the master
cleared them and before it sets its own again in the next pass. On the console it has its processor to itself and
reads them every few cycles. On Windows the processor can be taken from it for longer than that: it comes back to
the master's byte alone, which is neither every thread's nor zero, and the master waits for its byte. Both spin for
good.

**Fix.** `src/audio_barrier.cpp` replaces the barrier (`REX_HOOK_RAW(sub_8269B4F0)`) with one that counts its
rounds: the thread that arrives last ends the round, and a thread that waits leaves when the round it arrived in has
ended, however late it looks. The wait still spins, as the game's: a stage is short.

**Checked** with a temporary probe that slept 12 ms in one wait of 97. With the game's own algorithm both threads
were stuck within seconds, in the state read from the game's memory when it happened by itself: both at the barrier
at +356, its bytes `00 00 00 00 01 00 00 00`, wanted `00 00 00 00 01 01 00 00`. With the rounds: 4,700 such delays
in a row, no thread stuck.

**Turning it off.** `rb2_audio_barrier_rounds = false` in `rb2.toml` (the game's own barrier).
