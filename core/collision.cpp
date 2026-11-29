#include "collision.hpp"

namespace nightlight {

namespace {

constexpr bool blocks_horizontal(Tile t) { return t == Tile::Solid; }
constexpr bool blocks_down(Tile t) { return t != Tile::Empty; }

// True if any tile in column `col` over the box's rows satisfies blocks_horizontal.
bool column_blocked(const TileMap& map, int col, const Box& b) {
  for (int row = b.y.floor(); row < (b.y + b.h).ceil(); ++row) {
    if (blocks_horizontal(map.at(col, row))) return true;
  }
  return false;
}

bool row_blocked(const TileMap& map, int row, const Box& b, bool down) {
  for (int col = b.x.floor(); col < (b.x + b.w).ceil(); ++col) {
    const Tile t = map.at(col, row);
    if (down ? blocks_down(t) : blocks_horizontal(t)) return true;
  }
  return false;
}

void move_x(const TileMap& map, Box& b, Fixed dx, Hits& hits) {
  if (dx > Fixed()) {
    const Fixed edge = b.x + b.w;
    for (int col = edge.ceil(); col < (edge + dx).ceil(); ++col) {
      if (column_blocked(map, col, b)) {
        b.x = Fixed::from_int(col) - b.w;
        hits.right = true;
        return;
      }
    }
  } else if (dx < Fixed()) {
    for (int col = b.x.floor() - 1; col >= (b.x + dx).floor(); --col) {
      if (column_blocked(map, col, b)) {
        b.x = Fixed::from_int(col + 1);
        hits.left = true;
        return;
      }
    }
  }
  b.x = b.x + dx;
}

void move_y(const TileMap& map, Box& b, Fixed dy, Hits& hits) {
  if (dy > Fixed()) {
    const Fixed edge = b.y + b.h;
    for (int row = edge.ceil(); row < (edge + dy).ceil(); ++row) {
      if (row_blocked(map, row, b, true)) {
        b.y = Fixed::from_int(row) - b.h;
        hits.down = true;
        return;
      }
    }
  } else if (dy < Fixed()) {
    for (int row = b.y.floor() - 1; row >= (b.y + dy).floor(); --row) {
      if (row_blocked(map, row, b, false)) {
        b.y = Fixed::from_int(row + 1);
        hits.up = true;
        return;
      }
    }
  }
  b.y = b.y + dy;
}

}  // namespace

MoveResult move_and_collide(const TileMap& map, Box box, Fixed dx, Fixed dy) noexcept {
  Hits hits;
  move_x(map, box, dx, hits);
  move_y(map, box, dy, hits);
  return {box, hits};
}

}  // namespace nightlight
