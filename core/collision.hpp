#pragma once

#include "fixed.hpp"
#include "tilemap.hpp"

namespace nightlight {

// Axis-aligned box: top-left corner and size. +y is down.
struct Box {
  Fixed x, y, w, h;

  friend bool operator==(const Box&, const Box&) = default;
};

// Which sides were blocked during a move.
struct Hits {
  bool left = false, right = false, up = false, down = false;
};

struct MoveResult {
  Box box;
  Hits hits;
};

// Move by (dx, dy), resolving x then y. Stops at the first blocking tile, however far the
// move, so fast boxes never tunnel. One-way tiles block only a downward move from above.
MoveResult move_and_collide(const TileMap& map, Box box, Fixed dx, Fixed dy) noexcept;

}  // namespace nightlight
