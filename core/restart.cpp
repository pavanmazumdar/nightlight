#include "restart.hpp"

namespace nightlight {

namespace {

// Enemy i of the level is in slot i. Defeated and fallen ones stay gone.
void return_enemies(EntityPool& pool, const SpawnList<EnemySpawn, Level::kMaxEnemies>& spawns) {
  for (int i = 0; i < spawns.count; ++i) {
    const auto slot = static_cast<std::size_t>(i);
    Entity& e = pool.slots[slot];
    if (!e.active) continue;
    if (e.squish > 0) {
      pool.despawn(i);
      continue;
    }
    e = make_enemy(spawns.items[slot]);
    e.active = true;
  }
}

}  // namespace

void restart_at_checkpoint(GameState& state) noexcept {
  state.health = make_health(state.health_config);
  state.player = make_player(restart_cell(state.checkpoints, state.start));
  state.player.invulnerable = state.combat.invulnerable_ticks;
  snap_camera(state.camera, state.player.box, state.map.width(), state.map.height());
  return_enemies(state.entities, state.enemy_spawns);
}

}  // namespace nightlight
