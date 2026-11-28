# Downloadable content (DLC)

**Status: on in the launcher (2026-11-28), to be checked in the game.** The player's DLC folder: the game reads Xbox
360 content packages where they are, as the Guitar Hero recompilations do (`kDlcMode = kFolder` in `launcher/game.h`).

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

## Which packages

No check (`kDlcRule` is empty): every package in the folder is on by default. A Rock Band package holds only folders at
its root (`songs\`), which the launcher's rule cannot name; a folder shared with other games' packages should have
those turned off on the page. Rock Band 3's packages (`45410914`) are made for a later engine.
