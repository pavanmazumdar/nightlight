#include "level.hpp"

namespace nightlight {

namespace {

constexpr int kRoom = TileMap::kRoomSize;

struct Markers {
  bool start = false, exit = false;
};

LevelError place(char c, TilePos pos, Level& level, Markers& seen) {
  switch (c) {
    case '.':
      level.map.set(pos.x, pos.y, Tile::Empty);
      return LevelError::None;
    case '#':
      level.map.set(pos.x, pos.y, Tile::Solid);
      return LevelError::None;
    case '-':
      level.map.set(pos.x, pos.y, Tile::OneWay);
      return LevelError::None;
    case '^':
      level.map.set(pos.x, pos.y, Tile::FloorSpike);
      return LevelError::None;
    case 'v':
      level.map.set(pos.x, pos.y, Tile::PitSpike);
      return LevelError::None;
    default:
      break;
  }
  // Everything else is a spawn point standing in an empty cell.
  level.map.set(pos.x, pos.y, Tile::Empty);
  switch (c) {
    case 'P':
      if (seen.start) return LevelError::DuplicateStart;
      seen.start = true;
      level.start = pos;
      return LevelError::None;
    case 'X':
      if (seen.exit) return LevelError::DuplicateExit;
      seen.exit = true;
      level.exit = pos;
      return LevelError::None;
    case 'K':
      return level.checkpoints.add(pos) ? LevelError::None : LevelError::TooManyCheckpoints;
    case 'c':
      return level.coins.add(pos) ? LevelError::None : LevelError::TooManyCoins;
    case 'a':
      return level.pieces.add(pos) ? LevelError::None : LevelError::TooManyPieces;
    case 'g':
      return level.enemies.add({EnemyKind::GreenDino, pos}) ? LevelError::None : LevelError::TooManyEnemies;
    case 'r':
      return level.enemies.add({EnemyKind::RedDino, pos}) ? LevelError::None : LevelError::TooManyEnemies;
    default:
      return LevelError::UnknownTile;
  }
}

}  // namespace

LevelError load_level(const LevelData& data, Level& out) noexcept {
  if (data.rooms_x < 1 || data.rooms_x > TileMap::kMaxRoomsX || data.rooms_y < 1 ||
      data.rooms_y > TileMap::kMaxRoomsY) {
    return LevelError::BadSize;
  }
  // Reset in place: a temporary Level is too big for a handheld stack.
  out.map.rooms_x = data.rooms_x;
  out.map.rooms_y = data.rooms_y;
  out.map.tiles.fill(Tile::Solid);  // slots without a room stay solid
  out.start = {};
  out.exit = {};
  out.enemies = {};
  out.coins = {};
  out.checkpoints = {};
  out.pieces = {};

  std::array<bool, TileMap::kMaxRoomsX * TileMap::kMaxRoomsY> filled{};
  Markers seen;
  for (const RoomData& room : data.rooms) {
    if (room.x < 0 || room.y < 0 || room.x >= data.rooms_x || room.y >= data.rooms_y) {
      return LevelError::RoomOutOfRange;
    }
    bool& slot = filled[static_cast<std::size_t>(room.y * TileMap::kMaxRoomsX + room.x)];
    if (slot) return LevelError::DuplicateRoom;
    slot = true;

    for (int row = 0; row < kRoom; ++row) {
      const std::string_view line = room.rows[static_cast<std::size_t>(row)];
      if (line.size() != kRoom) return LevelError::BadRowLength;
      for (int col = 0; col < kRoom; ++col) {
        const TilePos pos{room.x * kRoom + col, room.y * kRoom + row};
        const auto error = place(line[static_cast<std::size_t>(col)], pos, out, seen);
        if (error != LevelError::None) return error;
      }
    }
  }
  if (!seen.start) return LevelError::MissingStart;
  if (!seen.exit) return LevelError::MissingExit;
  return LevelError::None;
}

}  // namespace nightlight
