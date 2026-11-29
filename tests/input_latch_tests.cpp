#include "check.hpp"
#include "input_latch.hpp"

using namespace nightlight;

namespace {

Input just_a() {
  Input i;
  i.a = true;
  return i;
}

void press_in_a_tickless_frame_reaches_the_next_tick() {
  InputLatch l;
  l.observe(just_a());  // frame with no tick
  l.observe({});        // key already released
  l.observe({});        // next frame, which runs a tick
  CHECK(l.take().a);
}

void held_input_is_delivered() {
  InputLatch l;
  l.observe(just_a());
  CHECK(l.take().a);
}

void take_clears_the_latch() {
  InputLatch l;
  l.observe(just_a());
  l.take();
  l.observe({});
  CHECK(l.take() == Input{});
}

void quiet_frames_leave_it_empty() {
  InputLatch l;
  l.observe({});
  l.observe({});
  CHECK(l.take() == Input{});
}

void every_button_is_latched() {
  InputLatch l;
  l.observe({true, false, false, false, false, false, false, false});
  l.observe({false, true, false, false, false, false, false, false});
  l.observe({false, false, true, false, false, false, false, false});
  l.observe({false, false, false, true, false, false, false, false});
  l.observe({false, false, false, false, true, false, false, false});
  l.observe({false, false, false, false, false, true, false, false});
  l.observe({false, false, false, false, false, false, true, false});
  l.observe({false, false, false, false, false, false, false, true});
  CHECK(l.take() == Input({true, true, true, true, true, true, true, true}));
}

}  // namespace

int main() {
  press_in_a_tickless_frame_reaches_the_next_tick();
  held_input_is_delivered();
  take_clears_the_latch();
  quiet_frames_leave_it_empty();
  every_button_is_latched();
}
