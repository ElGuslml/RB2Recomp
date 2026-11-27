# Skipping the intro

**Status: built (2026-11-27), not yet checked in the game.** Rock Band 2 Launcher's Settings > Game > Starting the
game > "Skip the intro videos" (`rb2_skip_intro`, off).

## What the game shows before the title

Four logos (ESRB, MTV Games, Harmonix, EA) while it loads, each for at least 3 s (ui.dta's `min_splash_time`; Splash's
WaitForMinTime `sub_822B6BF0` spins until then), then the intro cinematic (`rb2_cinematic.bik`, 97.8 s), which Start
or A skips on the console. About two minutes in all.

## How it is skipped

`src/intro.cpp`: the logos' minimum time is not waited for (`REX_HOOK_RAW(sub_822B6BF0)`), so each logo stays as
long as the loading after it; and the cinematic is seen as ended once its screen is up: MoviePanel::Poll
(`sub_825687C8`) asks its movie whether it plays (`sub_82618F28`); for the panel `intro_movie_panel`, with no screen
transition under way, the answer is "ended" once, so the panel's own `movie_done` goes to the title, as the movie's
end or a press of Start would. The log says `[intro] the intro cinematic skipped`.

## Turning it off

The launcher's switch off, or `--rb2_skip_intro=false`.
