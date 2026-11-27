# Autoplay

**Status: built (2026-11-27), not yet checked in the game.** Rock Band 2 Launcher's Mods > Tools > "Autoplay"
(`rb2_autoplay`: none, others, all).

## What it is

Rock Band 2's own autoplay, in the retail game (its tutorials use it): a player's beat matcher hits every note itself,
and the vocals score each phrase. Each player's config (BandUser) keeps it in its `autoplay` property (+176), which the
player applies at each song's start (GemPlayer `sub_825D8E38`, VocalPlayer `sub_825FA930`: `SetAutoPlay(config's
autoplay)`).

## How

`src/autoplay.cpp` sets that byte just before, from `rb2_autoplay`: none leaves it (the console), others turns it on
for every player but player 1 (the band's first config, BandUserMgr `[0x82B0787C]`'s vector at +40) and off for player
1, all turns it on for everyone. The players are the band's: with one player, "others" changes nothing. The log says
`[autoplay] player N (...): plays by itself`.

## Turning it off

The row at None, or `--rb2_autoplay=none`.
