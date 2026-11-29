#include "check.hpp"
#include "timestep.hpp"

using namespace nightlight;

namespace {

void runs_same_ticks_whatever_the_frame_rate() {
  FixedTimestep fast(10, 5), slow(10, 5);
  int a = 0, b = 0;
  for (int i = 0; i < 100; ++i) a += fast.advance(5);   // 500 ns in 5 ns frames
  for (int i = 0; i < 10; ++i) b += slow.advance(50);   // 500 ns in 50 ns frames
  CHECK(a == 50 && b == 50);
}

void carries_the_remainder() {
  FixedTimestep t(10, 5);
  CHECK(t.advance(7) == 0);
  CHECK(t.advance(7) == 1);
  CHECK(t.advance(6) == 1);
}

void clamps_a_stall() {
  FixedTimestep t(10, 5);
  CHECK(t.advance(10'000) == 5);
  CHECK(t.advance(0) == 0);
}

}  // namespace

int main() {
  runs_same_ticks_whatever_the_frame_rate();
  carries_the_remainder();
  clamps_a_stall();
}
