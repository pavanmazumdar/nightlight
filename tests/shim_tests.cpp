#include <string_view>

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

// Runs `frames` display frames at 60 Hz from time `*now`.
void run(double* now, int frames, uint8_t held) {
  for (int i = 0; i < frames; ++i) nl_advance(*now += 1.0 / 60.0, held);
}

void frames_drive_ticks_with_keys_and_touch() {
  nl_start();
  double now = 0;
  run(&now, 2, 0);
  const float x = nl_player().box.x;
  run(&now, 10, kRight);
  CHECK(nl_player().box.x > x);
  nl_touch_began(1, 600, 300, 800);
  nl_touch_moved(1, 600, 250);
  run(&now, 2, 0);
  CHECK(!nl_player().on_ground);
}

void pause_holds_until_a_fresh_press_which_does_nothing_else() {
  nl_start();
  double now = 0;
  run(&now, 30, 0);
  nl_pause();
  const float x = nl_player().box.x;
  run(&now, 30, 0);
  CHECK(nl_player().box.x == x);
  run(&now, 30, kRight);  // wakes, and is ignored while still held
  CHECK(nl_player().box.x == x);
  run(&now, 1, 0);
  run(&now, 10, kRight);
  CHECK(nl_player().box.x > x);

  nl_pause();
  nl_touch_began(1, 100, 200, 800);  // wakes only
  CHECK(!nl_mover().active);
  nl_touch_began(2, 100, 200, 800);
  CHECK(nl_mover().active);
}

void art_is_resolved_original_first() {
  char path[1024];
  CHECK(nl_resolve_art(ART_ROOT, "world1_hero_idle_01.png", path, sizeof path));
  CHECK(std::string_view(path).ends_with("/original/world1_hero_idle_01.png"));
  CHECK(nl_resolve_art(ART_ROOT, "world1_hero_jump_01.png", path, sizeof path));
  CHECK(std::string_view(path).ends_with("/ai/world1_hero_jump_01.png"));
  CHECK(!nl_resolve_art(ART_ROOT, "nothing.png", path, sizeof path));
}

}  // namespace

int main() {
  frames_drive_ticks_with_keys_and_touch();
  pause_holds_until_a_fresh_press_which_does_nothing_else();
  art_is_resolved_original_first();
  starts_on_the_test_level();
  input_bits_move_and_jump();
  the_test_level_can_be_finished();
  restarting_resets_the_game();
}
