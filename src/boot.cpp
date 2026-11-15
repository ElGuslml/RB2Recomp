// rb2 - the game's main loop, started from its own exception filter (docs/boot-exception-filter.md).
//
// main (sub_821D3570) builds the App (sub_821D08C8 on its stack) and passes it to sub_821D0608, which:
//   - keeps the App at 0x82A5D9C0,
//   - makes sub_821D05E0 the top-level exception filter through sub_826833C0 (the XDK's SetUnhandledExceptionFilter,
//     statically linked: the filter kept at 0x82B259A8, the previous one returned),
//   - writes 1 to address 0 (li r10,1; stw r10,0(r0) at 0x821D0630): an access violation on purpose,
//   - and only after it would keep the previous filter at 0x82A5D9C8.
// On the console the kernel hands that exception to the filter. sub_821D05E0 puts the previous filter back
// (sub_826833C0 with [0x82A5D9C8], still 0 then: its store comes after the faulting one) and calls sub_821D0368 with
// the App, the game's main loop, which never returns: the whole game runs inside the exception filter.
//
// The SDK does not deliver a guest access violation to the game: the filter is the game's own code, and xam's
// SetUnhandledExceptionFilter export is not what it calls. So the write ended the game a few seconds after its start
// ("Unhandled guest access violation: write of guest 0x00000000", lr 0x821D062C, main's frame on the stack).
//
// This hook replaces sub_821D0608 with what the console does, without the fault: it keeps the App where sub_821D0608
// does and runs the filter's body itself, on the same thread and stack. The filter is never installed (on the console
// it is removed again before the main loop starts), and [0x82A5D9C8] stays 0, as it is there. No switch: without it
// the game cannot start.

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <cstdint>
#include <cstring>

namespace {

// sub_821D0608's global: the App the filter passes to the main loop.
constexpr uint32_t kFilterApp = 0x82A5D9C0;

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

}  // namespace

REX_EXTERN(__imp__sub_821D05E0);

// sub_821D0608, r3 = the App (main's local). sub_821D05E0, the filter, reads nothing of its argument (the exception
// pointers on the console): the previous filter and the App from its two globals.
REX_HOOK_RAW(sub_821D0608) {
  REXLOG_INFO("[boot] the main loop started as the game's exception filter would (App at 0x{:08X})", ctx.r3.u32);
  StoreWord(base, kFilterApp, ctx.r3.u32);
  __imp__sub_821D05E0(ctx, base);
}
