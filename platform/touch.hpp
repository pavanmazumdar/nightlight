#pragma once

#include "input.hpp"

// Touch controls. Left half of the screen: a left/right pair appears where the thumb lands; tap or
// hold either side of it to move: a tap steps about half a tile (kStepTicks); a hold keeps moving and reaches full speed.
// A quick flick up jumps (A) on either half; on the right half any swipe up does, and a tap
// attacks (B).
// Distances are in screen points, y downwards.
namespace nightlight {

class TouchControls {
 public:
  static constexpr float kMoveDeadZone = 8;
  static constexpr float kPairReachX = 80, kPairReachY = 50;  // touches this close use the pair
  static constexpr int kPairTicks = 60;                       // how long it stays after release
  static constexpr float kSwipeUp = 30;
  static constexpr int kFlickTicks = 6;  // a flick on the left half must cover kSwipeUp this fast
  static constexpr int kStepTicks = 4;   // a tap moves 0.45 tile (core, flat ground)
  static constexpr int kLeanStartTicks = 10;  // a lean ends if the hero has not left the ground by then
  static constexpr int kLeanMaxTicks = 180;  // a diagonal flick steers until landing, at most this long
  static constexpr float kTapSlop = 12;

  struct Mover {
    bool visible = false;
    float x = 0, y = 0;  // middle of the pair
    int direction = 0;   // -1 left, 0 neither, 1 right
  };

  constexpr void began(int id, float x, float y, float screen_width) {
    if (x < screen_width / 2) {
      if (held_) return;
      const float dx = x - mover_.x, dy = y - mover_.y;
      const bool on_pair = mover_.visible && dx <= kPairReachX && -dx <= kPairReachX &&
                           dy <= kPairReachY && -dy <= kPairReachY;
      if (!on_pair) mover_ = {true, x, y, 0};
      held_ = true;
      move_id_ = id;
      step_left_ = 0;
      move_x_ = x;
      move_y_ = y;
      age_ = 0;
      flicked_ = false;
      steer(x);
    } else if (!action_) {
      action_ = true;
      action_id_ = id;
      start_x_ = x;
      start_y_ = y;
      swiped_ = strayed_ = false;
    }
  }

  constexpr void moved(int id, float x, float y) {
    if (held_ && id == move_id_) {
      steer(x);
      if (!flicked_ && age_ <= kFlickTicks && move_y_ - y >= kSwipeUp) {
        flicked_ = true;
        jump(x - move_x_, y - move_y_);
      }
    } else if (action_ && id == action_id_) {
      const float dx = x - start_x_, dy = y - start_y_;
      if (dx * dx + dy * dy > kTapSlop * kTapSlop) strayed_ = true;
      if (!swiped_ && -dy >= kSwipeUp) {
        swiped_ = true;
        jump(dx, dy);
      }
    }
  }

  constexpr void ended(int id) {
    if (held_ && id == move_id_) {
      held_ = false;
      if (!flicked_ && age_ < kStepTicks) {
        step_direction_ = mover_.direction;
        step_left_ = kStepTicks - age_;
      }
      mover_.direction = 0;
      linger_ = kPairTicks;
    } else if (action_ && id == action_id_) {
      if (!strayed_) attack_ = true;
      action_ = false;
    }
  }

  // Tell it each tick, before take(), whether the hero stands on the ground.
  constexpr void set_grounded(bool grounded) {
    grounded_ = grounded;
    if (lean_ == 0) return;
    if (!grounded) airborne_ = true;
    ++lean_ticks_;
    if ((grounded && airborne_) || lean_ticks_ > kLeanMaxTicks || (!airborne_ && lean_ticks_ > kLeanStartTicks)) lean_ = 0;
  }

  constexpr void clear() { *this = {}; }
  constexpr const Mover& mover() const { return mover_; }

  // The input for the next tick. Jump and attack last one tick.
  constexpr Input take() {
    Input in;
    int direction = 0;
    if (held_) {
      direction = mover_.direction;
      ++age_;
    } else if (step_left_ > 0) {
      direction = step_direction_;
      --step_left_;
    }
    if (direction == 0) direction = lean_;
    in.left = direction < 0;
    in.right = direction > 0;
    in.a = jump_;
    in.b = attack_;
    jump_ = attack_ = false;
    if (mover_.visible && !held_ && --linger_ <= 0) mover_ = {};
    return in;
  }

 private:
  // A flick more than 30 degrees off vertical also steers until landing.
  constexpr void jump(float dx, float dy) {
    jump_ = true;
    lean_ = grounded_ && 3 * dx * dx > dy * dy ? (dx > 0 ? 1 : -1) : 0;  // not when the jump cannot happen
    airborne_ = false;
    lean_ticks_ = 0;
  }

  constexpr void steer(float x) {
    const float dx = x - mover_.x;
    mover_.direction = dx > kMoveDeadZone ? 1 : dx < -kMoveDeadZone ? -1 : 0;
  }

  Mover mover_;
  bool held_ = false;
  int linger_ = 0;
  int age_ = 0;  // ticks the move thumb has been down
  int step_direction_ = 0, step_left_ = 0;
  bool flicked_ = false;
  int move_id_ = 0;
  int action_id_ = 0;
  float start_x_ = 0, start_y_ = 0;
  float move_x_ = 0, move_y_ = 0;
  int lean_ = 0, lean_ticks_ = 0;
  bool airborne_ = false, grounded_ = false;
  bool action_ = false, swiped_ = false, strayed_ = false;
  bool jump_ = false, attack_ = false;
};

}  // namespace nightlight
