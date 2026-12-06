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
  for (int i = 0; i < 80; ++i) {
    update(s, {});
    if (s.player.box.y < top) top = s.player.box.y;
  }
  return start - top;
}

void near(Fixed actual, int expected) {
  CHECK(actual.raw() > expected - 1000 && actual.raw() < expected + 1000);
}

void bounce_leaves_the_dino_alone_and_rises_five_tiles() {
  const GameState s = step(above_dino(), 1);
  CHECK(dino(s).active && dino(s).underfoot);
  CHECK(s.player.vy == -s.combat.bounce);
  CHECK(s.player.invulnerable == 0 && !s.player.on_ground && s.player.coyote == 0);
  near(rise(s), 5 * kOne);
}

void a_press_makes_no_difference_to_the_bounce() {
  for (const int press_tick : {0, 1}) {
    GameState s = above_dino();
    update(s, {.a = press_tick == 0});
    CHECK(dino(s).underfoot && s.player.vy == -s.combat.bounce);
    near(rise(s), 5 * kOne);
  }
}

void a_stomped_dino_stands_still_then_patrols_again() {
  for (const EnemyKind kind : {EnemyKind::GreenDino, EnemyKind::RedDino}) {
    GameState s = above_dino();
    s.entities.slots[0].kind = kind;
    s = step(s, 1);
    const int pause = s.combat.stomp_pause_ticks;
    CHECK(pause == 30 && dino(s).stunned == pause);
    const Fixed x = dino(s).box.x;
    for (int i = 0; i < pause; ++i) {
      update(s, {});
      CHECK(dino(s).box.x == x);
    }
    CHECK(dino(s).stunned == 0);
    update(s, {});
    CHECK(dino(s).box.x != x);
  }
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

void a_stunned_dino_without_support_still_falls() {
  GameState s = standing();
  add_dino(s, n(3), n(2));
  s.entities.slots[0].stunned = 30;
  s.entities.slots[0].on_ground = false;
  s.player.box.x = n(10);
  s = step(s, 5);
  CHECK(dino(s).box.y > n(2) && dino(s).stunned == 30);
}

void a_stomped_red_dino_is_harmless_while_paused() {
  for (const int stunned : {10, 0}) {
    GameState s = about_to_be_hit();
    s.entities.slots[0].kind = EnemyKind::RedDino;
    s.entities.slots[0].stunned = stunned;
    update(s, {});
    CHECK((s.player.invulnerable > 0) == (stunned == 0));
  }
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
  near(rise(s), 5 * kOne);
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

}  // namespace

int main() {
  falling_from_above_is_a_bounce();
  feet_below_the_middle_before_the_fall_is_a_hit();
  each_side_is_a_hit();
  an_enemy_that_was_above_is_not_a_hit();
  a_grazing_corner();
  a_diagonal_corner_into_a_higher_enemy_is_a_hit();
  bounce_leaves_the_dino_alone_and_rises_five_tiles();
  a_press_makes_no_difference_to_the_bounce();
  a_stomped_dino_stands_still_then_patrols_again();
  a_stunned_dino_without_support_still_falls();
  a_stomped_red_dino_is_harmless_while_paused();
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
}
