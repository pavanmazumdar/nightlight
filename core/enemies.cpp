#include "enemies.hpp"

namespace nightlight {

namespace {

// 12x12 px at 16 px per tile.
constexpr Fixed kSmallDinoSize = Fixed::from_raw(49152);
constexpr Fixed kSmallDinoSpeed = Fixed::from_raw(2185);  // 2 tiles/s at 60 ticks/s

// True if a step of `dx` would leave the leading edge over an empty tile.
bool at_ledge(const TileMap& map, const Box& b, Fixed dx) {
  const int col = dx > Fixed() ? (b.x + b.w + dx).ceil() - 1 : (b.x + dx).floor();
  return map.at(col, (b.y + b.h).floor()) == Tile::Empty;
}

void turn(Entity& e) { e.facing = e.facing == Facing::Left ? Facing::Right : Facing::Left; }

// Walk one step, turning first at a ledge and afterwards on hitting a wall.
void patrol(Entity& e, const TileMap& map) {
  const auto step = [&e] { return e.facing == Facing::Right ? kSmallDinoSpeed : -kSmallDinoSpeed; };
  if (at_ledge(map, e.box, step())) {
    turn(e);
    if (at_ledge(map, e.box, step())) return;  // no room either way
  }
  const auto r = move_and_collide(map, e.box, step(), Fixed());
  e.box = r.box;
  if (r.hits.left || r.hits.right) turn(e);
}

void step_small_dino(Entity& e, const MovementConfig& cfg, const TileMap& map) {
  e.vy = e.vy + cfg.gravity;
  if (e.vy > cfg.max_fall) e.vy = cfg.max_fall;
  const auto r = move_and_collide(map, e.box, Fixed(), e.vy);
  e.box = r.box;
  e.on_ground = r.hits.down;
  if (!e.on_ground) return;  // falls straight down
  e.vy = Fixed();
  patrol(e, map);
}

bool overlap(const Box& a, const Box& b) {
  return a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
}

// Overlapping enemies face away from each other. Facing is set, not toggled, so a pair
// that is still overlapping next tick keeps separating.
void turn_apart(EntityPool& pool) {
  for (std::size_t i = 0; i < pool.slots.size(); ++i) {
    Entity& a = pool.slots[i];
    if (!a.active) continue;
    for (std::size_t j = i + 1; j < pool.slots.size(); ++j) {
      Entity& b = pool.slots[j];
      if (!b.active || !overlap(a.box, b.box)) continue;
      const bool a_is_left = a.box.x <= b.box.x;
      a.facing = a_is_left ? Facing::Left : Facing::Right;
      b.facing = a_is_left ? Facing::Right : Facing::Left;
    }
  }
}

}  // namespace

Entity make_enemy(const EnemySpawn& spawn) noexcept {
  Entity e;
  e.kind = spawn.kind;
  e.box.w = kSmallDinoSize;
  e.box.h = kSmallDinoSize;
  const Fixed margin = Fixed::from_raw((Fixed::from_int(1) - e.box.w).raw() / 2);
  e.box.x = Fixed::from_int(spawn.pos.x) + margin;
  e.box.y = Fixed::from_int(spawn.pos.y + 1) - e.box.h;
  return e;
}

void step_enemies(EntityPool& pool, const MovementConfig& cfg, const TileMap& map) noexcept {
  for (int i = 0; i < EntityPool::kCapacity; ++i) {
    Entity& e = pool.slots[static_cast<std::size_t>(i)];
    if (!e.active) continue;
    step_small_dino(e, cfg, map);
    if (e.box.y >= Fixed::from_int(map.height())) pool.despawn(i);
  }
  turn_apart(pool);
}

}  // namespace nightlight
