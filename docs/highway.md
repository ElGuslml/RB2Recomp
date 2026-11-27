# The note highway's length, perspective and size

**Status: built (2026-11-27), not yet checked in the game.** Rock Band 2 Launcher's Mods > Highway, as in GH Warriors
of Rock: size (one player), length, perspective, and the notes at the console's speed.

## How the game sets the highway up

Each instrument's highway is a 3D scene with its own camera. The track panel applies a *track configuration*, chosen
by the number of gem tracks (`1_player_wide`, `2_player_wide`, `3_player_wide`, ...; `track/gen/track_paneldir.dtb`):
its script sets the rig's pitch, the camera's field of view and position, the fade at the far end (and the far plane
there), the far end itself (`top_y = fade_start + fade_length + 5`) and a speed. Then the panel's view time (the seconds
a note is on the highway: 2.4 s on Easy to 1.2 s on Expert) gives every track its speed: `top_y / view time`.

## The change

`src/highway.cpp`, three `REX_HOOK_RAW`s (no codegen change):

- `sub_823A97A0` (SetConfiguration, the only code that applies a configuration): the configuration's values are
  changed for the call and put back after it. They are its type properties, a DataArray at +8 of the object
  (TypeProps' vtable `0x8205A108` at +4 is checked first; otherwise the highway stays as on the console and the log
  says so once).
  - **Length** k: `fade_start` × k and `fade_length` × k + 5 (k − 1), so the far end × k; the view time × k. The notes
    appear k times earlier at the same speed; the console's part of the highway stays where it was. At most where the
    highway's models end (y = 269.8): 1 player 2.6×, 2 players 1.9×, 3 players 1.43×.
  - **Size** (one gem track): the camera's position divided by the size, along the line to the strike line, which
    keeps its place on the screen and its width × the size.
  - **Perspective** p: a dolly zoom: the camera moved along its view and the field of view narrowed or widened, so the
    strike line keeps its place and width while the far end's depth over the strike line's becomes the console's to
    the power p (1 player: 25 % puts the camera 5.5 times as far with a 3.9° field of view, 150 % half as far with
    38.6°). Composed with the size, so 100 % keeps the console's perspective at any size.
  - **The highway's foot kept on the screen**: a steeper perspective or a larger size enlarges the part below the
    strike line (the multiplier, the Overdrive meter) more than the strike line, and took it past the screen's bottom
    (perspective 150 %, size 80 %: the console's bottom-of-view point at 108.6 % of the screen's height). That point
    (y = −14.3 with one player) is kept at least where the console has it: the camera lowered along its own up axis,
    which changes no depth (the perspective and the strike line's width stay); the strike line rises a little (1
    player, 150 %: from 83 % to 75.5 % of the screen's height; 150 % at size 80 %: 77 %). Below 100 % nothing moves.
  - **The notes at the console's speed** (with a perspective other than 100 %): the view time × s, s the notes' speed
    at the strike line against the console's for the same width (1 player: 0.67 at 25 %, 0.87 at 75 %, 1.35 at
    150 %).
- `sub_823AA428` (the view time) and `sub_822B05A8` (TrackDir::SetViewTime, its only caller): the view time × the
  panel's factor (length × the speed's).
- `sub_822B05A0` (TrackDir::SetYPerSecond, practice's own speeds): divided by the speed's factor.

The log has one line per configuration applied: `[highway] N gem track(s): camera (y, z) fov ... -> ...; length ...;
the strike line at ... % of the screen's height (console ... %, the camera lowered ...)`.

The camera rig's constants (`track/tracksystem.milo`): scaler.grp turned +40° about X, game.cam −6°; the track on
z = 0 along y, the strike line at y = 0.

## To check in the game

The drums' lanes and the fills / Big Rock Ending at a long length, the HUD over a larger highway, the vocals' track
above a long one, the tutorials, head to head, practice, Breakneck Speed.

## Turning it off

Every row at its default (100 %, the switch off), or `--rb2_highway_scale=100 --rb2_highway_length=100
--rb2_highway_perspective=100`: the hooks then call the game's code unchanged.
