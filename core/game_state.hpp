#pragma once

#include <cstdint>

#include "input.hpp"
#include "rng.hpp"

namespace nightlight {

// One update() call is one fixed timestep (tick); the shell drives the rate.
struct GameState {
  std::uint64_t tick = 0;
  Input input;  // input applied on the most recent tick
  Rng rng;

  explicit constexpr GameState(std::uint64_t seed) : rng(seed) {}

  friend bool operator==(const GameState&, const GameState&) = default;
};

}  // namespace nightlight
