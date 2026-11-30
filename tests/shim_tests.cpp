#include "check.hpp"
#include "nl_shim.h"

namespace {

constexpr uint8_t kRight = 1 << 3, kA = 1 << 4;

void starts_on_the_test_level() {
  nl_start();
  CHECK(nl_width() == 48 && nl_height() == 16);
  CHECK(nl_tile(0, 13) == NLTileSolid && nl_tile(7, 10) == NLTileOneWay && nl_tile(0, 0) == NLTileEmpty);
  CHECK(nl_coin_count() == 9 && !nl_coin(0).collected);
  CHECK(nl_checkpoint_count() == 1);
  CHECK(nl_enemy(0).active && nl_enemy(1).active && !nl_enemy(2).active);
  CHECK(nl_camera().w == 20.0f && nl_camera().h == 11.25f);
  CHECK(!nl_complete());
}

void input_bits_move_and_jump() {
  nl_start();
  nl_step(0);
  const NLRect start = nl_player().box;
  for (int i = 0; i < 10; ++i) nl_step(kRight);
  CHECK(nl_player().box.x > start.x && nl_player().vx > 0);
  nl_step(kA);
  CHECK(nl_player().vy < 0 && !nl_player().on_ground);
  CHECK(nl_player().pose == NLPoseJump && nl_player().facing_right);
  nl_set_calm_animation(false);
  CHECK(nl_frame(NLLoopHeroRun, 6) == 2);  // 12 ticks in at 12 fps
  nl_set_calm_animation(true);
  CHECK(nl_frame(NLLoopHeroRun, 6) == 2);  // and at 10 fps
  nl_set_calm_animation(false);
}

void the_test_level_can_be_finished() {
  nl_start();
  for (int i = 0; i < 3000 && !nl_complete(); ++i) nl_step(i % 40 < 20 ? kRight | kA : kRight);
  CHECK(nl_complete());
}

void restarting_resets_the_game() {
  nl_start();
  CHECK(!nl_complete() && !nl_coin(0).collected);
}

}  // namespace

int main() {
  starts_on_the_test_level();
  input_bits_move_and_jump();
  the_test_level_can_be_finished();
  restarting_resets_the_game();
}
