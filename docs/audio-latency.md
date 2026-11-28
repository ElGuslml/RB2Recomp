# Audio latency

**Status: measured and set (2026-11-27).**

## Symptom

The sound comes about a tenth of a second after the game makes it: strums, the menus' sounds and the song itself
late against the picture and the hands, which the game's own audio calibration has to make up.

## Measured

A temporary probe (a 24 kHz burst each second in the game's sound, found again in Windows' mix by a WASAPI loopback
capture), a song played by the autoplay, a Focusrite Scarlett on 48 kHz:

| Output | Game frames queued | From the game's frame to the driver |
|---|---|---|
| Shared (Windows' mix) | 8 (the SDK's default) | 90.9 ms |
| Shared | 4 | 70.0 ms |
| Exclusive ("Low latency audio") | 8 | about 53 ms |
| Exclusive | 2 | about 21 ms |

The USB transfer and the converter come after these, the same in every mode.

## The settings

`src/startup.cpp`: `audio_maxqframes = 4` (the least the SDK allows for the shared output), and for Rock Band 2
Launcher's Settings > Game > "Low latency audio" (`audio_wasapi_exclusive`, off by default) 10 ms kept in the device
and `audio_wasapi_exclusive_queue = 2`. With the exclusive output other programs are not heard while the game holds the
device. After a change, redo the game's audio calibration (its Options).

## Turning it off

`audio_maxqframes = 8` in rb2.toml (the SDK's default); "Low latency audio" off in the launcher.
