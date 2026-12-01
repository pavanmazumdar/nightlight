#include "update.hpp"

#include "bounce_boost.hpp"
#include "combat.hpp"
#include "hazards.hpp"
#include "respawn.hpp"

namespace nightlight {

namespace {

constexpr std::uint64_t pack(const Input& i) {
  return std::uint64_t{i.up} | std::uint64_t{i.down} << 1 | std::uint64_t{i.left} << 2 |
         std::uint64_t{i.right} << 3 | std::uint64_t{i.a} << 4 | std::uint64_t{i.b} << 5 |
         std::uint64_t{i.x} << 6 | std::uint64_t{i.y} << 7;
}

void step_floor_spikes(GameState& state) {
  const SpikeTouch spikes = touch_spikes(state.map, state.player.box, Tile::FloorSpike);
  if (!spikes.touching || state.player.invulnerable > 0 || state.health.game_over) return;
  hurt(state.player, spikes.area, state.combat);
  damage(state.health, state.health_config, state.health_config.floor_spike_damage);
}

// True if the player fell into a spike pit or out of the level. Costs nothing while invulnerable.
bool step_fall(GameState& state) {
  const bool out = state.player.box.y >= Fixed::from_int(state.map.height());
  if (!out && !touch_spikes(state.map, state.player.box, Tile::PitSpike).touching) return false;
  if (state.player.invulnerable == 0) damage(state.health, state.health_config, state.health_config.fall_damage);
  if (!state.health.game_over) state.ledge_return.wait = state.health_config.return_ticks;
  return true;
}

void step_world(GameState& state, const Input& input) {
  const Box player_before = state.player.box;
  const EntityPool entities_before = state.entities;
  step_player(state.player, state.movement, state.map, state.input, input);
  step_enemies(state.entities, state.enemy_spawns, state.movement, state.map);
  step_bounce_boost(state.player, state.movement, state.combat);
  if (resolve_contacts(state.player, state.entities, player_before, entities_before, state.combat)) {
    damage(state.health, state.health_config, state.health_config.dino_damage);
  }
  step_floor_spikes(state);
  const bool fell = step_fall(state);
  step_camera(state.camera, state.player.box, state.map.width(), state.map.height());
  step_goals(state.goals, state.player.box);
  if (state.goals.complete) {  // reaching the exit beats losing the last heart
    state.health.game_over = false;
    state.health.wait = 0;
    state.ledge_return.wait = 0;
    return;
  }
  if (fell || state.health.game_over) return;
  step_checkpoints(state.checkpoints, state.player.box);
  if (state.player.on_ground && on_safe_ground(state.map, state.player.box)) {
    state.ledge_return.ledge = state.player.box;
  }
}

void step_game_over(GameState& state, const Input& input) {
  if (state.health.wait > 0) {
    --state.health.wait;
  } else if ((pack(input) & ~pack(state.input)) != 0) {
    restart_at_checkpoint(state);
  }
}

}  // namespace

void update(GameState& state, const Input& input) noexcept {
  if (state.goals.complete) return;  // everything freezes
  if (state.health.game_over) {
    step_game_over(state, input);
  } else if (state.ledge_return.wait > 0) {
    if (--state.ledge_return.wait == 0) return_to_ledge(state);
  } else {
    step_world(state, input);
  }
  state.input = input;
  state.input_hash = (state.input_hash ^ pack(input)) * 0x100000001B3ull;
  state.rng.next();
  ++state.tick;
}

}  // namespace nightlight
