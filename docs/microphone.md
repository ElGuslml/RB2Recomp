# The singer is not heard

**Symptom.** With a microphone chosen in the launcher, a song's vocal track showed, but no pitch arrow appeared and
nothing the singer sang was scored. The log said the microphone was open and that the game read it.

**Cause.** The game reads its USB microphone through the XDK's microphone library, an older one than the Guitar
Heroes'. For each read it hands the library an XOVERLAPPED with an event; the library clears that event by writing 0
into the kernel object's state (as NT's `KeClearEvent` does), and the read's end sets it. The runtime keeps an event's
state on the host, so that write cleared nothing: after the first read the event stayed set, the game's thread no longer
waited for the microphone, and it handed the singer's part zeroed buffers about 1,500 times a second. The volume
control's requests, which wait in place, clear their own event the same way.

A second, smaller one in the SDK: it dropped recording the game had not read yet above five reads' worth. Rock Band 2
reads 2 ms at a time, so that was 10 ms, less than one period of many recording devices (1024 frames, 21 ms): the game
got about two thirds of the singing.

**Fix.** `src/usb_mic_events.cpp`: before each of the library's requests (`sub_829575D0`), its event is cleared through
the kernel (`KeResetEvent` or `NtClearEvent`, both imported by the game). The SDK's change 131 keeps at least 40 ms
before dropping. Checked with a steady tone through a virtual audio cable: the game hears 48,000 samples a second at the
tone's level, the pitch arrow follows it and the song scores it.

**How to turn it off.** `rb2_usb_mic_events = false` (in `rb2.toml` or `--rb2_usb_mic_events=false`).

## How precisely the pitch is read

**Symptom.** The pitch arrow less steady than it should be, and a vibrato never rewarded above 60 FPS.

**Causes.**
- The game's pitch detector (an autocorrelation on the voice low-passed and reduced to 6 kHz) has a low-pass that is
  only -4 dB at 10 kHz at the 48 kHz it is given: what a PC microphone records between 3 and 10 kHz (harmonics, breath,
  sibilants) folds into the band it analyses. A voice-like tone at 196 Hz read with a deviation of 0.12-0.13 semitones
  and octave errors at each note's start.
- Above 60 FPS, what the console does once a frame of 60 happens more often: the voice's energy and the pitch arrow
  are smoothed by a fixed part a frame (2.7 times faster at 160 FPS), and the vibrato is told by the frames between the
  pitch's turns (3 to 8 of them; a 5.5 Hz vibrato turns every 15 frames at 160 FPS: never accepted).
- Windows can process a microphone as a voice for calls (automatic gain, noise suppression).

**Fix.** `src/vocals.cpp`: the detector reads a copy of the samples low-passed at 2.7 kHz (the game's own samples are
put back after it); the energy's and the arrow's smoothing are given the same strength in time at any frame rate; the
vibrato counter runs 60 times a second and its credit is given back in frames of the real rate. The SDK's change 132
records the microphone as a raw stream. Checked with the virtual cable: a held 196 Hz tone reads 55.00 with a deviation
of 0.01-0.05 semitones; a 5.5 Hz vibrato is accepted 8-11 times a second at 160 FPS, as at 60 (9-12).

**How to turn it off.** `rb2_mic_prefilter = false` (the detector's input as the game reads it), `usb_microphone_raw =
false` (Windows' processing); the smoothing and the vibrato are as the game's at 60 FPS.

## Feedback through speakers

**Symptom.** Singing with speakers, the microphone whistles (feedback).

**Cause.** As on the console, the game plays the singer's voice back through its sound, with reverb (a voice of its
own over the microphone's ring, ~19 ms behind it). The console's microphone was not sensitive and the game turned it
down; a PC condenser microphone near speakers hears its own voice back and the loop builds up. The game's "Mic Volume"
goes down to -11 dB only, and a noise gate would not help: the feedback is louder than any threshold.

**Fix.** `rb2_mic_monitor` (on by default, as on the console; the launcher's Mods > Sound "Your voice in the speakers"):
off, the game's playback voice gets volume 0 when it is made and at every poll (`src/vocals.cpp`: StartPlayback
`sub_822A5060`, SyncPlayback `sub_822A5850`, MicXbox's mute byte). The voice still runs, silent; singing and scoring
are unchanged. Checked: the monitor's volume 0.000 at each frame off, 1.000 on (the game's Mic Volume). With the
monitor on, a lower microphone Gain (the launcher's Controls) or Mic Volume (the game's options) also helps.
