#include "goals.hpp"

namespace nightlight {

Box coin_box(TilePos cell) noexcept {
  constexpr Fixed size = Fixed::from_raw(49152);
  constexpr Fixed margin = Fixed::from_raw(8192);
  return {Fixed::from_int(cell.x) + margin, Fixed::from_int(cell.y) + margin, size, size};
}

Goals make_goals(const Level& level) noexcept {
  Goals goals;
  goals.coins = level.coins;
  goals.pieces = level.pieces;
  if (level.exit) {
    goals.exit = {Fixed::from_int(level.exit->x), Fixed::from_int(level.exit->y - 1), Fixed::from_int(1),
                  Fixed::from_int(2)};
  }
  return goals;
}

void step_goals(Goals& goals, const Box& player) noexcept {
  for (int i = 0; i < goals.coins.count; ++i) {
    const auto slot = static_cast<std::size_t>(i);
    if (goals.collected[slot] || !overlaps(player, coin_box(goals.coins.items[slot]))) continue;
    goals.collected[slot] = true;
    ++goals.collected_count;
  }
  for (int i = 0; i < goals.pieces.count; ++i) {
    const auto slot = static_cast<std::size_t>(i);
    if (goals.piece_held[slot] || !overlaps(player, coin_box(goals.pieces.items[slot]))) continue;
    goals.piece_held[slot] = true;
    ++goals.pieces_held;
  }
  if (goals.pieces_held == goals.pieces.count && overlaps(player, goals.exit)) goals.complete = true;
}

}  // namespace nightlight
