#include "check.hpp"
#include "touch.hpp"

using namespace nightlight;

namespace {

constexpr float kWidth = 800;

// Ticks of `want` taken, counting `n` takes.
int count(TouchControls& t, int n, Input want) {
  int c = 0;
  for (int i = 0; i < n; ++i) c += t.take() == want ? 1 : 0;
  return c;
}

void the_pair_appears_under_the_thumb() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  CHECK(t.mover().visible && t.mover().x == 100 && t.mover().y == 200);
  CHECK(t.take() == Input{});
  t.moved(1, 140, 200);
  CHECK((t.take() == Input{.right = true}));
  t.moved(1, 60, 190);
  CHECK((t.take() == Input{.left = true}));  // a slow drift up on this side does not jump
  t.ended(1);
  CHECK(t.mover().visible);
}

void a_tap_steps_and_a_hold_runs() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  t.moved(1, 140, 200);
  CHECK(count(t, 30, Input{.right = true}) == 30);  // the step, then on without a pause
  t.ended(1);
  CHECK(t.take() == Input{});

  TouchControls u;  // a tap shorter than a tick still steps the whole way
  u.began(1, 100, 200, kWidth);
  u.ended(1);
  u.began(2, 140, 210, kWidth);  // the pair does not move
  CHECK(u.mover().x == 100);
  u.ended(2);
  CHECK(count(u, 10, Input{.right = true}) == TouchControls::kStepTicks);

  TouchControls v;  // released after 2 ticks: the step is 4 in all
  v.began(1, 100, 200, kWidth);
  v.moved(1, 60, 200);
  CHECK(count(v, 2, Input{.left = true}) == 2);
  v.ended(1);
  CHECK(count(v, 10, Input{.left = true}) == 2);
}

void a_hold_never_stands_still() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  t.moved(1, 140, 200);
  CHECK(count(t, 6, Input{.right = true}) == 6);  // 0.1 s: past the step, still moving
  t.ended(1);
  CHECK(t.take() == Input{});  // a release past the step stops at once
}

void a_tap_away_from_the_pair_moves_it() {
  TouchControls t;
  t.began(1, 100, 200, kWidth);
  t.ended(1);
  t.began(4, 300, 100, kWidth);
  CHECK(t.mover().x == 300 && t.mover().y == 100);
}

void a_quick_flick_up_jumps_from_the_left_half() {
  TouchControls t;
  t.began(1, 100, 300, kWidth);
  t.take();
  t.moved(1, 100, 265);  // 35 up within 6 ticks
  CHECK((t.take() == Input{.a = true}));
  t.moved(1, 100, 200);
  CHECK(t.take() == Input{});  // once
  t.ended(1);
  CHECK(count(t, 10, Input{.left = true}) == 0 && count(t, 10, Input{.right = true}) == 0);  // no step
}

void a_slow_drag_up_on_the_left_half_does_not_jump() {
  TouchControls t;
  t.began(1, 100, 300, kWidth);
  for (int i = 0; i < 7; ++i) t.take();
  t.moved(1, 100, 250);
  CHECK(t.take() == Input{});
  TouchControls u;  // short and quick is not enough
  u.began(1, 100, 300, kWidth);
  u.moved(1, 100, 280);
  CHECK(u.take() == Input{});
}

void two_thumbs_jump_while_the_left_thumb_steers() {
  TouchControls t;
  t.began(1, 100, 300, kWidth);
  t.moved(1, 140, 300);
  t.began(2, 600, 300, kWidth);
  t.moved(2, 600, 260);
  CHECK((t.take() == Input{.right = true, .a = true}));
  t.ended(2);
  t.began(3, 620, 300, kWidth);  // a second jump, the left thumb still steering
  t.moved(3, 620, 260);
  CHECK((t.take() == Input{.right = true, .a = true}));
}
void a_diagonal_flick_steers_until_landing() {
  TouchControls t;
  t.set_grounded(true);
  t.began(1, 600, 300, kWidth);  // right half, 45 degrees to the right
  t.moved(1, 635, 265);
  t.ended(1);
  t.set_grounded(true);
  CHECK((t.take() == Input{.right = true, .a = true}));
  for (int i = 0; i < 20; ++i) {
    t.set_grounded(false);
    CHECK((t.take() == Input{.right = true}));
  }
  t.set_grounded(true);
  CHECK(t.take() == Input{});

  TouchControls u;
  u.set_grounded(true);  // left half, up-left; arrows win over the lean
  u.began(1, 100, 300, kWidth);
  u.moved(1, 70, 265);
  u.ended(1);
  u.set_grounded(true);
  CHECK((u.take() == Input{.left = true, .a = true}));
  u.set_grounded(false);
  u.began(2, 100, 300, kWidth);
  u.moved(2, 140, 300);
  CHECK((u.take() == Input{.right = true}));
  u.ended(2);

  TouchControls v;
  v.set_grounded(true);  // nearly straight up: no lean
  v.began(1, 600, 300, kWidth);
  v.moved(1, 612, 265);
  v.set_grounded(true);
  CHECK((v.take() == Input{.a = true}));
  v.set_grounded(false);
  CHECK(v.take() == Input{});
}

void a_lean_that_never_lands_ends() {
  TouchControls t;
  t.set_grounded(true);
  t.began(1, 600, 300, kWidth);
  t.moved(1, 640, 265);
  t.ended(1);
  t.take();
  int n = 0;
  for (int i = 0; i < 1000; ++i) {
    t.set_grounded(false);
    n += t.take().right ? 1 : 0;
  }
  CHECK(n == TouchControls::kLeanMaxTicks);
}

void a_lean_ends_if_the_hero_stays_on_the_ground() {
  TouchControls t;
  t.set_grounded(true);
  t.began(1, 600, 300, kWidth);
  t.moved(1, 640, 265);
  t.ended(1);
  int n = 0;
  for (int i = 0; i < 40; ++i) {
    t.set_grounded(true);
    n += t.take().right ? 1 : 0;
  }
  CHECK(n == TouchControls::kLeanStartTicks);
}

void a_new_touch_drops_the_old_step() {
  TouchControls t;
  t.set_grounded(true);
  t.began(1, 100, 200, kWidth);
  t.moved(1, 60, 200);
  t.take();
  t.ended(1);  // step left pending
  t.began(2, 100, 200, kWidth);
  t.moved(2, 140, 200);
  for (int i = 0; i < 6; ++i) t.take();
  t.ended(2);
  CHECK(t.take() == Input{});
}

void the_left_thumb_does_not_move_the_right_swipes_start() {
  TouchControls t;
  t.set_grounded(true);
  t.began(2, 600, 300, kWidth);
  t.began(1, 100, 100, kWidth);   // left thumb lands higher up
  t.moved(2, 640, 280);           // short swipe: 20 up
  CHECK(t.take() == Input{});
  t.moved(2, 640, 265);           // 35 up, 45 degrees right
  CHECK((t.take() == Input{.right = true, .a = true}));
}

void a_diagonal_flick_in_the_air_does_not_lean() {
  TouchControls t;
  t.set_grounded(false);
  t.began(1, 600, 300, kWidth);
  t.moved(1, 640, 265);
  CHECK((t.take() == Input{.a = true}));
  t.set_grounded(false);
  CHECK(t.take() == Input{});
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
  a_tap_steps_and_a_hold_runs();
  a_hold_never_stands_still();
  a_tap_away_from_the_pair_moves_it();
  a_quick_flick_up_jumps_from_the_left_half();
  a_slow_drag_up_on_the_left_half_does_not_jump();
  two_thumbs_jump_while_the_left_thumb_steers();
  a_diagonal_flick_steers_until_landing();
  a_lean_that_never_lands_ends();
  a_lean_ends_if_the_hero_stays_on_the_ground();
  a_diagonal_flick_in_the_air_does_not_lean();
  a_new_touch_drops_the_old_step();
  the_left_thumb_does_not_move_the_right_swipes_start();
  the_pair_stays_a_second_after_release();
  swipe_up_jumps_once_and_tap_attacks();
  both_thumbs_work_together_and_clear_releases();
}
