#include <array>
#include <cstdint>
#include <memory>
#include <string_view>
#include <vector>

#include "check.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr std::string_view kBlank = "................";
constexpr std::string_view kFull = "################";

constexpr Fixed n(int v) { return Fixed::from_int(v); }

// One room, otherwise empty, with `row` as row 7 and `below` as row 8.
// Levels are large; keep them off the stack.
std::unique_ptr<Level> room(std::string_view row, std::string_view below) {
  RoomData data{0, 0, {}};
  data.rows.fill(kBlank);
  data.rows[0] = "P.............X.";
  data.rows[7] = row;
  data.rows[8] = below;
  auto level = std::make_unique<Level>();
  CHECK(load_level({1, 1, {&data, 1}}, *level) == LevelError::None);
  return level;
}

GameState started(const Level& level) {
  GameState s(1);
  start_level(s, level);
  return s;
}

const Entity& dino(const GameState& s, int i = 0) { return s.entities.slots[static_cast<std::size_t>(i)]; }

int active(const GameState& s) {
  int count = 0;
  for (const Entity& e : s.entities.slots) count += e.active ? 1 : 0;
  return count;
}

// What one dino did over a run.
struct Walk {
  Fixed min_x = n(100), max_x = n(-100);
  int turns = 0;
};

// Runs `ticks`, checking the dino stays on the ground at the same height.
Walk patrol(GameState& s, int ticks) {
  Walk w;
  const Fixed y = dino(s).box.y;
  for (int i = 0; i < ticks; ++i) {
    const Entity before = dino(s);
    update(s, {});
    const Entity& now = dino(s);
    CHECK(now.active && now.on_ground && now.box.y == y);
    if (now.box.x < w.min_x) w.min_x = now.box.x;
    if (now.box.x > w.max_x) w.max_x = now.box.x;
    if (now.facing != before.facing) ++w.turns;
  }
  return w;
}

void level_spawns_become_entities() {
  const auto l = room("...r.....r......", kFull);
  GameState s = started(*l);
  CHECK(active(s) == 2);
  const Entity& e = dino(s);
  CHECK(e.kind == EnemyKind::RedDino && e.facing == Facing::Left);
  CHECK(e.box.w == Fixed::from_raw(49152) && e.box.h == Fixed::from_raw(49152));
  CHECK(e.box.x.raw() == 3 * 65536 + 8192);  // centred in cell 3
  CHECK(e.box.y + e.box.h == n(8));
  CHECK(dino(s, 1).box.x.floor() == 9);

  s.entities.spawn(make_enemy({EnemyKind::RedDino, {5, 7}}));
  start_level(s, *l);  // restarting replaces the entities
  CHECK(s == [&] { GameState f = s; f.entities = started(*l).entities; return f; }());
  CHECK(active(s) == 2);
}

void spawn_and_despawn_reuse_slots() {
  EntityPool pool;
  const Entity e = make_enemy({EnemyKind::RedDino, {1, 1}});
  CHECK(pool.spawn(e) == 0 && pool.spawn(e) == 1 && pool.spawn(e) == 2);
  pool.despawn(1);
  CHECK(!pool.slots[1].active && pool.slots[1] == Entity{});
  CHECK(pool.slots[0].active && pool.slots[2].active);
  CHECK(pool.spawn(e) == 1);

  const EntityPool before = pool;
  pool.despawn(-1);
  pool.despawn(EntityPool::kCapacity);
  CHECK(pool == before);
}

void a_full_pool_refuses_to_spawn() {
  EntityPool pool;
  const Entity e = make_enemy({EnemyKind::RedDino, {1, 1}});
  for (int i = 0; i < EntityPool::kCapacity; ++i) CHECK(pool.spawn(e) == i);
  const EntityPool full = pool;
  CHECK(pool.spawn(make_enemy({EnemyKind::RedDino, {9, 9}})) == -1);
  CHECK(pool == full);
  pool.despawn(40);
  CHECK(pool.spawn(e) == 40);
}

void walks_at_a_constant_speed() {
  GameState s = started(*room("........r.......", kFull));
  for (int i = 0; i < 60; ++i) {
    const Fixed x = dino(s).box.x;
    update(s, {});
    CHECK((x - dino(s).box.x).raw() == 2185);
  }
}

void patrols_back_and_forth_on_a_platform() {
  // Platform over columns 4..9, nothing else.
  GameState s = started(*room("......r.........", "....######......"));
  const Walk w = patrol(s, 1000);
  CHECK(w.turns >= 4);
  CHECK(w.min_x >= n(4) && w.min_x < n(4) + Fixed::from_raw(2185));
  CHECK(w.max_x + dino(s).box.w <= n(10) && w.max_x + dino(s).box.w > n(10) - Fixed::from_raw(2185));
}

void a_green_dino_patrols_like_a_red_one() {
  GameState red = started(*room("......r.........", "....######......"));
  GameState green = started(*room("......g.........", "....######......"));
  CHECK(dino(green).kind == EnemyKind::GreenDino);
  for (int i = 0; i < 1000; ++i) {
    update(red, {});
    update(green, {});
    CHECK(dino(green).box == dino(red).box && dino(green).facing == dino(red).facing);
  }
}

void one_way_platforms_have_ledges_too() {
  GameState s = started(*room("......r.........", "....------......"));
  const Walk w = patrol(s, 1000);
  CHECK(w.turns >= 4 && w.min_x >= n(4) && w.max_x + dino(s).box.w <= n(10));
}

void turns_at_walls() {
  GameState s = started(*room("...#..r...#.....", kFull));
  const Walk w = patrol(s, 1000);
  CHECK(w.turns >= 4);
  CHECK(w.min_x == n(4));
  CHECK(w.max_x + dino(s).box.w == n(10));
}

void stays_on_a_one_tile_platform() {
  GameState s = started(*room("......r.........", "......#........."));
  const Walk w = patrol(s, 200);
  CHECK(w.turns >= 4 && w.min_x >= n(6) && w.max_x + dino(s).box.w <= n(7));
}

void stands_still_with_no_room_either_way() {
  GameState s = started(*room("......r.........", "......#........."));
  s.entities.slots[0].box.x = n(6);
  s.entities.slots[0].box.w = n(1);  // exactly as wide as the platform
  const Walk w = patrol(s, 20);
  CHECK(w.min_x == w.max_x);
}

void falls_straight_down_then_patrols() {
  const auto l = room("................", kBlank);
  l->map.set(6, 12, Tile::Solid);
  l->map.set(7, 12, Tile::Solid);
  GameState s = started(*l);
  s.entities.spawn(make_enemy({EnemyKind::RedDino, {6, 3}}));
  const Fixed x = dino(s).box.x;
  int ticks = 0;
  while (!dino(s).on_ground) {
    CHECK(dino(s).box.x == x);
    update(s, {});
    CHECK(++ticks < 100);
  }
  CHECK(dino(s).box.y + dino(s).box.h == n(12));
  patrol(s, 200);
}

void returns_to_its_spawn_after_falling_out_of_the_level() {
  GameState s = started(*room("......r.........", kBlank));
  const Entity spawned = dino(s);
  bool returned = false;
  for (int i = 0; i < 100 && !returned; ++i) {
    const bool low = dino(s).box.y > spawned.box.y + n(4);
    update(s, {});
    returned = low && dino(s) == spawned;
  }
  CHECK(returned && active(s) == 1);
}

void an_enemy_without_a_spawn_despawns_after_falling() {
  GameState s = started(*room("......r.........", kBlank));
  s.enemy_spawns.count = 0;
  for (int i = 0; i < 100; ++i) update(s, {});
  CHECK(active(s) == 0);
}

void two_dinos_turn_around_when_they_meet() {
  GameState s = started(*room("#..r....r......#", kFull));
  s.entities.slots[0].facing = Facing::Right;
  int turns = 0;
  for (int i = 0; i < 1000; ++i) {
    const Facing before = dino(s).facing;
    update(s, {});
    CHECK(dino(s).box.x < dino(s, 1).box.x);  // never pass each other
    if (before == Facing::Right && dino(s).facing == Facing::Left) {
      CHECK(dino(s, 1).facing == Facing::Right);
      ++turns;
    }
  }
  CHECK(turns >= 2);
}

void turns_around_before_floor_spikes() {
  GameState s = started(*room("#..^...r...^...#", kFull));
  const Walk w = patrol(s, 600);
  CHECK(w.turns >= 2);
  CHECK(w.min_x >= n(4) && w.max_x + dino(s).box.w <= n(11));
}

void walks_out_of_spikes_it_is_already_in() {
  GameState s = started(*room("#......r.......#", kFull));
  s.map.set(7, 7, Tile::FloorSpike);  // under the dino, as after a hop onto them
  patrol(s, 60);
  CHECK(dino(s).box.x + dino(s).box.w <= n(7));
}

std::uint64_t entity_hash(const GameState& s) {
  std::uint64_t h = 0xCBF29CE484222325ull;
  for (const Entity& e : s.entities.slots) {
    for (const std::uint64_t v :
         {std::uint64_t{e.active}, std::uint64_t{e.facing == Facing::Right}, std::uint64_t{e.on_ground},
          static_cast<std::uint64_t>(e.box.x.raw()), static_cast<std::uint64_t>(e.box.y.raw()),
          static_cast<std::uint64_t>(e.vy.raw())}) {
      h = (h ^ v) * 0x100000001B3ull;
    }
  }
  return h;
}

// Pinned so a platform that diverges fails. Update it when enemy movement changes.
constexpr std::uint64_t kPatrolHash = 0x34c49ca6b880b312ull;

void replay_is_deterministic() {
  GameState s = started(*room("#..r....r..#..r.", "############..##"));
  s.player.box.x = n(-10);  // keep the player out of the patrol
  const std::vector<Input> inputs(600, Input{.right = true});
  const GameState r = replay(s, inputs);
  CHECK(r == replay(s, inputs));
  CHECK(!(r.entities == s.entities));
  CHECK(entity_hash(r) == kPatrolHash);
}

}  // namespace

int main() {
  level_spawns_become_entities();
  spawn_and_despawn_reuse_slots();
  a_full_pool_refuses_to_spawn();
  walks_at_a_constant_speed();
  patrols_back_and_forth_on_a_platform();
  a_green_dino_patrols_like_a_red_one();
  one_way_platforms_have_ledges_too();
  turns_at_walls();
  stays_on_a_one_tile_platform();
  stands_still_with_no_room_either_way();
  falls_straight_down_then_patrols();
  returns_to_its_spawn_after_falling_out_of_the_level();
  an_enemy_without_a_spawn_despawns_after_falling();
  two_dinos_turn_around_when_they_meet();
  turns_around_before_floor_spikes();
  walks_out_of_spikes_it_is_already_in();
  replay_is_deterministic();
}
