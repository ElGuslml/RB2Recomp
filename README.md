<p align="center">
  <img src="res/icon.svg" width="200" alt="RB2Recomp icon">
</p>

<h1 align="center">RB2Recomp</h1>

<p align="center">
  <a href="https://discord.gg/XQtM5TmNs8"><img alt="Discord: join the server" src="https://img.shields.io/badge/Discord-Join%20the%20server-5865F2?style=for-the-badge&logo=discord&logoColor=white"></a>
  <a href="https://ko-fi.com/elguslml"><img alt="Ko-fi: support me" src="https://img.shields.io/badge/Ko--fi-Support%20me-FF5E5B?style=for-the-badge&logo=kofi&logoColor=white"></a>
  <a href="https://x.com/ElGuslml"><img alt="X: follow @ElGuslml" src="https://img.shields.io/badge/X-Follow%20%40ElGuslml-000000?style=for-the-badge&logo=x&logoColor=white"></a>
  <a href="https://github.com/ElGuslml/ElGusRecomps"><img alt="More games: ElGus Recomps" src="https://img.shields.io/badge/More%20games-ElGus%20Recomps-2f6b45?style=for-the-badge&logo=github"></a>
</p>

🥁 **Play Rock Band 2 on your PC, natively.** The Xbox 360 game (2008), recompiled to run directly on Windows: no
emulator to set up, sharp graphics, wide screens, high frame rates, and your Xbox 360 guitar, drums and microphone.

> [!IMPORTANT]
> 💿 **You need your own original copy of the game.** This project does not include any of the game's files, and
> never will.
> - To play, you need an Xbox 360 copy of *Rock Band 2* that you own (the disc sold in the USA).
> - You make an image (ISO) of your own disc, and the launcher installs the game from it.
> - Please do not ask for the game's files, and do not share them or links to them.
>
> This project is not affiliated with or endorsed by Microsoft, Harmonix, MTV Games or Electronic Arts.

> [!NOTE]
> 🧪 **Version 0.0.1, an early test build.** If something goes wrong, or your instruments do not play as they
> should, please [tell us](#-reporting-a-problem)!

## 🎮 How to play

1. **Get the latest version:**
   - **the installer** (`RB2Recomp-...-setup.exe`): installs for your Windows user, no administrator rights needed,
     with a Start menu shortcut; or
   - **the zip** (`RB2Recomp-...-win64.zip`): extract it into any folder you can write to (not `Program Files`).
2. **Open Rock Band 2 Launcher.** The first time, it asks for the ISO of your game, checks it and installs the game
   files (about 4.6 GB), then asks you to create your profile. You only do this once.
3. **Pick your settings and press PLAY.** 🎉
4. **Calibrate:** in the game's options, calibrate the audio and video lag once, so that the notes match what you hear
   on your own speakers or headphones.

### 💻 What you need

- Windows 10 or 11 (64-bit).
- A graphics card with up-to-date drivers that support Vulkan (practically any card from the last ten years).
- The [Microsoft Visual C++ Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe) (most PCs already
  have it).
- An Xbox 360 guitar, drum kit or USB microphone, or an Xbox One guitar or drum kit (through Microsoft GameInput, which
  the installer and the launcher offer to install). Any other controller can play the guitar, the drums or sing, and
  the keyboard can play the guitar or the drums.
- To sing: any microphone connected to the PC, and a controller for the singer.

## ✨ Features

- 🎸 **Your band's instruments:** an Xbox 360 guitar (whammy bar, effects switch and Overdrive included), drum kit and
  USB microphone work as on the console. Any other controller plays the guitar, the drums or sings, and the keyboard
  can be a guitar (frets on D F J K L) or a drum kit. Each controller's buttons can be reassigned in the launcher, and
  a whammy bar that reads pressed at rest or does nothing, or a tilt that gives no Overdrive (some third-party
  guitars), can be assigned there.
- 🎤 **Sing:** any microphone on your PC is the game's USB microphone. Choose it in the launcher, and choose which
  controller sings. The pitch is read steadily at any frame rate, vibrato included, and your voice in the speakers can
  be turned off if your microphone feeds back ([details](docs/microphone.md)).
- 🎛️ **Guitar effects with any guitar:** wah, flanger, echo and chorus for a guitar without Rock Band's effects switch,
  or the D-pad's left and right stepping through them during a song ([details](docs/guitar-effects.md)).
- 🖥️ **Sharp, native graphics:** the game is drawn by your graphics card at your screen's resolution, with smooth
  edges (SMAA or FXAA) and sharper textures.
- 🔍 **Upscaling:** AMD FSR 1 or NVIDIA NIS, on any graphics card, with their quality and the internal resolution, for
  a 4K screen or a slower graphics card.
- 🌗 **Ambient occlusion:** soft shadows in the corners, the folds and where the band touches the stage (XeGTAO, Low to
  Ultra).
- ⚡ **High frame rates:** 60 FPS as on the console, or 120, 144, 160, 165 or 240 FPS if your monitor supports it
  (experimental), with the songs at their speed and in sync ([details](docs/frame-rate.md)).
- 📺 **Wide and ultrawide screens:** the stage fills 16:9, 21:9 and wider screens; the menus, made for 16:9, keep black
  bars at the sides if you want ([details](docs/ultrawide.md)).
- 🔊 **Low latency audio:** the game's sound reaches your speakers about 70 ms after the game plays it, and about
  21 ms with the launcher's optional **Low latency audio** (exclusive mode) ([details](docs/audio-latency.md)).
- 🛣️ **Your note highway:** in the launcher's **Mods** tab, its scale with one player, its length (the notes seen
  earlier at the same speed, as in Clone Hero), its perspective, and the notes at the console's speed with it
  ([details](docs/highway.md)).
- 🎯 **Gameplay options:** no strum limit (the console drops a strum within 52 ms of the last), hit window presets
  (Original, Warriors of Rock, YARG, Wide, each with its values), sustain drop leniency (0-200 ms), an infinite
  front-end for hammer-ons and pull-offs, and Rock Band 2's own rules and margins; all as on the console by default
  ([details](docs/gameplay.md)).
- 🤖 **Autoplay:** Rock Band 2's own, the one its tutorials use: the rest of the band played by the game while you play
  your part, or the whole band to watch a song ([details](docs/autoplay.md)).
- ⌨️ **An on-screen keyboard:** name your band and your character with the controller.
- ⏭️ **Skip the intro:** the logos end as soon as the game has loaded, without the intro movie (optional;
  [details](docs/intro.md)).
- 🚪 **Quit from the title screen:** B on "PRESS START" asks whether to quit ([details](docs/quit-prompt.md)).
- 👤 **Profiles:** your saves, achievements and playtime in a profile shared by all the ElGus Recomps launchers.
- 👥 **Play together:** the first controller to press a button plays with your profile; the other controllers join as
  its guests, as on the Xbox 360.
- 🎶 **Downloadable content:** point the launcher's DLC tab at the folder where you keep your Xbox 360 packages: Rock
  Band's song packages and the songs exported from the first Rock Band add their songs to Quickplay's song list, read
  from where they are, nothing copied ([details](docs/dlc.md)).
- 🏆 **Achievements:** a notification when you unlock one, and all 50 in the launcher or with F7 in the game.
- 🌍 **Languages:** the launcher in English, French, German, Italian and Spanish; the game in English, as the disc
  sold in the USA.

## 🔧 Better than the original

Some things come from the game itself and happen on an Xbox 360 too. They are changed here, and each change can be
turned off (the [notes](docs/README.md) say how):

- 🎬 **The stage at the full frame rate.** Some of the venues' looks show the stage only about 24 times a second, as
  film does, while the note highway stays smooth. Here the stage moves at the full frame rate; **Settings → Effects →
  Film frame rate** brings the film look back ([details](docs/screen-effects.md)).
- 🎛️ **Screen effects you can turn off.** Bloom, depth of field (and its strength), the venues' color looks, film grain
  and trails each have a switch in the launcher's **Settings → Effects** (all on by default, as on the console)
  ([details](docs/screen-effects.md)).

## 🧭 Rock Band 2 Launcher

Everything is set up from **Rock Band 2 Launcher**, with the mouse, the keyboard or a controller:

| Tab | What you find there |
|---|---|
| ▶️ **Play** | Start the game, and see your settings and achievements at a glance. |
| 🎶 **DLC** | Your DLC folder: the game reads your packages from there, nothing copied. They are grouped by the game they were made for, each with its switch. |
| 🏆 **Achievements** | All 50 achievements, the ones you have unlocked and when. |
| 🧩 **Mods** | **Highway:** its scale with one player, its length (the notes seen earlier at the same speed), its perspective, and the notes at the console's speed with it. **Gameplay:** no strum limit, the hit window, sustain drop leniency, infinite front-end, the hammer-on lock, an overstrum keeping the sustain, HOPOs on chords, the strum and HOPO leniencies. **Sound:** the guitar's effect, the D-pad changing it. **Tools:** autoplay, the developer's keys. |
| 🎮 **Controls** | Your guitars, drum kits, controllers and keyboard: what each button or key does, and which controller plays the guitar, the drums or sings. The keyboard as a guitar or a drum kit. Xbox One instruments, and GameInput to install when it is missing. A whammy bar's and a tilt's assignment. Your microphone: device, gain and level. |
| ⚙️ **Settings** | **Display:** monitor, fullscreen or window, resolution, image format (fill a wide screen or keep 16:9), frame rate, V-Sync. **Graphics:** renderer, graphics card, upscaling (AMD FSR 1, NVIDIA NIS) with its quality and the internal resolution, antialiasing (SMAA, FXAA), sharpness, anisotropic filtering, ambient occlusion. **Effects:** the game's screen effects and the film frame rate. **Audio:** output device, channels, volume (up to 200 %), mute in the background, Low latency audio. **Game:** the launcher's language, the menus' black bars, the intro videos skipped. **Updates:** your version. |
| 👤 **Profile** | Your picture at the top right: hours played, streaks, your week, your games and your favorite achievements. |

Your choices are saved as soon as you make them. When you quit the game, the launcher comes back.

**Tips:**
- 🎤 **To sing:** in **Controls → Microphone**, choose your microphone and sing as loud as in a song: the level bar
  should reach the yellow without touching the red (change **Gain** if not). Then choose the singer's controller and
  set its **Instrument** to **Vocals**. Headphones help: with speakers, the microphone hears the song too.
- 🔊 **Low latency audio:** turn it on in **Settings → Audio** first, then calibrate in the game.
- 🚪 On the title screen ("PRESS START"), press **B** (the red fret) to quit the game.
- 🎮 **Steam Big Picture:** add `Rock Band 2 Launcher.exe` as a non-Steam game and play from your couch.
- 🛡️ **"Windows protected your PC":** the programs are not signed by a company, so Windows may warn you the first
  time. Click **More info**, then **Run anyway**.

## 🐞 Reporting a problem

Something looks wrong, sounds wrong, or crashes? Tell us on [Discord](https://discord.gg/XQtM5TmNs8), with:
- where in the game it happened, and a screenshot if you can;
- the latest files in the `logs` folder next to the game: `rb2_NNN.log`, and if the launcher misbehaved,
  `launcher_NNN.log` (with its `.dmp` file if there is one).

If something looks wrong, try the other renderer: in the launcher, **Graphics → Xenos** (it emulates the Xbox 360's
graphics instead), and tell us whether it happens there too.

### Known issues

- 💿 Only the disc's version of the game: its title update is not supported yet. The game looks for it at each start
  and goes on without it.
- ⚡ Above 60 FPS is experimental: the lens flares and the fading tails of long notes may change too fast.

## ❤️ Support

If you enjoy rocking out to Rock Band 2 on your PC, you can support the work on [Ko-fi](https://ko-fi.com/elguslml) ☕.
For news about the next updates, follow [@ElGuslml on X](https://x.com/ElGuslml) and join the
[Discord](https://discord.gg/XQtM5TmNs8). And if you'd like more Xbox 360 classics running natively, the other
recompiled games are at [ElGus Recomps](https://github.com/ElGuslml/ElGusRecomps).

## 🛠️ For developers

RB2Recomp is a *static recompilation*: the game's original Xbox 360 code is translated to C++ and compiled for Windows,
on top of the [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk). It is drawn by
[NativeXRenderer](https://github.com/ElGuslml/NativeXRenderer), a renderer that draws the game's graphics calls
natively on Vulkan.

- [Building and developing](docs/development.md): requirements, building from source, configuration, how the SDK is
  modified.
- [`docs/`](docs/README.md): a short note on each problem found and how it was solved.

## 🤖 A note about AI

This project is developed with the help of AI ([Claude](https://claude.ai), by Anthropic). I know it's a touchy
subject for many people, so I want to be open about it and explain how the work is done:

- 🎮 **The game is still the original game.** Its code is translated by the ReXGlue recompiler, not written by an
  AI, so it plays as it did on the Xbox 360: the same songs, the same charts, the same scoring.
- 🧪 **Every change is tested by hand.** I play each fix and improvement myself before it is released, and check it
  against how the game behaves on the console: the notes in time with the music, its graphics, its sound and how it
  feels to play.
- ⚡ **Performance is measured, not guessed.** CPU use, frame times, GPU time and the delay between the game and your
  speakers are measured on real hardware before and after each change, so that the game runs smoothly and doesn't
  waste your computer's resources.
- 🙌 **Claude helps with the research and the code;** the decisions, the testing and the care for the game are mine.

If something doesn't run as well as it should, it's a bug like any other: tell us on
[Discord](https://discord.gg/XQtM5TmNs8), and it will get fixed. Thanks for giving this game a try! 💙

## 🙏 Credits

- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), whose runtime is derived from [Xenia](https://xenia.jp).
- The Guitar Hero recompilations ([GHWoRRecomp](https://github.com/ElGuslml/GHWoRRecomp) and its kin), whose SDK
  fixes, launcher and renderer this game shares.
- The Rock Band modding community, whose documentation of the game's files helped read its archives and songs.
- [extract-xiso](https://github.com/XboxDev/extract-xiso), for extracting game files.
- Developed by Gustavo Garcia with the help of Claude (Anthropic): see [the note about AI](#-a-note-about-ai).

## 📜 License

MIT for this project's own code (see [`LICENSE`](LICENSE)). The ReXGlue SDK and the other components keep their own
licenses (see [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)). Rock Band 2, its code and its assets belong to their
respective owners.
