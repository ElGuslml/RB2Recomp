// rb2 - the songs' audio key: the title key as the console's hypervisor uses it (docs/song-audio-key.md).
//
// A song's audio is a .mogg (Harmonix's multitrack Ogg Vorbis), AES-128-CTR encrypted. Of the disc's 396, 312 are
// version 11, with one fixed key in the executable; 84 are version 12 (Eye of the Tiger, Rebel Girl, ...), whose key
// is derived from the file's header. The header reader (sub_829859B8) reads, after the nonce and two 64-bit numbers,
// a 16-byte masked key and passes it to sub_82296D70, which:
//   - sets title key 0 (XeKeysSetKey 0xE0, through the XDK's sub_82683BA0) to the 16 bytes at 0x82A08114,
//   - decrypts the masked key with it (XeKeysAesCbc 0xE0, one block, no feed, through sub_82683C20).
// sub_82985568 then mixes the result with the header's numbers (scripts and a masher) into the CTR key.
//
// The hypervisor does not use a title's key as it is given: with 0x82A08114's bytes the audio decrypts to garbage, and
// the game waits for good on the song's loading screen (the previews are silent). The key that works is
// 01 22 00 38 d2 01 78 8b dd cd d0 f0 fe 3e 24 7f, the one the community's tools use for version 12 files ("hvKey"):
// with it Rebel Girl's audio decrypts to "HMXA", the header these files carry in place of "OggS". How the hypervisor
// derives it from the title's bytes is not known, so the SDK keeps a title key as it is given (XeKeysSetKey), and this
// hook gives it the one the console ends up with, for the length of the call: the game's bytes are put back after it.

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace {

// The 16 bytes sub_82296D70 sets as title key 0 (in the image: 6d 85 a8 99 8b 2d 1c 76 fa de 68 f2 af 38 02 ed).
constexpr uint32_t kTitleKey0 = 0x82A08114;

// Title key 0 as the console's hypervisor uses it.
constexpr uint8_t kTitleKey0OnConsole[16] = {0x01, 0x22, 0x00, 0x38, 0xd2, 0x01, 0x78, 0x8b,
                                             0xdd, 0xcd, 0xd0, 0xf0, 0xfe, 0x3e, 0x24, 0x7f};

std::atomic<bool> logged{false};

}  // namespace

REX_EXTERN(__imp__sub_82296D70);

// sub_82296D70(?, r4 = the masked key, r5 = out): the key at 0x82A08114 swapped for the console's one around the call.
REX_HOOK_RAW(sub_82296D70) {
  uint8_t* key = base + kTitleKey0;
  uint8_t game_bytes[16];
  std::memcpy(game_bytes, key, sizeof(game_bytes));
  std::memcpy(key, kTitleKey0OnConsole, sizeof(kTitleKey0OnConsole));
  __imp__sub_82296D70(ctx, base);
  std::memcpy(key, game_bytes, sizeof(game_bytes));
  if (!logged.exchange(true)) {
    REXLOG_INFO("[song key] a version 12 song's key decrypted with title key 0 as the console uses it");
  }
}
