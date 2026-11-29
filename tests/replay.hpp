#pragma once

#include <cstdint>
#include <span>

#include "update.hpp"

// Runs one update() per input, in order, from a fresh state; returns the final state.
inline nightlight::GameState replay(std::uint64_t seed,
                                    std::span<const nightlight::Input> inputs) {
  nightlight::GameState state(seed);
  for (const auto& input : inputs) nightlight::update(state, input);
  return state;
}
