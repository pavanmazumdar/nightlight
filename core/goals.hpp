#pragma once

#include <array>

#include "collision.hpp"
#include "level.hpp"

namespace nightlight {

// Coins, artifact pieces and the exit of the level being played. A respawn must leave this untouched.
struct Goals {
  SpawnList<TilePos, Level::kMaxCoins> coins;  // coins.count is the total
  std::array<bool, Level::kMaxCoins> collected{};  // by index into coins
  int collected_count = 0;
  SpawnList<TilePos, Level::kMaxPieces> pieces;  // pieces.count is the total
  std::array<bool, Level::kMaxPieces> piece_held{};  // by index into pieces
  int pieces_held = 0;
  Box exit;  // empty if the level has none
  bool complete = false;

  friend bool operator==(const Goals&, const Goals&) = default;
};

// 12x12 px at 16 px per tile, centred in the coin's cell.
Box coin_box(TilePos cell) noexcept;

// Nothing collected. The exit, if any, is a 16x32 px doorway: its cell and the one above.
Goals make_goals(const Level& level) noexcept;

// Collects the coins and pieces `player` overlaps. Completes the level if it overlaps the exit
// while holding every piece the level has.
void step_goals(Goals& goals, const Box& player) noexcept;

}  // namespace nightlight
