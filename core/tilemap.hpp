#pragma once

#include <array>
#include <cstdint>

namespace nightlight {

enum class Tile : std::uint8_t { Empty, Solid, OneWay };

// One room: 16x16 tiles, one tile = 1 unit. Cells outside the room are solid.
struct TileMap {
  static constexpr int kWidth = 16;
  static constexpr int kHeight = 16;

  std::array<Tile, kWidth * kHeight> tiles{};

  constexpr Tile at(int x, int y) const {
    if (x < 0 || y < 0 || x >= kWidth || y >= kHeight) return Tile::Solid;
    return tiles[static_cast<std::size_t>(y * kWidth + x)];
  }
  friend bool operator==(const TileMap&, const TileMap&) = default;

  constexpr void set(int x, int y, Tile t) { tiles[static_cast<std::size_t>(y * kWidth + x)] = t; }
};

}  // namespace nightlight
