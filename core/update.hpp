#pragma once

#include "game_state.hpp"
#include "input.hpp"

namespace nightlight {

// Advance the simulation by exactly one fixed timestep. Deterministic; never allocates.
// Does nothing once the level is complete.
void update(GameState& state, const Input& input) noexcept;

}  // namespace nightlight
