#include "hazards.hpp"

namespace nightlight {

namespace {

// The smallest box holding both.
Box join(const Box& a, const Box& b) {
  const Fixed x = a.x < b.x ? a.x : b.x;
  const Fixed y = a.y < b.y ? a.y : b.y;
  const Fixed right = a.x + a.w > b.x + b.w ? a.x + a.w : b.x + b.w;
  const Fixed bottom = a.y + a.h > b.y + b.h ? a.y + a.h : b.y + b.h;
  return {x, y, right - x, bottom - y};
}

}  // namespace

Box spike_box(TilePos cell) noexcept {
  return {Fixed::from_int(cell.x) + Fixed::from_raw(8192), Fixed::from_int(cell.y) + Fixed::from_raw(40960),
          Fixed::from_raw(49152), Fixed::from_raw(24576)};
}

SpikeTouch touch_spikes(const TileMap& map, const Box& box, Tile kind) noexcept {
  SpikeTouch touch;
  for (int y = box.y.floor(); y < (box.y + box.h).ceil(); ++y) {
    for (int x = box.x.floor(); x < (box.x + box.w).ceil(); ++x) {
      if (map.at(x, y) != kind || !overlaps(box, spike_box({x, y}))) continue;
      touch.area = touch.touching ? join(touch.area, spike_box({x, y})) : spike_box({x, y});
      touch.touching = true;
    }
  }
  return touch;
}

bool on_safe_ground(const TileMap& map, const Box& box) noexcept {
  const int ground = (box.y + box.h).floor();
  for (int x = box.x.floor(); x < (box.x + box.w).ceil(); ++x) {
    const Tile feet = map.at(x, ground - 1);
    if (!supports(map.at(x, ground)) || feet == Tile::FloorSpike || feet == Tile::PitSpike) return false;
  }
  return true;
}

}  // namespace nightlight
