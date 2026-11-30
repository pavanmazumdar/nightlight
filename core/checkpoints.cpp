#include "checkpoints.hpp"

namespace nightlight {

Box checkpoint_box(TilePos cell) noexcept {
  return {Fixed::from_int(cell.x), Fixed::from_int(cell.y - 1), Fixed::from_int(1), Fixed::from_int(2)};
}

void step_checkpoints(Checkpoints& checkpoints, const Box& player) noexcept {
  for (int i = 0; i < checkpoints.cells.count; ++i) {
    const auto slot = static_cast<std::size_t>(i);
    if (checkpoints.active[slot] || !overlaps(player, checkpoint_box(checkpoints.cells.items[slot]))) continue;
    checkpoints.active[slot] = true;
    checkpoints.last = i;
  }
}

TilePos restart_cell(const Checkpoints& checkpoints, TilePos start) noexcept {
  return checkpoints.last < 0 ? start : checkpoints.cells.items[static_cast<std::size_t>(checkpoints.last)];
}

}  // namespace nightlight
