#include "check.hpp"
#include "touch.hpp"

using namespace nightlight;

namespace {

constexpr float kWidth = 800;

void sliding_from_the_landing_spot_moves() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  CHECK(t.mover().active && t.mover().x == 100 && t.mover().y == 200);
  CHECK(t.take() == Input{});
  t.moved(1, 120, 200);
  CHECK((t.take() == Input{.right = true}));
  CHECK((t.take() == Input{.right = true}));  // held
  t.moved(1, 80, 150);
  CHECK((t.take() == Input{.left = true}));  // up on this side does not jump
  t.moved(1, 104, 200);
  CHECK(t.take() == Input{});
  t.ended(1);
  CHECK(!t.mover().active && t.take() == Input{});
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

void both_thumbs_work_together_and_clear_releases() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  t.moved(1, 140, 200);
  t.began(2, 600, 300, kWidth);
  t.moved(2, 600, 250);
  CHECK((t.take() == Input{.right = true, .a = true}));
  t.clear();
  CHECK(!t.mover().active && t.take() == Input{});
}

}  // namespace

int main() {
  sliding_from_the_landing_spot_moves();
  swipe_up_jumps_once_and_tap_attacks();
  both_thumbs_work_together_and_clear_releases();
}
