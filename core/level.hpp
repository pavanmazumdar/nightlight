#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

#include "tilemap.hpp"

// Level format: ADR-0004.
namespace nightlight {

// A tile cell in level coordinates.
struct TilePos {
  int x = 0, y = 0;

  friend bool operator==(const TilePos&, const TilePos&) = default;
};

enum class EnemyKind : std::uint8_t { GreenDino, RedDino };

struct EnemySpawn {
  EnemyKind kind = EnemyKind::RedDino;
  TilePos pos;

  friend bool operator==(const EnemySpawn&, const EnemySpawn&) = default;
};

template <class T, int Capacity>
struct SpawnList {
  std::array<T, Capacity> items{};
  int count = 0;

  // False when full.
  constexpr bool add(const T& item) {
    if (count == Capacity) return false;
    items[static_cast<std::size_t>(count++)] = item;
    return true;
  }
  constexpr std::span<const T> view() const { return {items.data(), static_cast<std::size_t>(count)}; }

  friend bool operator==(const SpawnList&, const SpawnList&) = default;
};

struct Level {
  static constexpr int kMaxEnemies = 64;
  static constexpr int kMaxCoins = 256;
  static constexpr int kMaxCheckpoints = 16;
  static constexpr int kMaxPieces = 4;

  TileMap map;
  TilePos start;
  std::optional<TilePos> exit;  // none: the level cannot be completed
  SpawnList<EnemySpawn, kMaxEnemies> enemies;
  SpawnList<TilePos, kMaxCoins> coins;
  SpawnList<TilePos, kMaxCheckpoints> checkpoints;
  SpawnList<TilePos, kMaxPieces> pieces;

  friend bool operator==(const Level&, const Level&) = default;
};

// Static source data. Each row is 16 characters:
//   .  empty        #  solid        -  one-way platform
//   P  player start X  exit         K  checkpoint
//   c  coin         a  artifact piece
//   g  green dino (harmless)
//   r  red dino (hurts from the side)
//   ^  floor spikes v  pit spikes
struct RoomData {
  int x = 0, y = 0;  // slot in the room grid
  std::array<std::string_view, TileMap::kRoomSize> rows;
};

// Grid slots with no room are solid.
struct LevelData {
  int rooms_x, rooms_y;
  std::span<const RoomData> rooms;
};

enum class LevelError : std::uint8_t {
  None,
  BadSize,
  RoomOutOfRange,
  DuplicateRoom,
  BadRowLength,
  UnknownTile,
  MissingStart,
  DuplicateStart,
  DuplicateExit,
  TooManyEnemies,
  TooManyCoins,
  TooManyCheckpoints,
  TooManyPieces,
};

// Builds `out` from `data`. On any error other than None, `out` must not be used.
[[nodiscard]] LevelError load_level(const LevelData& data, Level& out) noexcept;

}  // namespace nightlight
