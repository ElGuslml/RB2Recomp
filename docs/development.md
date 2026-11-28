# Building and developing RB2Recomp

RB2Recomp is a static recompilation of **Rock Band 2** (Xbox 360, 2008) to native Windows, built on the
[ReXGlue SDK](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ and compiled. It is
drawn by [NativeXRenderer](native-x-renderer-rb2.md) (Vulkan), which draws the game's Direct3D calls on the PC's GPU;
ReXGlue's emulation of the Xbox 360 GPU, Xenos (derived from [Xenia](https://xenia.jp)), is the alternative. The other
notes in [`docs/`](README.md) describe each problem found and what was done about it.

## Requirements

- Git, [CMake](https://cmake.org/) 3.25 or newer, [Ninja](https://ninja-build.org/),
  [LLVM/Clang](https://github.com/llvm/llvm-project/releases) (MSVC alone does not build this) and the Windows SDK.
- Python 3 (glslang needs it to configure the Vulkan backend).
- Your own copy of the game: extract the content of your disc or ISO with
  [extract-xiso](https://github.com/XboxDev/extract-xiso/releases) and copy all of it into `assets/`, so that
  `assets/default.xex` exists (title ID `45410869`, version 0.0.0.3, XDK 2.0.7645, the disc sold in the USA). The
  expected executable has CRC32 `5EE01758`; `RB2Recomp.exe` warns at startup if yours is a different version. See
  [`assets/README.md`](../assets/README.md).

## Building

```powershell
git clone --recursive <repository URL> RB2Recomp
cd RB2Recomp
# copy your game files into assets\ first: the build recompiles assets\default.xex
cmake --preset win-amd64-release
cmake --build --preset win-amd64-release
```

- If you cloned without `--recursive`: `git submodule update --init --recursive`.
- The first build translates `default.xex` into C++ (`generated/`) and builds the SDK: it takes a while. If it stops
  with "precompiled header ... has been modified", run the build command again.
- Presets: `win-amd64-release`, `win-amd64-relwithdebinfo`, `win-amd64-debug`.

## Running

```powershell
.\out\build\win-amd64-release\"Rock Band 2 Launcher.exe"   # choose the options, then Play
.\out\build\win-amd64-release\RB2Recomp.exe                # or start the game directly with the saved options
```

- Game files are found in `assets\` next to `RB2Recomp.exe`, otherwise in the repository's `assets\`.
  `--game_data_root=<folder>` points somewhere else. `"Rock Band 2 Launcher.exe" --launcher_first_run` installs them
  again from an ISO.
- The saves, the achievements and the playtime go to the current profile of the launchers' shared store
  (`%APPDATA%\ElGuslml Recomps`); the shader cache to `userdata\` next to `RB2Recomp.exe` (if that folder cannot be
  written, for example under Program Files, to `Documents\rb2`). Logs go to `logs\`.

## Configuration

| File (next to `RB2Recomp.exe`) | What it holds |
|---|---|
| `rb2.toml` | Base settings. Created with the defaults if it is missing; a default setting the file lacks is appended at startup. |
| `rb2_options.toml` | What Rock Band 2 Launcher saves. Loaded after `rb2.toml`. |

Command-line options (`--name=value`, for example Steam launch options) win over both files, for example
`--fullscreen=false --window_width=1920 --window_height=1080`, `--native_x_renderer=false` (the Xenos path),
`--rb2_frame_rate=120` (60, 120, 144, 160, 165 or 240; [frame-rate.md](frame-rate.md)), `--rb2_ultrawide=true`
([ultrawide.md](ultrawide.md)), `--rb2_autoplay=all` ([autoplay.md](autoplay.md)), `--anisotropic_override=0` (off;
5 = 16×).

## The launcher

Rock Band 2 Launcher is [RecompLauncher](https://github.com/ElGuslml/RecompLauncher) (`recomp_launcher/`, a submodule:
the launcher of every one of these recompilations, SDL3 + Dear ImGui) with this game's profile in `launcher/`:
`launcher/game.h` (names, the disc, the look, the options), `launcher/game.cpp` (the game's own texts),
`launcher/palette.h` (its colors) and `launcher/art/`, and its resources in `res/launcher.rc`. `installer/rb2.iss` is
its Inno Setup installer. The icon is `res/icon.svg` and `res/icon_small.svg` (a drum head with the launcher's art
printed on it, two drumsticks behind: the Rock Band recompilations' icon, each with its own head); `res/make_icon.mjs`
builds `res/icon.ico` from them, and `installer/make_images.ps1` the installer's images. recomp-tools'
`tools/release/Package-Release.ps1 -Game rb2 -Version x.y.z -WithGameInput` makes a release's zip and installer.

## How the SDK is modified

`thirdparty/rexglue-sdk` is [ElGuslml/rexglue-sdk](https://github.com/ElGuslml/rexglue-sdk), branch `ghmetal` (the
`recomp` line and the changes made since for the Guitar Hero games): the official ReXGlue SDK's nightly of 2026-10-02
(v0.10.0 and 24 later commits) with the changes this project, the Guitar Hero recompilations, KameoRecomp, GRAWRecomp
(Ghost Recon Advanced Warfighter), POTCAWERecomp (Pirates of the Caribbean: At World's End) and
[NativeXRenderer](https://github.com/ElGuslml/NativeXRenderer) need, one commit each. None of the general fixes is
specific to one game, and the options they add are off by default (this game sets the ones it needs in
`src/startup.cpp`); the ones for NativeXRenderer change nothing while it is off. The branch's `RECOMP.md` lists them,
and each commit message explains its change.

`native_x_renderer/` is NativeXRenderer, a submodule: a native renderer that hooks the game's Direct3D library. This
game's side of it (its hooks and the map of the game's Direct3D library) is in `src/native_x_renderer_rb2.cpp` and
[`native-x-renderer-rb2.md`](native-x-renderer-rb2.md).

## The game's own code

Rock Band 2 runs on Harmonix's Milo engine, not on the Guitar Hero games' (Neversoft's): none of their hooks applies
here, while their SDK fixes, launcher, renderer and tools do. The game's changes are `REX_HOOK_RAW` functions and
`[[midasm_hook]]`s (`rb2_functions.toml`) in `src/`, each with its note in [`docs/`](README.md). The game's files are
read from its ARK archives (`src/ark.cpp`: the header decrypted with Harmonix's keystream).
