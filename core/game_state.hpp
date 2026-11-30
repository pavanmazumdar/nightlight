#pragma once

#include <cstdint>

#include "camera.hpp"
#include "combat_config.hpp"
#include "enemies.hpp"
#include "entity_pool.hpp"
#include "goals.hpp"
#include "input.hpp"
#include "level.hpp"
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
  CombatConfig combat;
  TileMap map;
  Player player;
  EntityPool entities;
  Camera camera;
  Goals goals;

  explicit constexpr GameState(std::uint64_t seed) : rng(seed) {}

  friend bool operator==(const GameState&, const GameState&) = default;
};

// Puts the level's tiles in the state, stands the player on the bottom of the start cell with
// the camera already on them, spawns the level's enemies and resets coins and the exit.
inline void start_level(GameState& state, const Level& level) noexcept {
  state.map = level.map;
  state.player = Player{};
  Box& box = state.player.box;
  const Fixed margin = Fixed::from_raw((Fixed::from_int(1) - box.w).raw() / 2);
  box.x = Fixed::from_int(level.start.x) + margin;
  box.y = Fixed::from_int(level.start.y + 1) - box.h;
  snap_camera(state.camera, box, state.map.width(), state.map.height());
  state.entities = {};
  for (const EnemySpawn& spawn : level.enemies.view()) state.entities.spawn(make_enemy(spawn));
  state.goals = make_goals(level);
}

}  // namespace nightlight
