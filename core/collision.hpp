#pragma once

#include "fixed.hpp"
#include "tilemap.hpp"

namespace nightlight {

// Axis-aligned box: top-left corner and size. +y is down.
struct Box {
  Fixed x, y, w, h;

  friend bool operator==(const Box&, const Box&) = default;
};

// True if the boxes share some area; touching edges do not count.
constexpr bool overlaps(const Box& a, const Box& b) {
  return a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
}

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
