#include "update.hpp"

#include "combat.hpp"
#include "restart.hpp"

namespace nightlight {

namespace {

constexpr std::uint64_t pack(const Input& i) {
  return std::uint64_t{i.up} | std::uint64_t{i.down} << 1 | std::uint64_t{i.left} << 2 |
         std::uint64_t{i.right} << 3 | std::uint64_t{i.a} << 4 | std::uint64_t{i.b} << 5 |
         std::uint64_t{i.x} << 6 | std::uint64_t{i.y} << 7;
}

void step_world(GameState& state, const Input& input) {
  const Box player_before = state.player.box;
  const EntityPool entities_before = state.entities;
  step_player(state.player, state.movement, state.map, state.input, input);
  step_enemies(state.entities, state.movement, state.map);
  if (resolve_contacts(state.player, state.entities, player_before, entities_before, state.combat)) {
    damage(state.health, state.health_config, state.health_config.dino_damage);
  }
  step_camera(state.camera, state.player.box, state.map.width(), state.map.height());
  if (state.health.game_over) return;
  step_goals(state.goals, state.player.box);
  step_checkpoints(state.checkpoints, state.player.box);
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
  } else {
    step_world(state, input);
  }
  state.input = input;
  state.input_hash = (state.input_hash ^ pack(input)) * 0x100000001B3ull;
  state.rng.next();
  ++state.tick;
}

}  // namespace nightlight
