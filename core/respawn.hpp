#pragma once

#include "game_state.hpp"

namespace nightlight {

// Both leave the player standing, invulnerable, with the camera on them.

// Back to the ledge fallen from. Enemies stay where they are.
void return_to_ledge(GameState& state) noexcept;

// Leaves game over: full hearts at the last checkpoint (or the level start), surviving
// enemies back at their spawns. Coins, pieces and checkpoints are kept.
void restart_at_checkpoint(GameState& state) noexcept;

}  // namespace nightlight
