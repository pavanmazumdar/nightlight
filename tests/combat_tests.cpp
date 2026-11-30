#include <cstdint>
#include <initializer_list>
#include <vector>

#include "check.hpp"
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

void falling_from_above_is_a_stomp() {
  CHECK(contact(kX, kTop - kH + 4000, 0, 8000) == Contact::Stomp);
  // Fast fall: now past the middle, but the feet started above it.
  CHECK(contact(kX, kMiddle + 100 - kH, 0, 32768) == Contact::Stomp);
}

void feet_below_the_middle_before_the_fall_is_a_hit() {
  CHECK(contact(kX, kMiddle + 100 - kH, 0, 100) == Contact::Side);
  CHECK(contact(kX, kMiddle + 100 - kH, 0, 101) == Contact::Stomp);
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
  CHECK(contact(kX - kW + 1, y, 1000, 8000) == Contact::Stomp);  // 1/65536 tile of overlap
  CHECK(contact(kX + kW - 1, y, -1000, 8000) == Contact::Stomp);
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

void stomp_squishes_the_dino_and_bounces_one_tile() {
  const GameState s = step(above_dino(), 1);
  CHECK(dino(s).squish == s.combat.squish_ticks);
  CHECK(s.player.vy == -s.combat.stomp_bounce);
  CHECK(s.player.invulnerable == 0 && !s.player.on_ground && s.player.coyote == 0);
  near(rise(s), kOne);
}

void a_stomp_on_the_landing_tick_counts() {
  GameState s = above_dino();
  s.player.box.y = kStandingY - raw(30000);  // reaches the floor this tick, zeroing vy
  s.player.vy = raw(32768);
  const GameState r = step(s, 1);
  CHECK(r.player.box.y == kStandingY);
  CHECK(dino(r).squish > 0 && r.player.invulnerable == 0);
}

void a_squished_dino_is_harmless_then_removed() {
  GameState s = step(above_dino(), 1);
  s.player.box = {n(3), kStandingY, s.player.box.w, s.player.box.h};  // right on it
  s.player.vy = Fixed();
  const GameState later = step(s, s.combat.squish_ticks - 1);
  CHECK(dino(later).active && later.player.invulnerable == 0);
  CHECK(!dino(step(later, 1)).active);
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
  CHECK(dino(s).squish == 0);
  near(rise(s), kOne / 2);
  near(s.player.box.x - step(s, 40).player.box.x, kOne);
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

void stomping_works_while_invulnerable() {
  GameState s = above_dino();
  s.player.invulnerable = 50;
  s = step(s, 1);
  CHECK(dino(s).squish > 0 && s.player.vy == -s.combat.stomp_bounce);
}

void stomp_and_hit_together_do_both_and_hop_away() {
  GameState s = above_dino();
  s.player.vy = raw(20000);
  // A second dino beside the player's legs, below the feet's starting height.
  add_dino(s, s.player.box.x + s.player.box.w - raw(100), s.player.box.y + s.player.box.h - raw(40000));
  s.entities.slots[1].on_ground = false;
  s = step(s, 1);
  CHECK(dino(s, 0).squish > 0 && dino(s, 1).squish == 0);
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

void walkers_pass_through_a_squished_dino() {
  GameState s = standing();
  s.player.box.x = n(12);
  add_dino(s, n(5));
  s.entities.slots[0].facing = Facing::Right;
  add_dino(s, n(5) + kDinoSize + raw(500));
  s.entities.slots[1].squish = 1000;
  CHECK(dino(step(s, 20), 0).facing == Facing::Right);
}

void a_dino_stomped_mid_fall_keeps_falling() {
  GameState s = standing();
  add_dino(s, n(8), n(4));
  s.entities.slots[0].on_ground = false;
  s.entities.slots[0].squish = s.combat.squish_ticks;
  CHECK(dino(step(s, 10)).box.y > n(4));
}

void replay_with_stomps_and_hits_is_deterministic() {
  GameState s = above_dino();  // stomped at once
  for (const int x : {0, TileMap::kRoomSize - 1}) s.map.set(x, kFloorRow - 1, Tile::Solid);
  for (const int x : {8, 11}) add_dino(s, n(x));  // these walk back and forth into the player
  std::vector<Input> inputs;
  for (int i = 0; i < 600; ++i) inputs.push_back({.right = i > 200 && i % 200 < 60, .a = i > 200 && i % 45 < 5});

  GameState probe = s;
  int stomps = 0, hits = 0;
  for (const Input& in : inputs) {
    update(probe, in);
    if (probe.player.invulnerable == probe.combat.invulnerable_ticks) ++hits;
    for (const Entity& e : probe.entities.slots) stomps += e.squish == probe.combat.squish_ticks ? 1 : 0;
  }
  CHECK(stomps > 0 && hits > 0);
  CHECK(replay(s, inputs) == probe);
}

}  // namespace

int main() {
  falling_from_above_is_a_stomp();
  feet_below_the_middle_before_the_fall_is_a_hit();
  each_side_is_a_hit();
  an_enemy_that_was_above_is_not_a_hit();
  a_grazing_corner();
  a_diagonal_corner_into_a_higher_enemy_is_a_hit();
  stomp_squishes_the_dino_and_bounces_one_tile();
  a_stomp_on_the_landing_tick_counts();
  a_squished_dino_is_harmless_then_removed();
  a_side_hit_hurts_and_hops_away();
  knockback_leaves_the_controls_live();
  no_second_hit_while_invulnerable();
  stomping_works_while_invulnerable();
  stomp_and_hit_together_do_both_and_hop_away();
  a_dino_from_above_hops_off_and_walks_away();
  a_centred_dino_hops_the_way_it_faced();
  jumping_into_a_dino_from_below_bounces_it_off();
  a_bounced_dino_stays_harmless_until_clear();
  walkers_pass_through_a_squished_dino();
  a_dino_stomped_mid_fall_keeps_falling();
  replay_with_stomps_and_hits_is_deterministic();
}
