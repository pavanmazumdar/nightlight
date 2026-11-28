#pragma once

#include <cstdint>

#include "input.hpp"
#include "rng.hpp"

namespace nightlight {

// Simulation runs at a fixed rate; one update() call is one tick.
inline constexpr int kTicksPerSecond = 60;

struct GameState {
  std::uint64_t tick = 0;
  Input input;  // input applied on the most recent tick
  Rng rng;

  explicit constexpr GameState(std::uint64_t seed) : rng(seed) {}

  friend bool operator==(const GameState&, const GameState&) = default;
};

}  // namespace nightlight
