#pragma once

#include <cstdint>

#include "input.hpp"
#include "movement_config.hpp"
#include "player.hpp"
#include "rng.hpp"
#include "tilemap.hpp"

namespace nightlight {

// One update() call is one fixed timestep (tick); the shell drives the rate.
struct GameState {
  std::uint64_t tick = 0;
  Input input;  // input applied on the most recent tick
  std::uint64_t input_hash = 0xCBF29CE484222325ull;  // FNV-1a over every input so far
  Rng rng;
  MovementConfig movement;
  TileMap map;
  Player player;

  explicit constexpr GameState(std::uint64_t seed) : rng(seed) {}

  friend bool operator==(const GameState&, const GameState&) = default;
};

}  // namespace nightlight
