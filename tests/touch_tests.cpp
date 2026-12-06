#include "check.hpp"
#include "touch.hpp"

using namespace nightlight;

namespace {

constexpr float kWidth = 800;

void the_pair_appears_under_the_thumb() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  CHECK(t.mover().visible && t.mover().x == 100 && t.mover().y == 200);
  CHECK(t.take() == Input{});
  t.moved(1, 140, 200);
  CHECK((t.take() == Input{.right = true}));
  CHECK((t.take() == Input{.right = true}));  // held
  t.moved(1, 60, 150);
  CHECK((t.take() == Input{.left = true}));  // up on this side does not jump
  t.ended(1);
  CHECK(t.mover().visible && t.take() == Input{});
}

void tap_or_hold_either_side_of_the_pair() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  t.ended(1);
  t.began(2, 140, 210, kWidth);  // the pair does not move
  CHECK(t.mover().x == 100);
  CHECK((t.take() == Input{.right = true}));
  CHECK((t.take() == Input{.right = true}));
  t.ended(2);
  t.began(3, 60, 200, kWidth);
  t.ended(3);
  CHECK((t.take() == Input{.left = true}));  // a tap shorter than a tick still counts
  CHECK(t.take() == Input{});
  t.began(4, 300, 100, kWidth);  // away from the pair: it moves there
  CHECK(t.mover().x == 300 && t.mover().y == 100);
}

void the_pair_stays_a_second_after_release() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  for (int i = 0; i < 100; ++i) t.take();  // held: stays
  t.ended(1);
  for (int i = 1; i < TouchControls::kPairTicks; ++i) t.take();
  CHECK(t.mover().visible);
  t.take();
  CHECK(!t.mover().visible);
}

void swipe_up_jumps_once_and_tap_attacks() {
  TouchControls t;
  t.began(2, 600, 300, kWidth);
  t.moved(2, 600, 260);
  CHECK((t.take() == Input{.a = true}));
  t.moved(2, 600, 200);
  CHECK(t.take() == Input{});
  t.ended(2);
  CHECK(t.take() == Input{});  // a swipe is not also a tap
  t.began(3, 600, 300, kWidth);
  t.moved(3, 604, 303);
  t.ended(3);
  CHECK((t.take() == Input{.b = true}));
  CHECK(t.take() == Input{});
  t.began(4, 600, 300, kWidth);
  t.moved(4, 660, 300);  // a drag sideways is neither
  t.ended(4);
  CHECK(t.take() == Input{});
}

void the_easy_timing_swipes_shorter_and_survives_clear() {
  TouchControls t;
  t.moved(9, 0, 0);  // no touch yet: ignored
  t.began(2, 600, 300, kWidth);
  t.moved(2, 600, 285);  // 15 up: not enough for the current swipe
  CHECK(t.take() == Input{});
  t.ended(2);
  t.set_swipe_up(TouchControls::kEasy.swipe_up);
  t.clear();
  t.began(3, 600, 300, kWidth);
  t.moved(3, 600, 285);
  CHECK((t.take() == Input{.a = true}));
  t.moved(3, 600, 290);
  CHECK(TouchControls::kEasy.bounce_before > TouchControls::kCurrent.bounce_before);
  CHECK(TouchControls::kEasy.swipe_up < TouchControls::kCurrent.swipe_up);
}

void both_thumbs_work_together_and_clear_releases() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  t.moved(1, 140, 200);
  t.began(2, 600, 300, kWidth);
  t.moved(2, 600, 250);
  CHECK((t.take() == Input{.right = true, .a = true}));
  t.clear();
  CHECK(!t.mover().visible && t.take() == Input{});
}

}  // namespace

int main() {
  the_pair_appears_under_the_thumb();
  tap_or_hold_either_side_of_the_pair();
  the_pair_stays_a_second_after_release();
  swipe_up_jumps_once_and_tap_attacks();
  the_easy_timing_swipes_shorter_and_survives_clear();
  both_thumbs_work_together_and_clear_releases();
}
