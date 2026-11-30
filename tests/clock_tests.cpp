#include <initializer_list>

#include "check.hpp"
#include "clock.hpp"

using nightlight::Clock;

namespace {

int ticks_in_one_second(int refresh) {
  Clock clock;
  int total = 0;
  for (int frame = 0; frame <= refresh; ++frame) total += clock.advance(100.0 + static_cast<double>(frame) / refresh);
  return total;
}

}  // namespace

int main() {
  for (int refresh : {30, 60, 90, 120}) CHECK(ticks_in_one_second(refresh) == 60);

  Clock clock;
  CHECK(clock.advance(10.0) == 0);
  CHECK(clock.advance(20.0) == Clock::kMaxTicks);  // a stall is not caught up
  CHECK(clock.advance(20.0 + Clock::kStep) == 1);

  clock.pause();
  CHECK(clock.paused() && clock.advance(30.0) == 0);
  clock.resume();
  CHECK(clock.advance(40.0) == 0);  // paused time is not made up
  CHECK(clock.advance(40.0 + Clock::kStep) == 1);
}
