#include <cstdint>
#include <memory>
#include <vector>

#include "check.hpp"
#include "levels/level_1.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr Input kLeft{.left = true};
constexpr Input kRight{.right = true};
constexpr Input kJumpLeft{.left = true, .a = true};
constexpr Input kJumpRight{.right = true, .a = true};

constexpr int kRoom3RightEdge = 3 * TileMap::kRoomSize;  // in tiles; the seam to room 4

struct Run {
  Input input;
  int ticks;
};

// Recorded run of rooms 1-3 that takes every coin and piece and ends at the right edge, past the
// seam to room 4. Re-record it when the layout or movement changes.
constexpr Run kLevel1Run[] = {
    {kLeft, 10}, {kJumpLeft, 1}, {kLeft, 44}, {kRight, 29}, {kJumpRight, 1}, {kRight, 42},
    {kLeft, 32}, {kJumpLeft, 1}, {kLeft, 57}, {kRight, 44}, {kJumpRight, 1}, {kRight, 146},
    {kLeft, 83}, {kRight, 123}, {kJumpRight, 1}, {kRight, 35}, {{}, 98}, {kRight, 18},
    {kJumpRight, 1}, {kRight, 45}, {kJumpRight, 1}, {kRight, 77},
};

std::unique_ptr<Level> level_1() {
  auto level = std::make_unique<Level>();  // too big for the stack
  CHECK(load_level(kLevel1, *level) == LevelError::None);
  return level;
}

std::vector<Input> level_1_log() {
  std::vector<Input> log;
  for (const Run& run : kLevel1Run) log.insert(log.end(), static_cast<std::size_t>(run.ticks), run.input);
  return log;
}

GameState level_1_start() {
  GameState state(1);
  start_level(state, *level_1());
  return state;
}

void level_1_loads_with_coins_checkpoints_and_dinos_only_after_room_1() {
  const auto level = level_1();
  CHECK(level->coins.count == 18);
  CHECK(level->checkpoints.count == 2);
  CHECK(level->enemies.count == 2);
  CHECK(level->pieces.count == 2);
  CHECK(level->pieces.items[0].x < TileMap::kRoomSize);       // room 1
  CHECK(level->pieces.items[1].x >= 2 * TileMap::kRoomSize);  // room 3
  CHECK(!level->exit);
  for (const EnemySpawn& dino : level->enemies.view()) {
    CHECK(dino.kind == EnemyKind::GreenDino);
    CHECK(dino.pos.x >= TileMap::kRoomSize);  // none in room 1
  }
}

bool at_the_seam(const GameState& s) {
  return s.player.box.x + s.player.box.w >= Fixed::from_int(kRoom3RightEdge);
}

void the_recorded_run_takes_every_coin_and_piece_and_reaches_the_seam() {
  const GameState start = level_1_start();
  const GameState end = replay(start, level_1_log());
  CHECK(at_the_seam(end));
  CHECK(end.goals.pieces_held == 2);
  CHECK(end.goals.collected_count == 18);
  CHECK(end.checkpoints.last == 1);
  CHECK(end.health.points == start.health.points);
}

// Takes out the dino of one room: `room` is 1 for room 2, 2 for room 3.
GameState without_dino_of_room(int room) {
  GameState state = level_1_start();
  int removed = 0;
  for (int i = 0; i < EntityPool::kCapacity; ++i) {
    const Entity& e = state.entities.slots[static_cast<std::size_t>(i)];
    if (e.active && e.box.x.floor() / TileMap::kRoomSize == room) {
      state.entities.despawn(i);
      ++removed;
    }
  }
  CHECK(removed == 1);
  return state;
}

void room_2_does_not_need_its_dino() {
  const GameState end = replay(without_dino_of_room(1), level_1_log());
  CHECK(at_the_seam(end));
  CHECK(end.goals.pieces_held == 2);
}

void room_3_cannot_be_crossed_without_its_dino() {
  const GameState end = replay(without_dino_of_room(2), level_1_log());
  CHECK(!at_the_seam(end));
  CHECK(end.goals.pieces_held == 1);
}

// How far a straight-up jump rises from standing in column `col` of `row` (room 1), in raw Fixed.
std::int32_t straight_up_rise(int col, int row) {
  GameState state = level_1_start();
  Box& box = state.player.box;
  box.x = Fixed::from_raw(col * 65536 + 8192);
  box.y = Fixed::from_raw((row + 1) * 65536 - box.h.raw());
  for (int i = 0; i < 5; ++i) update(state, {});
  const std::int32_t floor_y = box.y.raw();
  std::int32_t top = floor_y;
  update(state, {.a = true});
  for (int i = 0; i < 90; ++i) {
    update(state, {});
    if (box.y.raw() < top) top = box.y.raw();
  }
  return floor_y - top;
}

// The takeoffs of the three climbs in room 1 have room for a full jump (3.2 tiles).
// The opening is the four rows above the floor on top of room 3's wall, and nothing higher.
void room_3_opens_on_the_right_at_the_top_of_the_wall() {
  const auto level = level_1();
  const int edge = kRoom3RightEdge - 1;
  for (int row = 0; row < TileMap::kRoomSize; ++row) {
    CHECK((level->map.at(edge, row) == Tile::Empty) == (row >= 4 && row <= 8));
  }
}

void room_1_climbs_have_headroom_for_a_straight_up_jump() {
  constexpr std::int32_t kFullJump = 3 * 65536 + 13107;
  for (int col = 7; col <= 11; ++col) CHECK(straight_up_rise(col, 13) >= kFullJump);  // bottom pocket
  CHECK(straight_up_rise(6, 10) >= kFullJump);                                         // rest ledge
  for (int col = 9; col <= 11; ++col) CHECK(straight_up_rise(col, 7) >= kFullJump);   // upper ledge
}

}  // namespace

int main() {
  level_1_loads_with_coins_checkpoints_and_dinos_only_after_room_1();
  the_recorded_run_takes_every_coin_and_piece_and_reaches_the_seam();
  room_2_does_not_need_its_dino();
  room_3_cannot_be_crossed_without_its_dino();
  room_3_opens_on_the_right_at_the_top_of_the_wall();
  room_1_climbs_have_headroom_for_a_straight_up_jump();
}
