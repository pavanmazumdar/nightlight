#pragma once

#include "input.hpp"

// Touch controls. Left half of the screen: a movement pair appears where the thumb lands and
// sliding to either side of that spot moves. Right half: swipe up jumps (A), tap attacks (B).
// Distances are in screen points, y downwards.
namespace nightlight {

class TouchControls {
 public:
  static constexpr float kMoveDeadZone = 8;
  static constexpr float kSwipeUp = 30;
  static constexpr float kTapSlop = 12;

  struct Mover {
    bool active = false;
    float x = 0, y = 0;  // where the thumb landed
    int direction = 0;   // -1 left, 0 neither, 1 right
  };

  constexpr void began(int id, float x, float y, float screen_width) {
    if (x < screen_width / 2) {
      if (mover_.active) return;
      mover_ = {true, x, y, 0};
      move_id_ = id;
    } else if (!action_) {
      action_ = true;
      action_id_ = id;
      start_x_ = x;
      start_y_ = y;
      swiped_ = strayed_ = false;
    }
  }

  constexpr void moved(int id, float x, float y) {
    if (mover_.active && id == move_id_) {
      const float dx = x - mover_.x;
      mover_.direction = dx > kMoveDeadZone ? 1 : dx < -kMoveDeadZone ? -1 : 0;
    } else if (action_ && id == action_id_) {
      const float dx = x - start_x_, dy = y - start_y_;
      if (dx * dx + dy * dy > kTapSlop * kTapSlop) strayed_ = true;
      if (!swiped_ && -dy >= kSwipeUp) swiped_ = jump_ = true;
    }
  }

  constexpr void ended(int id) {
    if (mover_.active && id == move_id_) {
      mover_ = {};
    } else if (action_ && id == action_id_) {
      if (!strayed_) attack_ = true;
      action_ = false;
    }
  }

  constexpr void clear() { *this = {}; }
  constexpr const Mover& mover() const { return mover_; }

  // The input for the next tick. Jump and attack last one tick.
  constexpr Input take() {
    Input in;
    in.left = mover_.direction < 0;
    in.right = mover_.direction > 0;
    in.a = jump_;
    in.b = attack_;
    jump_ = attack_ = false;
    return in;
  }

 private:
  Mover mover_;
  int move_id_ = 0;
  int action_id_ = 0;
  float start_x_ = 0, start_y_ = 0;
  bool action_ = false, swiped_ = false, strayed_ = false;
  bool jump_ = false, attack_ = false;
};

}  // namespace nightlight
