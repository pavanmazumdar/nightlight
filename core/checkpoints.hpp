#pragma once

#include <array>

#include "collision.hpp"
#include "level.hpp"

namespace nightlight {

struct Checkpoints {
  SpawnList<TilePos, Level::kMaxCheckpoints> cells;
  std::array<bool, Level::kMaxCheckpoints> active{};  // by index into cells
  int last = -1;  // index of the newest one activated; -1 before any

  friend bool operator==(const Checkpoints&, const Checkpoints&) = default;
};

// 16x32 px at 16 px per tile: the checkpoint's cell and the one above.
Box checkpoint_box(TilePos cell) noexcept;

// Activates the checkpoints `player` overlaps. Active ones stay active.
void step_checkpoints(Checkpoints& checkpoints, const Box& player) noexcept;

// The cell to restart in: the newest activated checkpoint, or `start`.
TilePos restart_cell(const Checkpoints& checkpoints, TilePos start) noexcept;

}  // namespace nightlight
