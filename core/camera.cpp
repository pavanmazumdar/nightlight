#include "camera.hpp"

namespace nightlight {

namespace {

constexpr Fixed half(Fixed v) { return Fixed::from_raw(v.raw() / 2); }

constexpr Fixed clamp_axis(Fixed pos, Fixed view, int level_tiles) {
  const Fixed room_to_move = Fixed::from_int(level_tiles) - view;
  if (room_to_move < Fixed()) return half(room_to_move);
  if (pos < Fixed()) return Fixed();
  return pos > room_to_move ? room_to_move : pos;
}

constexpr Fixed follow_axis(Fixed pos, Fixed center, Fixed view, Fixed dead_zone, int level_tiles) {
  const Fixed offset = center - (pos + half(view));
  if (offset > dead_zone) pos = pos + (offset - dead_zone);
  if (offset < -dead_zone) pos = pos + (offset + dead_zone);
  return clamp_axis(pos, view, level_tiles);
}

}  // namespace

void snap_camera(Camera& camera, const Box& target, int level_width, int level_height) noexcept {
  camera.x = clamp_axis(target.x + half(target.w) - half(kViewWidth), kViewWidth, level_width);
  camera.y = clamp_axis(target.y + half(target.h) - half(kViewHeight), kViewHeight, level_height);
}

void step_camera(Camera& camera, const Box& target, int level_width, int level_height) noexcept {
  camera.x = follow_axis(camera.x, target.x + half(target.w), kViewWidth, kDeadZoneX, level_width);
  camera.y = follow_axis(camera.y, target.y + half(target.h), kViewHeight, kDeadZoneY, level_height);
}

}  // namespace nightlight
