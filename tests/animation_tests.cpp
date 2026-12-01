#include "animation.hpp"
#include "check.hpp"

using namespace nightlight;

namespace {

void loops_run_at_both_speeds() {
  CHECK(loop_frame(Loop::HeroIdle, AnimSpeed::Normal, 29, 2) == 0);
  CHECK(loop_frame(Loop::HeroIdle, AnimSpeed::Normal, 30, 2) == 1);
  CHECK(loop_frame(Loop::HeroIdle, AnimSpeed::Calm, 47, 2) == 0);
  CHECK(loop_frame(Loop::HeroIdle, AnimSpeed::Calm, 48, 2) == 1);
  CHECK(loop_frame(Loop::HeroRun, AnimSpeed::Normal, 5, 6) == 1);
  CHECK(loop_frame(Loop::HeroRun, AnimSpeed::Calm, 5, 6) == 0);
  CHECK(loop_frame(Loop::DinoWalk, AnimSpeed::Normal, 20, 2) == 0);  // wraps
  CHECK(loop_frame(Loop::DinoWalk, AnimSpeed::Calm, 15, 2) == 1);
  CHECK(loop_frame(Loop::CoinSpin, AnimSpeed::Normal, 8, 4) == 1);
  CHECK(loop_frame(Loop::CoinSpin, AnimSpeed::Calm, 10, 4) == 1);
  CHECK(loop_frame(Loop::CoinSpin, AnimSpeed::Normal, 100, 0) == 0);
}

void ground_poses_and_facing() {
  HeroAnim a;
  a.step({.on_ground = true});
  CHECK(a.pose == HeroPose::Idle && a.facing_right);
  a.step({.on_ground = true, .left = true, .moving = true});
  CHECK(a.pose == HeroPose::Run && !a.facing_right);
  a.step({.on_ground = true});
  CHECK(a.pose == HeroPose::Idle && !a.facing_right);  // keeps facing
}

void jump_fall_land() {
  HeroAnim a;
  a.step({.vy = -0.3f});
  CHECK(a.pose == HeroPose::Jump);
  a.step({.vy = 0.1f});
  CHECK(a.pose == HeroPose::Fall);
  for (int i = 0; i < kLandTicks; ++i) {
    a.step({.on_ground = true, .moving = true});
    CHECK(a.pose == HeroPose::Land);
  }
  a.step({.on_ground = true, .moving = true});
  CHECK(a.pose == HeroPose::Run);
}

void hurt_lasts_until_landing_and_does_not_turn_the_hero() {
  HeroAnim a;
  a.step({.on_ground = true});
  a.step({.vy = -0.1f, .invulnerable = 90, .moving = true});
  CHECK(a.pose == HeroPose::Hurt && a.facing_right);
  a.step({.vy = 0.1f, .invulnerable = 89});
  CHECK(a.pose == HeroPose::Hurt);
  a.step({.on_ground = true, .invulnerable = 88});
  CHECK(a.pose == HeroPose::Land);
  a.step({.vy = -0.3f, .invulnerable = 87});
  CHECK(a.pose == HeroPose::Jump);
}

}  // namespace

int main() {
  loops_run_at_both_speeds();
  ground_poses_and_facing();
  jump_fall_land();
  hurt_lasts_until_landing_and_does_not_turn_the_hero();
}
