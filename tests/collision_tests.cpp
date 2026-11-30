#include <cstdint>

#include "check.hpp"
#include "collision.hpp"

using namespace nightlight;

namespace {

constexpr Fixed n(int v) { return Fixed::from_int(v); }
constexpr Fixed half = Fixed::from_raw(1 << 15);

// Room with a solid floor along row 10.
TileMap floor_room() {
  TileMap m;
  for (int x = 0; x < TileMap::kRoomSize; ++x) m.set(x, 10, Tile::Solid);
  return m;
}

void fixed_rounds_toward_negative_infinity() {
  CHECK((-half).floor() == -1);
  CHECK((-half).ceil() == 0);
  CHECK(half.floor() == 0);
  CHECK(half.ceil() == 1);
  CHECK(n(3).floor() == 3 && n(3).ceil() == 3);
}

void fixed_wraps_instead_of_overflowing() {
  constexpr Fixed max = Fixed::from_raw(INT32_MAX);
  constexpr Fixed min = Fixed::from_raw(INT32_MIN);
  CHECK(max.ceil() == 32768);
  CHECK((max + Fixed::from_raw(1)) == min);
  CHECK((min - Fixed::from_raw(1)) == max);
  CHECK(-min == min);
  CHECK(n(32768) == min);
}

void lands_on_floor() {
  const auto r = move_and_collide(floor_room(), {n(2), n(5) + half, n(1), n(1)}, n(0), n(8));
  CHECK(r.box.y == n(9));
  CHECK(r.hits.down);
  CHECK(!r.hits.up && !r.hits.left && !r.hits.right);
}

void free_move_has_no_hits() {
  const auto r = move_and_collide(floor_room(), {n(2), n(2), n(1), n(1)}, half, half);
  CHECK(r.box.x == n(2) + half && r.box.y == n(2) + half);
  CHECK(!r.hits.up && !r.hits.down && !r.hits.left && !r.hits.right);
}

void stopped_by_wall_on_both_sides() {
  TileMap m = floor_room();
  m.set(6, 9, Tile::Solid);
  m.set(1, 9, Tile::Solid);
  const auto right = move_and_collide(m, {n(2), n(9), n(1), n(1)}, n(10), n(0));
  CHECK(right.box.x == n(5) && right.hits.right);
  const auto left = move_and_collide(m, {n(4), n(9), n(1), n(1)}, -n(10), n(0));
  CHECK(left.box.x == n(2) && left.hits.left);
}

void hits_ceiling() {
  TileMap m = floor_room();
  for (int x = 0; x < TileMap::kRoomSize; ++x) m.set(x, 3, Tile::Solid);
  const auto r = move_and_collide(m, {n(2), n(6), n(1), n(1)}, n(0), -n(9));
  CHECK(r.box.y == n(4) && r.hits.up);
}

void one_way_platform_passes_up_and_lands_from_above() {
  TileMap m;
  m.set(4, 6, Tile::OneWay);
  const auto up = move_and_collide(m, {n(4), n(8), n(1), n(1)}, n(0), -n(4));
  CHECK(up.box.y == n(4) && !up.hits.up);
  const auto down = move_and_collide(m, {n(4), n(2), n(1), n(1)}, n(0), n(8));
  CHECK(down.box.y == n(5) && down.hits.down);
}

void one_way_platform_does_not_block_sideways_or_from_inside() {
  TileMap m;
  m.set(4, 6, Tile::OneWay);
  const auto side = move_and_collide(m, {n(1), n(6), n(1), n(1)}, n(6), n(0));
  CHECK(side.box.x == n(7) && !side.hits.right);
  const auto inside = move_and_collide(m, {n(4), n(6) + half, n(1), n(1)}, n(0), n(1));
  CHECK(inside.box.y == n(7) + half && !inside.hits.down);
}

void flush_against_wall_stays_put() {
  TileMap m;
  m.set(6, 5, Tile::Solid);
  const auto still = move_and_collide(m, {n(5), n(5), n(1), n(1)}, n(0), n(0));
  CHECK(still.box.x == n(5) && !still.hits.right);
  const auto push = move_and_collide(m, {n(5), n(5), n(1), n(1)}, half, n(0));
  CHECK(push.box.x == n(5) && push.hits.right);
}

void one_way_landing_with_fractional_positions() {
  TileMap m;
  m.set(4, 6, Tile::OneWay);
  const auto r = move_and_collide(m, {n(3) + half, n(2) + half, n(1), n(1)}, n(0), n(8));
  CHECK(r.box.y == n(5) && r.hits.down);
}

void box_starting_inside_a_tile_moves_freely() {
  TileMap m;
  m.set(4, 5, Tile::Solid);
  const auto r = move_and_collide(m, {n(4), n(5), n(1), n(1)}, n(0), n(0));
  CHECK(r.box.x == n(4) && !r.hits.left && !r.hits.right);
  const auto out = move_and_collide(m, {n(4), n(5), n(1), n(1)}, n(3), n(0));
  CHECK(out.box.x == n(7) && !out.hits.right);
}

void fast_box_does_not_tunnel() {
  TileMap m;
  m.set(8, 5, Tile::Solid);
  const auto r = move_and_collide(m, {n(1), n(5), n(1), n(1)}, n(14), n(0));
  CHECK(r.box.x == n(7) && r.hits.right);
  m.set(5, 8, Tile::Solid);
  const auto d = move_and_collide(m, {n(5), n(1), n(1), n(1)}, n(0), n(14));
  CHECK(d.box.y == n(7) && d.hits.down);
}

void room_edges_are_solid() {
  const TileMap m;
  CHECK(move_and_collide(m, {n(5), n(5), n(1), n(1)}, n(100), n(0)).box.x == n(15));
  CHECK(move_and_collide(m, {n(5), n(5), n(1), n(1)}, -n(100), n(0)).box.x == n(0));
  CHECK(move_and_collide(m, {n(5), n(5), n(1), n(1)}, n(0), -n(100)).box.y == n(0));
}

void same_inputs_give_same_result() {
  const TileMap m = floor_room();
  const Box b{n(2), n(5) + half, n(1), n(1)};
  const auto a = move_and_collide(m, b, half, n(8));
  const auto c = move_and_collide(m, b, half, n(8));
  CHECK(a.box.x == c.box.x && a.box.y == c.box.y);
}

}  // namespace

int main() {
  fixed_rounds_toward_negative_infinity();
  fixed_wraps_instead_of_overflowing();
  lands_on_floor();
  free_move_has_no_hits();
  stopped_by_wall_on_both_sides();
  hits_ceiling();
  one_way_platform_passes_up_and_lands_from_above();
  one_way_platform_does_not_block_sideways_or_from_inside();
  flush_against_wall_stays_put();
  one_way_landing_with_fractional_positions();
  box_starting_inside_a_tile_moves_freely();
  fast_box_does_not_tunnel();
  room_edges_are_solid();
  same_inputs_give_same_result();
}
