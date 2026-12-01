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

// Recorded climb of room 1 that takes every coin. Re-record when the layout or movement changes.
constexpr Run kRoom1Climb[] = {
    {kLeft, 30},  {kJumpLeft, 1},  {kLeft, 56},                                 // up to the first ledge
    {kRight, 44}, {kJumpRight, 1}, {kRight, 47},                                // its coins, up right
    {kLeft, 37},  {kJumpLeft, 1},  {kLeft, 57},                                 // coins, up left
    {kRight, 44}, {kJumpRight, 1}, {kRight, 27},                                // coins, up to the exit
};

std::unique_ptr<Level> level_1() {
  auto level = std::make_unique<Level>();  // too big for the stack
  CHECK(load_level(kLevel1, *level) == LevelError::None);
  return level;
}

void level_1_loads() {
  const auto level = level_1();
  CHECK(level->enemies.count == 0);
  CHECK(level->checkpoints.count == 0);
  CHECK(level->coins.count == 9);
}

void the_recorded_climb_completes_the_level_with_every_coin() {
  std::vector<Input> log;
  for (const Run& run : kRoom1Climb) log.insert(log.end(), static_cast<std::size_t>(run.ticks), run.input);

  GameState start(1);
  start_level(start, *level_1());
  const GameState end = replay(start, log);
  CHECK(end.goals.complete);
  CHECK(end.goals.collected_count == 9);
  CHECK(end.health.points == start.health.points);
}

}  // namespace

int main() {
  level_1_loads();
  the_recorded_climb_completes_the_level_with_every_coin();
}
