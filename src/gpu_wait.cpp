// rb2 - the game's waits for the GPU without spinning (docs/cpu-gpu-waits.md).
//
// The XDK's D3D library waits for the GPU in six loops (sub_826C6660 in the present, sub_826C88D8 on a fence,
// sub_826C7B60, sub_826C7BF8, sub_826CC700, sub_826CC928): each fills a record on its stack (sub_826BBF90: the device,
// the GPU's position, the start tick) and calls sub_826BC0A0 for every check while its condition is still false
// (a delay of 32 db16cyc, then a hang check: no progress for 5000 ticks is a hang). On the console that costs nothing;
// here the main thread spent its idle time there and kept a core at 99 % at the title, in the menus and in a song
// (local_docs/01, 02). The hook at sub_826BC0A0's entry spins briefly (a short wait is unchanged) and then sleeps in
// slices, as Kameo's, GRAW's, POTCAWE's and the Guitar Hero games' do (GH Warriors of Rock's GHWoRGpuWaitHook, the same
// six loops in a newer XDK).

#include <rex/cvar.h>
#include <rex/thread.h>

#include <immintrin.h>

#include <algorithm>
#include <chrono>

REXCVAR_DEFINE_INT32(rb2_gpu_wait_sleep_us, 200, "RB2",
                     "Game waiting for the GPU: sleep this many microseconds per check once the wait is longer "
                     "than rb2_gpu_wait_spin_us (0 = busy wait, as on the console)");
REXCVAR_DEFINE_INT32(rb2_gpu_wait_spin_us, 100, "RB2", "Game waiting for the GPU: busy-wait this long before sleeping");

namespace {

using Clock = std::chrono::steady_clock;

// A check that comes more than this long after the previous one on the same thread starts a new wait: the loop
// ended and the thread did other work in between.
constexpr auto kNewWaitGap = std::chrono::milliseconds(1);

struct WaitState {
  Clock::time_point start;
  Clock::time_point last;
};

thread_local WaitState t_gpu_wait;

}  // namespace

// [[midasm_hook]] at the entry of sub_826BC0A0: a check of a D3D wait for the GPU whose condition is still false.
void RB2GpuWaitHook() {
  const int32_t sleep_us = REXCVAR_GET(rb2_gpu_wait_sleep_us);
  if (sleep_us <= 0) {
    return;
  }
  WaitState& state = t_gpu_wait;
  const Clock::time_point now = Clock::now();
  if (now - state.last > kNewWaitGap) {
    state.start = now;
  }
  state.last = now;
  const int32_t spin_us = std::max(0, REXCVAR_GET(rb2_gpu_wait_spin_us));
  if (now - state.start < std::chrono::microseconds(spin_us)) {
    _mm_pause();
    return;
  }
  rex::thread::PreciseSleep(std::chrono::microseconds(sleep_us));
  state.last = Clock::now();
}
