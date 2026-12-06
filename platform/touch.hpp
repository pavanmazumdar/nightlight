#pragma once

#include "input.hpp"

// Touch controls. Left half of the screen: a left/right pair appears where the thumb lands; tap or
// hold either side of it to move. Right half: swipe up jumps (A), tap attacks (B).
// Distances are in screen points, y downwards.
namespace nightlight {

class TouchControls {
 public:
  static constexpr float kMoveDeadZone = 8;
  static constexpr float kPairReachX = 80, kPairReachY = 50;  // touches this close use the pair
  static constexpr int kPairTicks = 60;                       // how long it stays after release
  static constexpr float kSwipeUp = 30;       // default; see Timing
  static constexpr float kEasySwipeUp = 12;
  static constexpr float kTapSlop = 12;

  struct Mover {
    bool visible = false;
    float x = 0, y = 0;  // middle of the pair
    int direction = 0;   // -1 left, 0 neither, 1 right
  };

  // Jump swipe length and the dino double-bounce window (ticks before and after landing).
  struct Timing {
    float swipe_up;
    int bounce_before, bounce_after;
  };
  static constexpr Timing kCurrent{kSwipeUp, 6, 6};
  static constexpr Timing kEasy{kEasySwipeUp, 12, 12};

  constexpr void set_swipe_up(float points) { swipe_up_ = points; }

  constexpr void began(int id, float x, float y, float screen_width) {
    if (x < screen_width / 2) {
      if (held_) return;
      const float dx = x - mover_.x, dy = y - mover_.y;
      const bool on_pair = mover_.visible && dx <= kPairReachX && -dx <= kPairReachX &&
                           dy <= kPairReachY && -dy <= kPairReachY;
      if (!on_pair) mover_ = {true, x, y, 0};
      held_ = true;
      move_id_ = id;
      steer(x);
      tapped_ = mover_.direction;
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
    } else if (action_ && id == action_id_) {
      const float dx = x - start_x_, dy = y - start_y_;
      if (dx * dx + dy * dy > kTapSlop * kTapSlop) strayed_ = true;
      if (!swiped_ && -dy >= swipe_up_) swiped_ = jump_ = true;
    }
  }

  constexpr void ended(int id) {
    if (held_ && id == move_id_) {
      held_ = false;
      mover_.direction = 0;
      linger_ = kPairTicks;
    } else if (action_ && id == action_id_) {
      if (!strayed_) attack_ = true;
      action_ = false;
    }
  }

  constexpr void clear() {
    const float swipe = swipe_up_;
    *this = {};
    swipe_up_ = swipe;
  }
  constexpr const Mover& mover() const { return mover_; }

  // The input for the next tick. Jump, attack and a tap shorter than a tick last one tick.
  constexpr Input take() {
    Input in;
    const int direction = mover_.direction != 0 ? mover_.direction : tapped_;
    in.left = direction < 0;
    in.right = direction > 0;
    in.a = jump_;
    in.b = attack_;
    jump_ = attack_ = false;
    tapped_ = 0;
    if (mover_.visible && !held_ && --linger_ <= 0) mover_ = {};
    return in;
  }

 private:
  constexpr void steer(float x) {
    const float dx = x - mover_.x;
    mover_.direction = dx > kMoveDeadZone ? 1 : dx < -kMoveDeadZone ? -1 : 0;
  }

  Mover mover_;
  float swipe_up_ = kSwipeUp;
  bool held_ = false;
  int linger_ = 0;
  int tapped_ = 0;
  int move_id_ = 0;
  int action_id_ = 0;
  float start_x_ = 0, start_y_ = 0;
  bool action_ = false, swiped_ = false, strayed_ = false;
  bool jump_ = false, attack_ = false;
};

}  // namespace nightlight
