#include <cstdint>
#include <initializer_list>
#include <vector>

#include "check.hpp"
#include "bounce_boost.hpp"
#include "combat.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr int kOne = 65536;
constexpr int kFloorRow = 10;
constexpr Fixed raw(int v) { return Fixed::from_raw(v); }
constexpr Fixed n(int v) { return Fixed::from_int(v); }

constexpr Fixed kDinoSize = raw(49152);
constexpr Fixed kDinoY = n(kFloorRow) - kDinoSize;
constexpr Fixed kStandingY = n(kFloorRow) - Player{}.box.h;

// A 0.75 x 0.75 enemy at (5, 5) that did not move, and a player box placed around it.
constexpr Motion kEnemy{{n(5), n(5), kDinoSize, kDinoSize}, {}, {}};

Contact contact(int x, int y, int dx, int dy) {
  const Box p{raw(x), raw(y), Player{}.box.w, Player{}.box.h};
  return classify_contact({p, raw(dx), raw(dy)}, kEnemy);
}

constexpr int kX = 5 * kOne;
constexpr int kTop = 5 * kOne;
constexpr int kW = 49152;          // both boxes
constexpr int kH = 106496;         // player
constexpr int kMiddle = kTop + kW / 2;

void falling_from_above_is_a_bounce() {
  CHECK(contact(kX, kTop - kH + 4000, 0, 8000) == Contact::Bounce);
  // Fast fall: now past the middle, but the feet started above it.
  CHECK(contact(kX, kMiddle + 100 - kH, 0, 32768) == Contact::Bounce);
}

void feet_below_the_middle_before_the_fall_is_a_hit() {
  CHECK(contact(kX, kMiddle + 100 - kH, 0, 100) == Contact::Side);
  CHECK(contact(kX, kMiddle + 100 - kH, 0, 101) == Contact::Bounce);
}

void each_side_is_a_hit() {
  const int y = kTop + kW - kH;  // standing level with the enemy
  CHECK(contact(kX - kW + 500, y, 1000, 0) == Contact::Side);   // from the left
  CHECK(contact(kX + kW - 500, y, -1000, 0) == Contact::Side);  // from the right
}

void an_enemy_that_was_above_is_not_a_hit() {
  // The player rose into its underside.
  CHECK(contact(kX, kTop + kW - 500, 0, -1000) == Contact::FromAbove);
  // The enemy fell onto a standing player.
  const Box p{n(5), raw(kTop + kW - 500), Player{}.box.w, Player{}.box.h};
  CHECK(classify_contact({p, {}, {}}, {kEnemy.box, {}, raw(1000)}) == Contact::FromAbove);
}

void a_diagonal_corner_into_a_higher_enemy_is_a_hit() {
  CHECK(contact(kX - kW + 500, kTop + kW - 500, 1000, -1000) == Contact::Side);
}

void a_grazing_corner() {
  const int y = kTop - kH + 1;
  CHECK(contact(kX - kW + 1, y, 1000, 8000) == Contact::Bounce);  // 1/65536 tile of overlap
  CHECK(contact(kX + kW - 1, y, -1000, 8000) == Contact::Bounce);
  CHECK(contact(kX - kW, y, 1000, 8000) == Contact::None);  // edges only touch
  CHECK(contact(kX, kTop - kH, 0, 8000) == Contact::None);
  // The same corner from below the middle is a hit.
  CHECK(contact(kX - kW + 1, kMiddle - kH + 9000, 1000, 8000) == Contact::Side);
}

// Floor on row 10; player standing at x = 3.
GameState standing() {
  GameState s(1);
  for (int x = 0; x < TileMap::kRoomSize; ++x) s.map.set(x, kFloorRow, Tile::Solid);
  s.player.box.x = n(3);
  s.player.box.y = kStandingY;
  s.player.on_ground = true;
  return s;
}

// Adds a dino that stays put unless something moves it (it has no room to patrol).
int add_dino(GameState& s, Fixed x, Fixed y = kDinoY) {
  Entity e;
  e.box = {x, y, kDinoSize, kDinoSize};
  e.on_ground = true;
  return s.entities.spawn(e);
}

const Entity& dino(const GameState& s, int i = 0) { return s.entities.slots[static_cast<std::size_t>(i)]; }

// The player in the air just above the floor dino at x = 3, falling.
GameState above_dino() {
  GameState s = standing();
  add_dino(s, n(3));
  s.player.box.y = kDinoY - s.player.box.h - raw(1000);
  s.player.on_ground = false;
  s.player.vy = raw(8000);
  return s;
}

GameState step(GameState s, int ticks, Input in = {}) {
  for (int i = 0; i < ticks; ++i) update(s, in);
  return s;
}

// How far above its current height the player gets with no input.
Fixed rise(GameState s) {
  const Fixed start = s.player.box.y;
  Fixed top = start;
  for (int i = 0; i < 40; ++i) {
    update(s, {});
    if (s.player.box.y < top) top = s.player.box.y;
  }
  return start - top;
}

void near(Fixed actual, int expected) {
  CHECK(actual.raw() > expected - 1000 && actual.raw() < expected + 1000);
}

void bounce_leaves_the_dino_alone_and_rises_one_tile() {
  const GameState s = step(above_dino(), 1);
  CHECK(dino(s).active && dino(s).underfoot);
  CHECK(s.player.vy == -s.combat.bounce);
  CHECK(s.player.invulnerable == 0 && !s.player.on_ground && s.player.coyote == 0);
  near(rise(s), kOne);
}

void a_bounced_dino_keeps_patrolling() {
  const GameState s = step(above_dino(), 1);
  const Fixed x = dino(s).box.x;
  CHECK(dino(step(s, 20)).box.x != x);
}

void a_bounce_on_the_landing_tick_counts() {
  GameState s = above_dino();
  s.player.box.y = kStandingY - raw(30000);  // reaches the floor this tick, zeroing vy
  s.player.vy = raw(32768);
  const GameState r = step(s, 1);
  CHECK(r.player.box.y == kStandingY);
  CHECK(dino(r).underfoot && r.player.invulnerable == 0);
}

// The player held on top of dino 0 (as if still overlapping it during the rise).
void pin_on_dino(GameState& s) {
  s.player.box = {dino(s).box.x, kStandingY, s.player.box.w, s.player.box.h};
  s.player.vx = s.player.vy = Fixed();
}

void a_dino_underfoot_is_harmless_until_the_player_is_clear() {
  GameState s = step(above_dino(), 1);
  CHECK(dino(s).underfoot);
  for (int i = 0; i < 10; ++i) {
    pin_on_dino(s);
    CHECK(overlaps(s.player.box, dino(s).box));
    update(s, {});
    CHECK(dino(s).underfoot && s.player.invulnerable == 0);
  }
  s.player.box.x = n(12);
  update(s, {});
  CHECK(!dino(s).underfoot);
}

void only_the_dino_underfoot_is_ignored_while_overlapping() {
  GameState s = step(above_dino(), 1);
  add_dino(s, n(9));  // another dino, not bounced on
  pin_on_dino(s);
  s.entities.slots[1].box.x = s.player.box.x + s.player.box.w - raw(500);
  s.entities.slots[1].facing = Facing::Left;
  update(s, {});
  CHECK(s.player.invulnerable == s.combat.invulnerable_ticks);  // hurt by the second dino
}

// A dino walking left into the standing player from the right.
GameState about_to_be_hit() {
  GameState s = standing();
  add_dino(s, s.player.box.x + s.player.box.w + raw(500));
  return s;
}

void a_side_hit_hurts_and_hops_away() {
  const GameState s = step(about_to_be_hit(), 1);
  CHECK(s.player.invulnerable == s.combat.invulnerable_ticks);
  CHECK(s.player.vx == -s.combat.knockback_vx);
  CHECK(s.player.vy == -s.combat.knockback_vy);
  CHECK(!dino(s).underfoot);
  near(rise(s), kOne / 2);
  near(s.player.box.x - step(s, 40).player.box.x, kOne);
}

void landing_on_a_green_dino_does_not_hurt_and_bounces() {
  GameState s = above_dino();
  s.entities.slots[0].kind = EnemyKind::GreenDino;
  s = step(s, 1);
  CHECK(s.player.invulnerable == 0 && s.player.vy == -s.combat.bounce);
  near(rise(s), kOne);
}

void a_green_dino_never_hurts_from_the_side() {
  GameState s = about_to_be_hit();
  s.entities.slots[0].kind = EnemyKind::GreenDino;
  CHECK(step(s, 20).player.invulnerable == 0);
  CHECK(step(about_to_be_hit(), 20).player.invulnerable > 0);  // red does
}

void knockback_leaves_the_controls_live() {
  const GameState s = step(about_to_be_hit(), 1);
  CHECK(step(s, 12, {.right = true}).player.vx > step(s, 12).player.vx);
  CHECK(step(s, 1, {.a = true}).player.vy > -s.combat.knockback_vy);  // no mid-air jump
}

void no_second_hit_while_invulnerable() {
  GameState s = step(about_to_be_hit(), 1);
  const auto touch = [](GameState& g) {
    g.player.box = {n(3), kStandingY, g.player.box.w, g.player.box.h};
    g.player.vx = g.player.vy = Fixed();
    g.entities.slots[0].box.x = g.player.box.x + raw(20000);
  };
  for (int i = 1; i < s.combat.invulnerable_ticks; ++i) {
    touch(s);
    update(s, {});
    CHECK(s.player.invulnerable == s.combat.invulnerable_ticks - i);
  }
  touch(s);
  update(s, {});
  CHECK(s.player.invulnerable == s.combat.invulnerable_ticks);
}

void bouncing_works_while_invulnerable() {
  GameState s = above_dino();
  s.player.invulnerable = 50;
  s = step(s, 1);
  CHECK(dino(s).underfoot && s.player.vy == -s.combat.bounce);
}

void bounce_and_hit_together_do_both_and_hop_away() {
  GameState s = above_dino();
  s.player.vy = raw(20000);
  // A second dino beside the player's legs, below the feet's starting height.
  add_dino(s, s.player.box.x + s.player.box.w - raw(100), s.player.box.y + s.player.box.h - raw(40000));
  s.entities.slots[1].on_ground = false;
  s = step(s, 1);
  CHECK(dino(s, 0).underfoot && !dino(s, 1).underfoot);
  CHECK(s.player.invulnerable == s.combat.invulnerable_ticks);
  CHECK(s.player.vy == -s.combat.knockback_vy && s.player.vx == -s.combat.knockback_vx);
}

// A dino dropping onto the standing player, `offset` to the right of centred.
GameState dino_overhead(int offset, Facing facing) {
  GameState s = standing();
  add_dino(s, s.player.box.x + raw(offset), kStandingY - kDinoSize - raw(500));
  s.entities.slots[0].on_ground = false;
  s.entities.slots[0].facing = facing;
  return s;
}

void a_dino_from_above_hops_off_and_walks_away() {
  for (const int offset : {-9000, 9000}) {
    GameState s = step(dino_overhead(offset, offset < 0 ? Facing::Right : Facing::Left), 1);
    CHECK(s.player.invulnerable == 0 && dino(s).bouncing);
    CHECK(dino(s).facing == (offset < 0 ? Facing::Left : Facing::Right));
    const Fixed start = dino(s).box.x;
    for (int i = 0; i < 120; ++i) {
      update(s, {});
      CHECK(s.player.invulnerable == 0);
    }
    CHECK(!dino(s).bouncing && dino(s).on_ground);
    CHECK(offset < 0 ? dino(s).box.x < start - n(1) : dino(s).box.x > start + n(1));
  }
}

void a_centred_dino_hops_the_way_it_faced() {
  for (const Facing f : {Facing::Left, Facing::Right}) {
    const GameState s = step(dino_overhead(0, f), 1);
    CHECK(dino(s).bouncing && dino(s).facing == f);
  }
}

void jumping_into_a_dino_from_below_bounces_it_off() {
  GameState s = standing();
  s.map.set(3, 7, Tile::OneWay);  // a ledge just above head height
  add_dino(s, n(3), n(7) - kDinoSize);
  s.player.coyote = s.movement.coyote_ticks;
  for (int i = 0; i < 20 && !dino(s).bouncing; ++i) update(s, {.a = true});
  CHECK(dino(s).bouncing && s.player.invulnerable == 0);
}

void a_bounced_dino_stays_harmless_until_clear() {
  GameState s = standing();
  add_dino(s, n(3) + raw(9000));
  s.entities.slots[0].bouncing = true;  // landed, still touching the player
  s.entities.slots[0].box.w = raw(kOne);
  s.map.set(5, kFloorRow - 1, Tile::Solid);
  GameState r = step(s, 1);
  CHECK(r.player.invulnerable == 0 && dino(r).bouncing);
  r.player.box.x = n(8);
  r = step(r, 1);
  CHECK(!dino(r).bouncing);
}

void replay_with_bounces_and_hits_is_deterministic() {
  GameState s = above_dino();  // bounced at once
  for (const int x : {0, TileMap::kRoomSize - 1}) s.map.set(x, kFloorRow - 1, Tile::Solid);
  for (const int x : {8, 11}) add_dino(s, n(x));  // these walk back and forth into the player
  std::vector<Input> inputs;
  for (int i = 0; i < 600; ++i) inputs.push_back({.right = i > 200 && i % 200 < 60, .a = i > 200 && i % 45 < 5});

  GameState probe = s;
  int bounces = 0, hits = 0;
  for (const Input& in : inputs) {
    update(probe, in);
    if (probe.player.invulnerable == probe.combat.invulnerable_ticks) ++hits;
    for (const Entity& e : probe.entities.slots) bounces += e.underfoot ? 1 : 0;
  }
  CHECK(bounces > 0 && hits > 0);
  CHECK(replay(s, inputs) == probe);
}

// Falls onto the floor dino from 4 tiles up, pressing jump `rel` ticks from the bounce tick
// (negative = before). Returns how far above where the bounce began the player gets.
Fixed rise_pressing_at(int rel) {
  GameState s = above_dino();
  s.player.box.y = kDinoY - s.player.box.h - n(4);
  GameState probe = s;
  int bounce_tick = 0;
  while (!dino(probe).underfoot && bounce_tick < 200) update(probe, {}), ++bounce_tick;
  CHECK(bounce_tick < 200);
  const int press_tick = bounce_tick + rel;
  Fixed top, start;
  for (int t = 1; t < bounce_tick + 40; ++t) {
    update(s, {.a = t == press_tick});
    if (t == bounce_tick) top = start = s.player.box.y;
    if (t >= bounce_tick && s.player.box.y < top) top = s.player.box.y;
  }
  return start - top;
}

void a_jump_press_inside_the_window_doubles_the_bounce() {
  const int before = CombatConfig{}.double_window_before, after = CombatConfig{}.double_window_after;
  for (const int rel : {-before, -1, 0, 1, after}) near(rise_pressing_at(rel), 5 * kOne);
}

void a_jump_press_outside_the_window_gives_the_normal_bounce() {
  const int before = CombatConfig{}.double_window_before, after = CombatConfig{}.double_window_after;
  for (const int rel : {-before - 1, -before - 5, after + 1, after + 5}) near(rise_pressing_at(rel), kOne);
}

void no_press_gives_the_normal_bounce() {
  near(rise_pressing_at(1000), kOne);
}

void jump_in_mid_air_away_from_a_dino_does_nothing() {
  GameState s = standing();
  s.player.box.y = s.player.box.y - n(3);
  s.player.on_ground = false;
  GameState quiet = s;
  for (int i = 0; i < 10; ++i) {
    update(s, {.a = i % 2 == 0});
    update(quiet, {});
    CHECK(s.player.vy == quiet.player.vy && s.player.boost_ticks == 0 && s.player.coyote == 0);
  }
}

void a_hit_in_the_after_window_cancels_the_boost() {
  const int b = 1;  // above_dino() bounces on its first tick
  auto run = [&](bool press) {
    GameState s = above_dino();
    for (int t = 1; t <= b + 4; ++t) {
      if (t == b + 2) {  // a dino beside the player's body: a side hit
        add_dino(s, s.player.box.x + s.player.box.w - raw(100), s.player.box.y + s.player.box.h - raw(40000));
        s.entities.slots[1].on_ground = false;
      }
      update(s, {.a = press && t == b + 4});
      if (t == b + 2) CHECK(s.player.invulnerable > 0 && s.player.boost_ticks == 0);
    }
    return s;
  };
  CHECK(run(true).player.vy == run(false).player.vy);
}

void a_hit_on_the_bounce_tick_gives_no_double_height() {
  GameState s = above_dino();
  s.player.vy = raw(20000);
  add_dino(s, s.player.box.x + s.player.box.w - raw(100), s.player.box.y + s.player.box.h - raw(40000));
  s.entities.slots[1].on_ground = false;
  update(s, {.a = true});
  CHECK(dino(s, 0).underfoot && s.player.invulnerable == s.combat.invulnerable_ticks);
  CHECK(s.player.vy == -s.combat.knockback_vy && s.player.boost_ticks == 0);
}

void one_press_doubles_only_one_bounce() {
  const CombatConfig cfg;
  Player p;
  p.press_age = 2;
  start_bounce(p, cfg);  // dino A: doubled
  CHECK(p.vy == -cfg.double_bounce);
  start_bounce(p, cfg);  // dino B a few ticks later, same press: normal
  CHECK(p.vy == -cfg.bounce);

  Player late;           // a press after a normal bounce also counts once
  start_bounce(late, cfg);
  late.press_age = 0;
  step_bounce_boost(late, MovementConfig{}, cfg);
  CHECK(late.vy < -cfg.bounce);
  start_bounce(late, cfg);
  CHECK(late.vy == -cfg.bounce);
}

void a_real_press_doubles_the_first_of_two_dino_bounces() {
  GameState s = above_dino();
  s.player.box.y = kDinoY - s.player.box.h - n(4);
  GameState probe = s;
  int bounce_tick = 0;
  while (!dino(probe).underfoot && bounce_tick < 200) update(probe, {}), ++bounce_tick;
  CHECK(bounce_tick < 200);
  const Input right{.right = true};
  for (int t = 1; t < bounce_tick - 2; ++t) update(s, {});
  update(s, {.a = true});  // the press, 2 ticks before landing
  update(s, {});
  update(s, {});
  CHECK(dino(s).underfoot && s.player.vy == -s.combat.double_bounce);

  // Run on to the top of the arc, then put a second dino where the player comes down.
  while (s.player.vy < Fixed()) update(s, right);
  GameState landing = s;
  while (landing.player.box.y + landing.player.box.h < n(kFloorRow) - kDinoSize) update(landing, right);
  add_dino(s, landing.player.box.x, kDinoY);
  s.entities.slots[1].facing = Facing::Right;
  int second = -1;
  for (int i = 0; i < 60 && second < 0; ++i) {
    update(s, right);
    if (dino(s, 1).underfoot) second = i;
  }
  CHECK(second >= 0 && s.player.vy == -s.combat.bounce);
}

void a_recorded_input_log_replays_identically_with_double_bounces() {
  GameState s = above_dino();
  s.player.box.y = kDinoY - s.player.box.h - n(4);
  std::vector<Input> inputs;
  for (int i = 0; i < 400; ++i) inputs.push_back({.a = i % 40 == 17 || i % 40 == 24});
  GameState probe = s;
  Fixed top = probe.player.box.y;
  for (const Input& in : inputs) {
    update(probe, in);
    if (probe.player.box.y < top) top = probe.player.box.y;
  }
  CHECK(kDinoY - s.player.box.h - top > n(4) + raw(kOne / 2));  // the first bounce was doubled (5 tiles)
  CHECK(replay(s, inputs) == probe);
  // Golden values from a recorded run (the settled jump cycle after the bounce); a change here means the simulation changed.
  CHECK(probe.player.box.y.raw() == 352996 && probe.player.vy.raw() == 5905);
}

}  // namespace

int main() {
  falling_from_above_is_a_bounce();
  feet_below_the_middle_before_the_fall_is_a_hit();
  each_side_is_a_hit();
  an_enemy_that_was_above_is_not_a_hit();
  a_grazing_corner();
  a_diagonal_corner_into_a_higher_enemy_is_a_hit();
  bounce_leaves_the_dino_alone_and_rises_one_tile();
  a_bounced_dino_keeps_patrolling();
  a_bounce_on_the_landing_tick_counts();
  a_dino_underfoot_is_harmless_until_the_player_is_clear();
  only_the_dino_underfoot_is_ignored_while_overlapping();
  a_side_hit_hurts_and_hops_away();
  landing_on_a_green_dino_does_not_hurt_and_bounces();
  a_green_dino_never_hurts_from_the_side();
  knockback_leaves_the_controls_live();
  no_second_hit_while_invulnerable();
  bouncing_works_while_invulnerable();
  bounce_and_hit_together_do_both_and_hop_away();
  a_dino_from_above_hops_off_and_walks_away();
  a_centred_dino_hops_the_way_it_faced();
  jumping_into_a_dino_from_below_bounces_it_off();
  a_bounced_dino_stays_harmless_until_clear();
  replay_with_bounces_and_hits_is_deterministic();
  a_jump_press_inside_the_window_doubles_the_bounce();
  a_jump_press_outside_the_window_gives_the_normal_bounce();
  no_press_gives_the_normal_bounce();
  jump_in_mid_air_away_from_a_dino_does_nothing();
  a_hit_on_the_bounce_tick_gives_no_double_height();
  a_hit_in_the_after_window_cancels_the_boost();
  one_press_doubles_only_one_bounce();
  a_real_press_doubles_the_first_of_two_dino_bounces();
  a_recorded_input_log_replays_identically_with_double_bounces();
}
