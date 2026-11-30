#pragma once

#include "game_state.hpp"

namespace nightlight {

// Leaves game over: full hearts, the player invulnerable at the last checkpoint (or the level
// start), surviving enemies back at their spawns. Coins and checkpoints are kept.
void restart_at_checkpoint(GameState& state) noexcept;

}  // namespace nightlight
