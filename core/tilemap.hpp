#pragma once

#include <array>
#include <cstdint>

namespace nightlight {

// Spikes block nothing.
enum class Tile : std::uint8_t { Empty, Solid, OneWay, FloorSpike, PitSpike };

// True if the tile can be stood on.
constexpr bool supports(Tile t) { return t == Tile::Solid || t == Tile::OneWay; }

// A grid of rooms_x by rooms_y rooms of 16x16 tiles, one tile = 1 unit, addressed in
// level coordinates. Outside the grid the sides and top are solid and below is open (a pit).
struct TileMap {
  static constexpr int kRoomSize = 16;
  static constexpr int kMaxRoomsX = 16;
  static constexpr int kMaxRoomsY = 8;
  static constexpr int kMaxWidth = kMaxRoomsX * kRoomSize;
  static constexpr int kMaxHeight = kMaxRoomsY * kRoomSize;

  int rooms_x = 1;
  int rooms_y = 1;
  std::array<Tile, kMaxWidth * kMaxHeight> tiles{};

  constexpr int width() const { return rooms_x * kRoomSize; }
  constexpr int height() const { return rooms_y * kRoomSize; }

  constexpr Tile at(int x, int y) const {
    if (x < 0 || y < 0 || x >= width()) return Tile::Solid;
    if (y >= height()) return Tile::Empty;
    return tiles[index(x, y)];
  }
  friend bool operator==(const TileMap&, const TileMap&) = default;

  // (x, y) must be inside the grid.
  constexpr void set(int x, int y, Tile t) { tiles[index(x, y)] = t; }

 private:
  static constexpr std::size_t index(int x, int y) { return static_cast<std::size_t>(y * kMaxWidth + x); }
};

}  // namespace nightlight
