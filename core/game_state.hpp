#pragma once

#include <cstdint>

#include "camera.hpp"
#include "checkpoints.hpp"
#include "combat_config.hpp"
#include "enemies.hpp"
#include "entity_pool.hpp"
#include "goals.hpp"
#include "health.hpp"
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
  HealthConfig health_config;
  TileMap map;
  Player player;
  EntityPool entities;
  Camera camera;
  Goals goals;
  Health health;
  LedgeReturn ledge_return;
  Checkpoints checkpoints;
  TilePos start;
  SpawnList<EnemySpawn, Level::kMaxEnemies> enemy_spawns;

  explicit constexpr GameState(std::uint64_t seed) : rng(seed) {}

  friend bool operator==(const GameState&, const GameState&) = default;
};

// Puts the level's tiles in the state, stands the player on the bottom of the start cell with
// the camera already on them, spawns the level's enemies and resets coins, the exit, hearts
// and checkpoints.
inline void start_level(GameState& state, const Level& level) noexcept {
  state.map = level.map;
  state.start = level.start;
  state.player = make_player(level.start);
  snap_camera(state.camera, state.player.box, state.map.width(), state.map.height());
  state.entities = {};
  state.enemy_spawns = level.enemies;
  for (const EnemySpawn& spawn : level.enemies.view()) state.entities.spawn(make_enemy(spawn));
  state.goals = make_goals(level);
  state.health = make_health(state.health_config);
  state.ledge_return = {state.player.box, 0};
  state.checkpoints = {level.checkpoints, {}, -1};
}

}  // namespace nightlight
