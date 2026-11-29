#pragma once

#include <cstdint>
#include <span>

#include "update.hpp"

// Runs one update() per input, in order, from `state`; returns the final state.
inline nightlight::GameState replay(nightlight::GameState state,
                                    std::span<const nightlight::Input> inputs) {
  for (const auto& input : inputs) nightlight::update(state, input);
  return state;
}

// Same, from a fresh state with the given seed.
inline nightlight::GameState replay(std::uint64_t seed,
                                    std::span<const nightlight::Input> inputs) {
  return replay(nightlight::GameState(seed), inputs);
}
