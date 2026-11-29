#pragma once

#include "input.hpp"

namespace nightlight {

// Remembers every button pressed since the last tick, so a tap that lands in a frame with
// no tick (e.g. a 120 Hz display) still reaches the core.
class InputLatch {
 public:
  // Call once per rendered frame with the buttons currently held.
  constexpr void observe(const Input& now) {
    pending_ = {pending_.up || now.up,       pending_.down || now.down, pending_.left || now.left,
                pending_.right || now.right, pending_.a || now.a,       pending_.b || now.b,
                pending_.x || now.x,         pending_.y || now.y};
  }

  // Input for the first tick of a frame: everything pressed since the last tick. Clears the latch.
  constexpr Input take() {
    const Input out = pending_;
    pending_ = {};
    return out;
  }

 private:
  Input pending_;
};

}  // namespace nightlight
