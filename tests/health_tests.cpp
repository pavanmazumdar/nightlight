#include <array>
#include <memory>
#include <string_view>
#include <vector>

#include "check.hpp"
#include "hazards.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr std::string_view kBlank = "................";
constexpr std::string_view kFull = "################";

// Technical fixture, not a game level: floor on row 13; coin, checkpoints, dino.
constexpr RoomData kRoom{0, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
                                kBlank, kBlank, kBlank, kBlank,
                                ".Pc.K..K...e..X.",
                                kFull, kFull, kFull}};

GameState started() {
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, {&kRoom, 1}}, *level) == LevelError::None);
  GameState s(1);
  start_level(s, *level);
  return s;
}

void step(GameState& s, int ticks, Input in = {}) {
  for (int i = 0; i < ticks; ++i) update(s, in);
}

Entity& dino(GameState& s) { return s.entities.slots[0]; }

// Puts the player in a column, standing on the floor.
void move_to(GameState& s, int column) { s.player = make_player({column, 12}); }

// Walks the dino into the player from the right for one tick.
void hit(GameState& s) {
  s.player.invulnerable = 0;
  s.player.vx = s.player.vy = Fixed();
  dino(s) = make_enemy({EnemyKind::SmallDino, {11, 12}});
  dino(s).active = true;
  dino(s).box.x = s.player.box.x + s.player.box.w - Fixed::from_raw(500);
  step(s, 1);
}

GameState game_over() {
  GameState s = started();
  while (!s.health.game_over) hit(s);
  return s;
}

void a_level_starts_with_three_hearts() {
  const GameState s = started();
  CHECK(s.health.points == 3 * kHeart && !s.health.game_over);
  CHECK(s.checkpoints.cells.count == 2 && s.checkpoints.last == -1);
}

void a_hit_costs_a_third_of_a_heart_and_play_goes_on() {
  GameState s = started();
  hit(s);
  CHECK(s.health.points == 3 * kHeart - kHeart / 3 && !s.health.game_over);
  const Fixed x = s.player.box.x;
  step(s, 1);
  CHECK(s.player.box.x < x);  // still hopping away, not respawned
  CHECK(s.health.points == 3 * kHeart - kHeart / 3);
}

void the_ninth_hit_is_game_over() {
  GameState s = started();
  for (int i = 0; i < 8; ++i) hit(s);
  CHECK(!s.health.game_over);
  hit(s);
  CHECK(s.health.game_over && s.health.points == 0);
}

void touching_a_checkpoint_activates_it_for_good() {
  GameState s = started();
  move_to(s, 4);
  step(s, 1);
  CHECK(s.checkpoints.active[0] && !s.checkpoints.active[1] && s.checkpoints.last == 0);
  move_to(s, 7);
  step(s, 1);
  CHECK(s.checkpoints.active[0] && s.checkpoints.active[1] && s.checkpoints.last == 1);
  move_to(s, 4);  // an older one does not take over
  step(s, 1);
  CHECK(s.checkpoints.last == 1);
}

void the_checkpoint_area_is_its_cell_and_the_one_above() {
  const Box b = checkpoint_box({4, 12});
  CHECK(b.x == Fixed::from_int(4) && b.y == Fixed::from_int(11));
  CHECK(b.w == Fixed::from_int(1) && b.h == Fixed::from_int(2));
}

void game_over_freezes_the_world() {
  GameState s = game_over();
  const GameState before = s;
  step(s, 200);
  CHECK(s.health.game_over);
  CHECK(s.player == before.player && s.entities == before.entities && s.camera == before.camera);
}

void a_new_press_is_accepted_only_after_a_second() {
  GameState s = game_over();
  CHECK(s.health.wait == 60);
  step(s, 59);
  step(s, 1, {.a = true});  // pressed a tick too early
  CHECK(s.health.game_over);
  step(s, 5, {.a = true});  // holding it is not a new press
  CHECK(s.health.game_over);
  step(s, 1);
  step(s, 1, {.a = true});
  CHECK(!s.health.game_over);
}

void any_button_or_direction_restarts() {
  for (const Input in : {Input{.up = true}, Input{.down = true}, Input{.left = true}, Input{.right = true},
                         Input{.a = true}, Input{.b = true}, Input{.x = true}, Input{.y = true}}) {
    GameState s = game_over();
    step(s, s.health.wait);
    step(s, 1, in);
    CHECK(!s.health.game_over && s.health.points == 3 * kHeart);
  }
}

void restart(GameState& s) {
  step(s, s.health.wait);
  step(s, 1, {.b = true});
}

void restart_without_a_checkpoint_is_at_the_level_start() {
  GameState s = game_over();
  restart(s);
  CHECK(s.player.box == make_player(s.start).box);
  CHECK(s.player.invulnerable == s.combat.invulnerable_ticks);
}

void restart_is_at_the_last_checkpoint_and_keeps_coins() {
  GameState s = started();
  move_to(s, 2);
  step(s, 1);
  CHECK(s.goals.collected_count == 1);
  move_to(s, 7);
  step(s, 1);
  while (!s.health.game_over) hit(s);
  restart(s);
  CHECK(s.player.box == make_player({7, 12}).box);
  Camera expected;
  snap_camera(expected, s.player.box, s.map.width(), s.map.height());
  CHECK(s.camera == expected);
  CHECK(s.goals.collected_count == 1 && s.goals.collected[0]);
  CHECK(s.checkpoints.active[1] && s.checkpoints.last == 1);
}

void surviving_dinos_return_and_defeated_ones_stay_gone() {
  const Entity spawned = started().entities.slots[0];

  GameState survivor = game_over();
  restart(survivor);
  CHECK(dino(survivor) == spawned);

  GameState squished = game_over();
  dino(squished).squish = 10;
  restart(squished);
  CHECK(!dino(squished).active);

  GameState gone = game_over();
  gone.entities.despawn(0);
  restart(gone);
  CHECK(!dino(gone).active);
}

void spike_tiles_load_and_block_nothing() {
  RoomData room = kRoom;
  room.rows[11] = "...^v...........";
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, {&room, 1}}, *level) == LevelError::None);
  CHECK(level->map.at(3, 11) == Tile::FloorSpike && level->map.at(4, 11) == Tile::PitSpike);
  const Box above{Fixed::from_int(3), Fixed::from_int(10), Fixed::from_int(2), Fixed::from_int(1)};
  CHECK(!move_and_collide(level->map, above, Fixed(), Fixed::from_int(1)).hits.down);
}

void replay_through_game_over_and_restart_is_deterministic() {
  const GameState s = started();
  std::vector<Input> inputs;
  // Walk right into the dino, then stand: it keeps coming back until game over.
  for (int i = 0; i < 4000; ++i) inputs.push_back({.right = i < 60, .b = i % 200 == 199});

  GameState probe = s;
  int game_overs = 0, restarts = 0;
  for (const Input& in : inputs) {
    const bool was_over = probe.health.game_over;
    update(probe, in);
    game_overs += !was_over && probe.health.game_over ? 1 : 0;
    restarts += was_over && !probe.health.game_over ? 1 : 0;
  }
  CHECK(game_overs > 0 && restarts > 0);
  CHECK(replay(s, inputs) == probe);
}

constexpr int kPixel = 4096;

// Spikes on the floor in columns 3 and 4; a one-room pit with pit spikes in columns 6 and 7;
// a bottomless gap in columns 11 and 12.
GameState hazards() {
  constexpr RoomData room{0, 0, {kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank, kBlank,
                                 kBlank, kBlank, kBlank, kBlank,
                                 ".P.^^.........X.",
                                 "######..###..###",
                                 "######vv###..###",
                                 "###########..###"}};
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, {&room, 1}}, *level) == LevelError::None);
  GameState s(1);
  start_level(s, *level);
  step(s, 2);
  return s;
}

// Drops the player into the column from just above the floor and runs until the fall counts.
void fall_into(GameState& s, int column) {
  s.player.box = make_player({column, 12}).box;
  s.player.box.x = Fixed::from_int(column);
  s.player.vx = s.player.vy = Fixed();
  s.player.on_ground = false;
  for (int i = 0; i < 100 && s.ledge_return.wait == 0 && !s.health.game_over; ++i) step(s, 1);
}

void the_spike_area_is_the_bottom_centre_of_its_cell() {
  const Box b = spike_box({3, 12});
  CHECK(b.x == Fixed::from_raw(3 * 65536 + 2 * kPixel) && b.w == Fixed::from_raw(12 * kPixel));
  CHECK(b.y == Fixed::from_raw(12 * 65536 + 10 * kPixel) && b.h == Fixed::from_raw(6 * kPixel));
}

void a_floor_spike_costs_a_third_and_hops_away() {
  for (const int side : {-1, 1}) {
    GameState s = hazards();
    s.player.box = make_player({side < 0 ? 3 : 4, 12}).box;
    s.player.box.x = s.player.box.x + Fixed::from_raw(side * 6 * kPixel);
    step(s, 1);
    CHECK(s.health.points == 3 * kHeart - kHeart / 3 && s.ledge_return.wait == 0);
    CHECK(s.player.invulnerable == s.combat.invulnerable_ticks && s.player.vy == -s.combat.knockback_vy);
    CHECK(s.player.vx == (side < 0 ? -s.combat.knockback_vx : s.combat.knockback_vx));
    const int points = s.health.points;
    step(s, 5);  // still invulnerable
    CHECK(s.health.points == points);
  }
}

void spikes_hopped_evenly_go_straight_up() {
  GameState s = hazards();
  s.player.box = make_player({3, 12}).box;
  s.player.box.x = Fixed::from_int(4) - Fixed::from_raw(s.player.box.w.raw() / 2);  // between the two
  step(s, 1);
  CHECK(s.player.vx == Fixed() && s.player.vy == -s.combat.knockback_vy);
}

void a_fall_costs_a_third_and_returns_to_the_ledge_after_half_a_second() {
  for (const int column : {6, 11}) {  // spike pit, abyss
    GameState s = hazards();
    const Box ledge = s.player.box;
    fall_into(s, column);
    CHECK(s.health.points == 3 * kHeart - kHeart / 3 && s.ledge_return.wait == 30);
    if (column == 11) CHECK(s.player.box.y >= Fixed::from_int(s.map.height()));
    const Box fallen = s.player.box;
    const EntityPool entities = s.entities;
    step(s, 29, {.right = true});
    CHECK(s.player.box == fallen && s.entities == entities);
    step(s, 1);
    CHECK(s.player.box == ledge && s.player.invulnerable == s.combat.invulnerable_ticks);
    Camera expected;
    snap_camera(expected, ledge, s.map.width(), s.map.height());
    CHECK(s.camera == expected);
  }
}

void a_fall_counts_only_once_fully_below_the_level() {
  GameState s = hazards();
  s.player.box.x = Fixed::from_int(11);
  const Fixed bottom = Fixed::from_int(s.map.height());
  s.player.box.y = bottom - Fixed::from_int(1);  // mostly below, head still inside
  s.player.vy = Fixed();
  step(s, 1);
  CHECK(s.player.box.y < bottom && s.ledge_return.wait == 0);
  for (int i = 0; i < 100 && s.ledge_return.wait == 0; ++i) step(s, 1);
  CHECK(s.player.box.y >= bottom);
}

void a_fall_while_invulnerable_is_free() {
  GameState s = hazards();
  s.player.invulnerable = 90;
  fall_into(s, 6);
  CHECK(s.health.points == 3 * kHeart && s.ledge_return.wait > 0);
}

void the_ledge_needs_the_whole_base_on_safe_ground() {
  GameState s = hazards();
  const Box before = s.ledge_return.ledge;
  Box box = before;
  box.x = Fixed::from_int(6) - Fixed::from_raw(s.player.box.w.raw() / 2);  // overhanging the pit
  CHECK(!on_safe_ground(s.map, box));
  s.player.box = box;
  step(s, 1);
  CHECK(s.player.on_ground && s.ledge_return.ledge == before);
  box.x = Fixed::from_int(6) - box.w;  // wholly on the last tile
  CHECK(on_safe_ground(s.map, box));
  box.x = Fixed::from_int(3);  // among the floor spikes
  CHECK(!on_safe_ground(s.map, box));
}

void falling_with_the_last_third_is_game_over_with_no_return() {
  GameState s = hazards();
  s.health.points = kHeart / 3;
  fall_into(s, 11);
  CHECK(s.health.game_over && s.ledge_return.wait == 0);
  step(s, s.health.wait);
  step(s, 1, {.a = true});
  CHECK(!s.health.game_over && s.player.box == make_player(s.start).box);
}

void reaching_the_exit_beats_losing_the_last_third() {
  GameState s = started();
  s.health.points = kHeart / 3;
  move_to(s, 14);
  hit(s);
  CHECK(s.health.points == 0);  // the hit landed
  CHECK(s.goals.complete && !s.health.game_over && s.health.wait == 0);
}

void replay_with_falls_and_returns_is_deterministic() {
  GameState s = hazards();
  s.player = make_player({5, 12});  // beside the spike pit
  s.ledge_return.ledge = s.player.box;
  std::vector<Input> inputs;
  // Walks off the ledge every few seconds; presses B to leave game over.
  for (int i = 0; i < 4000; ++i) inputs.push_back({.right = i % 200 < 40, .b = i % 200 == 199});

  GameState probe = s;
  int returns = 0;
  bool over = false;
  for (const Input& in : inputs) {
    const int waiting = probe.ledge_return.wait;
    update(probe, in);
    returns += waiting == 1 ? 1 : 0;
    over = over || probe.health.game_over;
  }
  CHECK(returns > 0 && over);
  CHECK(replay(s, inputs) == probe);
}

}  // namespace

int main() {
  the_spike_area_is_the_bottom_centre_of_its_cell();
  a_floor_spike_costs_a_third_and_hops_away();
  spikes_hopped_evenly_go_straight_up();
  a_fall_costs_a_third_and_returns_to_the_ledge_after_half_a_second();
  a_fall_counts_only_once_fully_below_the_level();
  a_fall_while_invulnerable_is_free();
  the_ledge_needs_the_whole_base_on_safe_ground();
  falling_with_the_last_third_is_game_over_with_no_return();
  reaching_the_exit_beats_losing_the_last_third();
  replay_with_falls_and_returns_is_deterministic();
  a_level_starts_with_three_hearts();
  a_hit_costs_a_third_of_a_heart_and_play_goes_on();
  the_ninth_hit_is_game_over();
  touching_a_checkpoint_activates_it_for_good();
  the_checkpoint_area_is_its_cell_and_the_one_above();
  game_over_freezes_the_world();
  a_new_press_is_accepted_only_after_a_second();
  any_button_or_direction_restarts();
  restart_without_a_checkpoint_is_at_the_level_start();
  restart_is_at_the_last_checkpoint_and_keeps_coins();
  surviving_dinos_return_and_defeated_ones_stay_gone();
  spike_tiles_load_and_block_nothing();
  replay_through_game_over_and_restart_is_deterministic();
}
