#pragma once

#include "collision.hpp"
#include "level.hpp"
#include "tilemap.hpp"

namespace nightlight {

// 12x6 px at 16 px per tile, bottom centre of the spike's cell.
Box spike_box(TilePos cell) noexcept;

struct SpikeTouch {
  bool touching = false;
  Box area;  // bounds of every touched spike of that kind
};

SpikeTouch touch_spikes(const TileMap& map, const Box& box, Tile kind) noexcept;

// For a box standing on the ground: the whole base is supported and no spikes are under it.
bool on_safe_ground(const TileMap& map, const Box& box) noexcept;

}  // namespace nightlight
