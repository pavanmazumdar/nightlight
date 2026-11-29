#pragma once

#include "fixed.hpp"

namespace nightlight {

// All player movement numbers (starting guesses, to be tuned). Units: tiles and ticks.
struct MovementConfig {
  Fixed max_speed = Fixed::from_raw(9830);   // 0.15 tile/tick
  Fixed accel = Fixed::from_raw(2458);       // top speed in about 4 ticks
  Fixed friction = Fixed::from_raw(4915);    // stops, and turns, in about 2 ticks
  Fixed air_accel = Fixed::from_raw(1229);   // limited air control
  Fixed gravity = Fixed::from_raw(1311);     // 0.02 tile/tick^2
  Fixed max_fall = Fixed::from_raw(32768);   // 0.5 tile/tick
  Fixed jump_speed = Fixed::from_raw(24248); // about 3.4 tiles held
  Fixed jump_cut = Fixed::from_raw(9830);    // upward speed kept when jump is released early
  int coyote_ticks = 5;
  int buffer_ticks = 5;

  friend bool operator==(const MovementConfig&, const MovementConfig&) = default;
};

}  // namespace nightlight
