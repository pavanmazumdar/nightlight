#pragma once

#include "game_state.hpp"
#include "input.hpp"

namespace nightlight {

// Advance the simulation by exactly one fixed timestep. Deterministic; never allocates.
// Does nothing once the level is complete. The world is frozen for a moment after a fall,
// before the player returns to the ledge. At game over the world is frozen until a newly
// pressed button or direction, once the wait is over, restarts at the last checkpoint.
void update(GameState& state, const Input& input) noexcept;

}  // namespace nightlight
