# Downloadable content (DLC)

**Status: working (2026-11-28).** The player's DLC folder: the game reads Xbox 360 content packages where they are, as
the Guitar Hero recompilations do (`kDlcMode = kFolder` in `launcher/game.h`): the AC/DC pack's songs in Quickplay, and
the songs exported from the first Rock Band (below).

## Your DLC folder

Rock Band 2 Launcher's DLC page takes the folder where the player keeps their packages (STFS files: LIVE, PIRS or CON,
in it and its subfolders; the console's `<title ID>\00000002\` layout is fine). The launcher reads each package's
header, groups the packages by the game they were made for, and writes the game's list,
`userdata\0000000000000000\45410869\content_packages.txt`, with those turned on. The game (the SDK's change 80) lists
them as its downloadable content and reads them from their files: nothing is copied, written or deleted. The folder
and the player's choices are kept in `dlc_library.txt` beside the list.

## Why Rock Band's packages work

Rock Band's song DLC, the first game's and Rock Band 2's, is published under the first Rock Band's title ID,
`45410829`; Rock Band 2's executable names it as its alternate title ID (XEX header `0x407FF`), so on the console it
reads those packages. The game enumerates its content with `XamContentCreateEnumerator`, whose `XCONTENT_DATA` has no
title ID: the SDK lists the packages of `content_packages.txt` as the running title's own, and the game reads them as
on the console.

## The songs exported from the first Rock Band

On the console, Rock Band's song export copies the first game's songs to the hard disk: each a saved game of
`45410829` (a `CON` package of content type 1, named after the song: `29fingers`, `blackholesun`, ...) holding the song
as a song DLC does (`songs\songs.dta`, its MIDI and audio; Rock Band 2's disc has their art and data), with the "Rock
Band Song Exporter License" (a `LIVE` package of downloadable content). The launcher and the SDK passed saved games by,
so the game never saw them. Now (RecompLauncher 3.40's `kDlcSavedGames`, the SDK's change 129) the DLC page takes the
first Rock Band's saved games with a `songs` folder (not `netcache`, the music store's data), and the SDK lists them as
downloadable content: the game shows them in Quickplay with the first Rock Band's icon and plays them. Checked with 55
exported songs: `Content packages: 57 listed ... (55 of them saved games ...)`, the songs in the list, 29 Fingers played.
Keep the license package in the folder with them.

## The community's songs made with Onyx

**Symptom (a tester, 0.1.0):** a folder of songs converted to Rock Band 2 with Onyx: the DLC page found "0 packages",
and no song was in the game.

**Cause:** Onyx's Rock Band 2 packages are `CON` packages, saved games (content type 1) of this game's own title ID,
`45410869`, with the `songs` folder at their root, as the songs exported from the first Rock Band are of `45410829`. The
launcher took only those of `45410829` and passed the others by.

**Fix:** `kDlcSavedGames` takes the saved games of both title IDs that hold a `songs` folder (`launcher/game.h`); the SDK
lists them as downloadable content (change 129), and the game reads them as it reads the exported songs. Packages made
for Rock Band 3 (`45410914`) are still not taken: the game cannot play them; convert them to Rock Band 2 with Onyx.

## Which packages

No check (`kDlcRule` is empty): every package in the folder is on by default. A Rock Band package holds only folders at
its root (`songs\`), which the launcher's rule cannot name; a folder shared with other games' packages should have
those turned off on the page. Rock Band 3's packages (`45410914`) are made for a later engine.
