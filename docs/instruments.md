# Instruments: guitar, drums and vocals

**What the game expects.** Rock Band 2 tells the parts apart by the kind of controller: a guitar plays guitar or
bass, a drum kit plays drums, and a plain controller is the singer's, who needs a USB microphone.

**Defaults (`src/startup.cpp`, Rock Band 2 Launcher).**
- A controller, and the keyboard, are reported as **guitars** (`gamepad_subtype = 6`), so a plain controller can
  play. The launcher's Instrument row sets a controller to drums or vocals (`gamepad_device_subtypes`).
- **The keyboard as a guitar:** frets on D, F, J, K and L (green, red, yellow, blue, orange), strumming on the up and
  down arrows, Overdrive on Space or Backspace, Start on Enter, the whammy bar on the right arrow. The launcher's
  Keyboard page can make the frets strum as they are pressed.
- **A controller or the keyboard playing guitar, in a song:** as in Guitar Hero III by default: frets on LT, LB, RB,
  RT and A (the keyboard's fret keys), a fret pressed strums, Overdrive on Back. The game's own joypad guitar
  controller plays it: [controller-gh3-layout.md](controller-gh3-layout.md). The launcher's Play style **Guitar ·
  Xbox 360** gives the guitar's buttons above.
- **Drums** (a controller or the keyboard set to drums): a Rock Band kit, pads on B, Y, X and A (red, yellow, blue,
  green), the kick pedal on LB, Overdrive on Back. The keyboard's drum keys: D, F, J, K, and Space for the kick.
- **Vocals:** the game reads its USB microphone through the runtime, so any recording device of the PC can be it:
  the launcher's Microphone (`usb_microphone_1`). Without one, a singer gets "No microphone has been detected".
  The game's microphone library needed a fix to hear the singer at all: [microphone.md](microphone.md).
- The whammy bar rests while a controller's right stick is centred (`gamepad_whammy_rest`).

**Note for an existing installation.** A launcher that saved its keys before these defaults keeps them: the Keyboard
page's "Reset to defaults" applies the guitar keys.
