#include "enemies.hpp"

namespace nightlight {

namespace {

// 12x12 px at 16 px per tile.
constexpr Fixed kSmallDinoSize = Fixed::from_raw(49152);
constexpr Fixed kSmallDinoSpeed = Fixed::from_raw(2185);  // 2 tiles/s at 60 ticks/s

// True if a step of `dx` would leave the leading edge over a tile that gives no support.
bool at_ledge(const TileMap& map, const Box& b, Fixed dx) {
  const int col = dx > Fixed() ? (b.x + b.w + dx).ceil() - 1 : (b.x + dx).floor();
  return !supports(map.at(col, (b.y + b.h).floor()));
}

// True if a step of `dx` would take the leading edge into a new cell holding floor spikes.
bool at_spikes(const TileMap& map, const Box& b, Fixed dx) {
  const auto leading = [&b, dx](Fixed x) { return dx > Fixed() ? (x + b.w).ceil() - 1 : x.floor(); };
  const int col = leading(b.x + dx);
  return col != leading(b.x) && map.at(col, (b.y + b.h).floor() - 1) == Tile::FloorSpike;
}

void turn(Entity& e) { e.facing = e.facing == Facing::Left ? Facing::Right : Facing::Left; }

// Walk one step, turning first at a ledge or floor spikes and afterwards on hitting a wall.
void patrol(Entity& e, const TileMap& map) {
  const auto step = [&e] { return e.facing == Facing::Right ? kSmallDinoSpeed : -kSmallDinoSpeed; };
  const auto barred = [&] { return at_ledge(map, e.box, step()) || at_spikes(map, e.box, step()); };
  if (barred()) {
    turn(e);
    if (barred()) return;  // no room either way
  }
  const auto r = move_and_collide(map, e.box, step(), Fixed());
  e.box = r.box;
  if (r.hits.left || r.hits.right) turn(e);
}

void step_small_dino(Entity& e, const MovementConfig& cfg, const TileMap& map) {
  e.vy = e.vy + cfg.gravity;
  if (e.vy > cfg.max_fall) e.vy = cfg.max_fall;
  const Fixed dx = e.drift > 0 ? e.vx : Fixed();  // sideways only while hopping off the player
  if (e.drift > 0) --e.drift;
  const auto r = move_and_collide(map, e.box, dx, e.vy);
  e.box = r.box;
  e.on_ground = r.hits.down;
  if (r.hits.up || r.hits.down) e.vy = Fixed();
  if (!e.on_ground) return;  // falls straight down
  e.drift = 0;
  if (e.stunned > 0) {
    --e.stunned;
    return;
  }
  patrol(e, map);
}

// Airborne enemies hopping off the player are passed through.
bool solid_to_others(const Entity& e) {
  return e.active && (!e.bouncing || e.on_ground);
}

// Overlapping enemies face away from each other. Facing is set, not toggled, so a pair
// that is still overlapping next tick keeps separating.
void turn_apart(EntityPool& pool) {
  for (std::size_t i = 0; i < pool.slots.size(); ++i) {
    Entity& a = pool.slots[i];
    if (!solid_to_others(a)) continue;
    for (std::size_t j = i + 1; j < pool.slots.size(); ++j) {
      Entity& b = pool.slots[j];
      if (!solid_to_others(b) || !overlaps(a.box, b.box)) continue;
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

void step_enemies(EntityPool& pool, const SpawnList<EnemySpawn, Level::kMaxEnemies>& spawns,
                  const MovementConfig& cfg, const TileMap& map) noexcept {
  for (int i = 0; i < EntityPool::kCapacity; ++i) {
    Entity& e = pool.slots[static_cast<std::size_t>(i)];
    if (!e.active) continue;
    step_small_dino(e, cfg, map);
    if (e.box.y < Fixed::from_int(map.height())) continue;
    if (i < spawns.count) {
      e = make_enemy(spawns.items[static_cast<std::size_t>(i)]);
      e.active = true;
    } else {
      pool.despawn(i);
    }
  }
  turn_apart(pool);
}

}  // namespace nightlight
