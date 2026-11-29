// rb2 - the USB microphone library's events cleared as the console clears them (docs/microphone.md).
//
// The game reads its USB microphone through the XDK's microphone library (linked in, an older one than the Guitar
// Heroes'), whose requests all go through sub_829575D0(B = R + 48, R): R is one of 32 request blocks of 88 bytes, used
// in turn; +0 the caller's XOVERLAPPED, or 0 for a request that waits for its end in place.
//   - A request with an XOVERLAPPED (the microphone's reads, its sample rate): sub_82957300 takes the XOVERLAPPED's
//     event (+12) with ObReferenceObjectByHandle into R + 20 and clears it by writing 0 to the KEVENT's SignalState
//     (+4), as NT's KeClearEvent does; the completion routine sets it (KeSetEvent).
//   - A request that waits in place (the volume control's requests, the open): the KEVENT at R + 4, initialized in
//     place the first time and cleared the same way (R + 8 = 0) each time after; the completion sets it and
//     sub_829571B0 waits for it (KeWaitForSingleObject).
// The runtime keeps an event's state in its host event, not in the guest's KEVENT, so the writes clear nothing: once
// set, the event stays set. MicXbox's thread (sub_822A84B8) keeps two reads of two packets (2 ms) outstanding and,
// for each, waits for the XOVERLAPPED (XGetOverlappedResult, sub_822A7FE8) before it byteswaps the 192 bytes and hands
// them to the vocalist (MicXbox::AddData, sub_822A7168). After the first read the wait no longer waits: the thread
// hands over its zeroed buffers about 1,500 times a second, before the microphone fills them, and the singer is never
// heard (a probe: AddData's first buffer at -6 dBFS, the tone the microphone recorded, then only zeros).
//
// The hook clears each request's event through the kernel (KeResetEvent, NtClearEvent, both imported by the game)
// before the library runs the request; the library's own writes then change nothing.

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/ppc/context.h>

#include <cstdint>
#include <cstring>

REXCVAR_DEFINE_BOOL(rb2_usb_mic_events, true, "RB2",
                    "The USB microphone library's events cleared through the kernel before each request (false: the "
                    "library's own writes, which leave them set: the game reads silence from the microphone)");

namespace {

// A request block (R).
constexpr uint32_t kRequestOverlapped = 0;   // The caller's XOVERLAPPED, 0: the request waits in place.
constexpr uint32_t kRequestEvent = 4;        // The KEVENT a request that waits in place waits for.
constexpr uint32_t kRequestEventReady = 40;  // Not 0 once that KEVENT has been initialized.
// An XOVERLAPPED.
constexpr uint32_t kOverlappedEvent = 12;
constexpr uint32_t kOverlappedRoutine = 16;  // A completion routine (an APC) instead of the event.

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return _byteswap_ulong(value);
}

}  // namespace

REX_EXTERN(__imp__sub_829575D0);
REX_EXTERN(__imp__KeResetEvent);
REX_EXTERN(__imp__NtClearEvent);

// sub_829575D0(r3 = B, r4 = R): one request of the library.
REX_HOOK_RAW(sub_829575D0) {
  if (REXCVAR_GET(rb2_usb_mic_events)) {
    const uint32_t block = ctx.r3.u32;
    const uint32_t request = ctx.r4.u32;
    const uint32_t overlapped = LoadWord(base, request + kRequestOverlapped);
    if (!overlapped) {
      if (LoadWord(base, request + kRequestEventReady) != 0) {
        ctx.r3.u64 = request + kRequestEvent;
        __imp__KeResetEvent(ctx, base);
      }
    } else if (LoadWord(base, overlapped + kOverlappedRoutine) == 0) {
      const uint32_t event = LoadWord(base, overlapped + kOverlappedEvent);
      if (event) {
        ctx.r3.u64 = event;
        __imp__NtClearEvent(ctx, base);
      }
    }
    ctx.r3.u64 = block;
    ctx.r4.u64 = request;
  }
  __imp__sub_829575D0(ctx, base);
}
