#pragma once

#include "entity_pool.hpp"
#include "level.hpp"
#include "movement_config.hpp"
#include "tilemap.hpp"

namespace nightlight {

// A new enemy standing on the bottom of cell `spawn.pos`, centred, facing left.
Entity make_enemy(const EnemySpawn& spawn) noexcept;

// One tick for every active enemy. Gravity and fall speed come from `cfg`.
// An enemy that drops out of the bottom of the level returns to its spawn; one with no spawn
// (enemy i is in slot i) is despawned.
void step_enemies(EntityPool& pool, const SpawnList<EnemySpawn, Level::kMaxEnemies>& spawns,
                  const MovementConfig& cfg, const TileMap& map) noexcept;

}  // namespace nightlight
