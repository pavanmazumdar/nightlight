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

struct Run {
  Input input;
  int ticks;
};

// Recorded run of rooms 1-3 that takes every coin and ends at the exit. Re-record it when the
// layout or movement changes.
constexpr Run kLevel1Run[] = {
    {kLeft, 10}, {kJumpLeft, 1}, {kLeft, 44}, {kRight, 29}, {kJumpRight, 1}, {kRight, 42},
    {kLeft, 32}, {kJumpLeft, 1}, {kLeft, 57}, {kRight, 44}, {kJumpRight, 1}, {kRight, 146},
    {kLeft, 83}, {kRight, 123}, {kJumpRight, 1}, {kRight, 35}, {{}, 98}, {kRight, 18},
    {kJumpRight, 1}, {kRight, 45}, {kJumpRight, 1}, {kRight, 37},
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
  for (const EnemySpawn& dino : level->enemies.view()) {
    CHECK(dino.kind == EnemyKind::GreenDino);
    CHECK(dino.pos.x >= TileMap::kRoomSize);  // none in room 1
  }
}

void the_recorded_run_takes_every_coin_and_completes_the_level() {
  const GameState start = level_1_start();
  const GameState end = replay(start, level_1_log());
  CHECK(end.goals.complete);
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
  CHECK(replay(without_dino_of_room(1), level_1_log()).goals.complete);
}

void room_3_cannot_be_finished_without_its_dino() {
  CHECK(!replay(without_dino_of_room(2), level_1_log()).goals.complete);
}

}  // namespace

int main() {
  level_1_loads_with_coins_checkpoints_and_dinos_only_after_room_1();
  the_recorded_run_takes_every_coin_and_completes_the_level();
  room_2_does_not_need_its_dino();
  room_3_cannot_be_finished_without_its_dino();
}
