# The songs' audio key

**Symptom.** Some songs (Eye of the Tiger, Rebel Girl and the others whose audio file is of version 12) stayed on
the loading screen for good, and their previews in the song list were silent. The menu music played.

**Cause.** A song's audio is a `.mogg` file (Harmonix's multitrack Ogg Vorbis), encrypted. Of the disc's 396, 312
(version 11) use one fixed key. The other 84 (version 12) take their key from the file's header, decrypted with a key
the game hands to the console's hypervisor (`XeKeysSetKey`, title key `0xE0`, the 16 bytes at `0x82A08114`) and then
uses through it (`XeKeysAesCbc`). The runtime had both functions as stubs, so the key was garbage.

The hypervisor does not use the key as the game gives it, either. With the game's bytes the audio is still garbage.
The key that works is the one the community's tools use for these files (`01 22 00 38 d2 01 78 8b dd cd d0 f0 fe 3e
24 7f`): with it the audio decrypts to `HMXA`, the header these files carry in place of `OggS`. How the hypervisor
derives it is not known.

**Fix.**
- The SDK implements `XeKeysSetKey` and `XeKeysAesCbc`: a title's 16-byte AES keys, kept as they are given and used
  in AES-128-CBC (a zero IV without a feed).
- `src/song_key.cpp` gives the SDK title key 0 as the console uses it: for the length of the call that decrypts a
  song's key (`sub_82296D70`), the game's 16 bytes are swapped for that key, then put back. The log says
  `[song key] a version 12 song's key decrypted with title key 0 as the console uses it` once.

**Turning it off.** There is no switch: without it those songs cannot be played.
