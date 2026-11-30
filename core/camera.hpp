#pragma once

#include "collision.hpp"
#include "fixed.hpp"

namespace nightlight {

// Top-left corner of the view, in tiles. It scrolls freely across rooms.
struct Camera {
  Fixed x, y;

  friend bool operator==(const Camera&, const Camera&) = default;
};

inline constexpr Fixed kViewWidth = Fixed::from_int(20);       // 320 px
inline constexpr Fixed kViewHeight = Fixed::from_raw(737280);  // 180 px = 11.25 tiles
// How far the target's center may leave the view's center before the camera moves.
inline constexpr Fixed kDeadZoneX = Fixed::from_int(1);  // 16 px
inline constexpr Fixed kDeadZoneY = Fixed::from_int(2);  // 32 px

// Both keep the view inside a level of the given size in tiles, and center an axis
// on which the level is smaller than the view.

// Centers the view on the target.
void snap_camera(Camera& camera, const Box& target, int level_width, int level_height) noexcept;

// Moves the view only as far as needed to keep the target inside the dead zone.
void step_camera(Camera& camera, const Box& target, int level_width, int level_height) noexcept;

}  // namespace nightlight
