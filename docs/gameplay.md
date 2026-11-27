# Gameplay options (Mods > Gameplay)

**Status: built (2026-11-27), not yet checked in the game.** Rock Band 2 Launcher's Mods > Gameplay (RecompLauncher
3.38). Every option at its default is the console's behavior.

## How the game judges the guitar

A GuitarController turns the guitar's buttons into calls of the BeatMatcher, which hands them to the track's watcher
(GuitarTrackWatcherImpl for guitar and bass; drums and the plain controller have their own). The watcher holds the
song's notes, the hit window's half width (beatmatcher.dta's `(watcher (slop 100))`), the frets held and the sustain
being played. Input is read once a frame, so a press is judged at the frame's song time.

## The options

`src/gameplay.cpp`, ten `[[midasm_hook]]`s in `rb2_functions.toml` and three `REX_HOOK_RAW`s:

| Row (cvar) | Console | What changes |
|---|---|---|
| No strum limit (`rb2_no_strum_limit`) | off | BeatMatcher::Swing (`sub_82654088`) drops a strum within 52 ms of the last one: the hook at `0x826540D4` makes it -1 ms. The bounce rule after it (a strum 52-150 ms after the last, the same direction, within 50 ms of the strum bar's release, forgiven when it hits nothing) stays. Guitar's strum bar only. |
| Infinite front-end (`rb2_infinite_front_end`) | off | A hammer-on is tried only on a fret event (`sub_82667E58`). In the guitar watcher's poll (`sub_82667858`), when the frets held already make the next gem, a HOPO that can be hammered, the attempt is made every frame (never locking it): it hits as the gem enters the window. |
| Hammer-on lock (`rb2_anti_ghosting`) | on | A wrong fret pressed inside a HOPO's window locks its hammer-on (`0x82668064`); off skips the lock. |
| Overstrum keeps the sustain (`rb2_overstrum_keeps_sustain`) | off | The overstrum (`sub_82663398`) ends the sustain at `0x82663408`; on skips that for guitar and bass. |
| HOPOs on chords (`rb2_chord_hopos`) | off | The developers' `$chord_hopos`, read by IsHopo (`sub_82640DB0`, `0x82640E3C`) when a song's notes are built: any note within the song's HOPO threshold whose frets differ from the previous one's is a HOPO. |
| Hit window (`rb2_hit_window`) | original | The watcher's slop (+24, written by the base constructor `sub_82664820`) set to the window's late side for every watcher, the strum's test (`sub_826630E8`) and the hammer-on's early edge (`0x82667EEC`) given the early side: original -100 / +100 ms, wor -116 / +100, yarg -70 / +70, wide -130 / +130. Guitar, bass and drums; the vocals' window is separate. |
| Sustain drop leniency (`rb2_sustain_leniency_ms`) | 0 | A fret of the sustained note let go (FretButtonUp, `0x82667DD4`) does not drop it at once: the watcher's poll gives it that long (song time), forgets it when the note's frets are held again or the sustain ended otherwise, and drops it at the deadline (`sub_82663C10`); a chord's fret pressed again meanwhile (FretButtonDown, `0x82667D3C`) does not drop it. |
| Strum leniency (`rb2_strum_leniency_ms`) | 60 | A strum with the wrong frets inside a note's window waits that long for the right ones (`0x82667C24`). |
| HOPO leniency (`rb2_hopo_leniency_ms`) | 60 | How long after the window a HOPO can still be hammered (`0x82667EF8`) and when it counts as missed (`0x82667E34`). |

The log has one line with the options in effect: `[gameplay] strum limit ...; hit window ...`.

## Input once a frame

The game reads the controllers once a frame (its main loop). The SDK keeps each controller's state current as SDL's
events arrive (an event watch on the UI thread), so a read is at most a few milliseconds old; a press is then judged
at that frame's song time: up to 6.25 ms late at 160 FPS, 16.7 ms at 60 FPS, small next to the ±100 ms window. A press
and release inside one frame is not seen. The audio's own latency (about 100 ms here) matters more: the game's
calibration (its options) moves the window to match.

## Turning it off

Every row at its default (Mods > Gameplay's Reset), or the cvars above with their console values.
