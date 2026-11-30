#include <memory>
#include <vector>

#include "check.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

Fixed center_x(const Box& b) { return b.x + Fixed::from_raw(b.w.raw() / 2); }
Fixed center_y(const Box& b) { return b.y + Fixed::from_raw(b.h.raw() / 2); }
Fixed view_mid_x(const Camera& c) { return c.x + Fixed::from_raw(kViewWidth.raw() / 2); }
Fixed view_mid_y(const Camera& c) { return c.y + Fixed::from_raw(kViewHeight.raw() / 2); }

Box box_centered_at(int x, int y) {
  const Fixed one = Fixed::from_int(1);
  const Fixed half = Fixed::from_raw(one.raw() / 2);
  return {Fixed::from_int(x) - half, Fixed::from_int(y) - half, one, one};
}

// Technical fixture: rooms_x by rooms_y empty rooms with a floor on the bottom row.
// The camera starts on the player, who stands at column x.
std::unique_ptr<GameState> level_of(int rooms_x, int rooms_y, int x, int y) {
  auto s = std::make_unique<GameState>(1);
  s->map.rooms_x = rooms_x;
  s->map.rooms_y = rooms_y;
  for (int c = 0; c < s->map.width(); ++c) s->map.set(c, s->map.height() - 1, Tile::Solid);
  s->player.box.x = Fixed::from_int(x);
  s->player.box.y = Fixed::from_int(y);
  snap_camera(s->camera, s->player.box, s->map.width(), s->map.height());
  return s;
}

// Run right with some jumps, then back left.
std::vector<Input> route() {
  std::vector<Input> inputs;
  for (int i = 0; i < 300; ++i) inputs.push_back({.right = true, .a = i % 60 < 20});
  for (int i = 0; i < 300; ++i) inputs.push_back({.left = true, .a = i % 90 < 20});
  return inputs;
}

void holds_still_inside_the_dead_zone() {
  Camera c{Fixed::from_int(10), Fixed::from_int(10)};
  const Camera before = c;
  // The view's middle is (20, 15.625).
  step_camera(c, box_centered_at(21, 17), 64, 64);
  CHECK(c == before);
  step_camera(c, box_centered_at(19, 14), 64, 64);
  CHECK(c == before);
}

void moves_just_enough_to_keep_the_target_at_the_edge() {
  Camera c{Fixed::from_int(10), Fixed::from_int(10)};
  const Box far = box_centered_at(30, 30);
  step_camera(c, far, 64, 64);
  CHECK(center_x(far) - view_mid_x(c) == kDeadZoneX);
  CHECK(center_y(far) - view_mid_y(c) == kDeadZoneY);
  const Box near = box_centered_at(15, 12);
  step_camera(c, near, 64, 64);
  CHECK(view_mid_x(c) - center_x(near) == kDeadZoneX);
  CHECK(view_mid_y(c) - center_y(near) == kDeadZoneY);
}

void follows_the_hero_on_a_replayed_run() {
  auto s = level_of(4, 1, 30, 13);
  const Camera start = s->camera;
  bool moved_right = false, moved_left = false;
  for (const Input& input : route()) {
    const Camera before = s->camera;
    update(*s, input);
    moved_right = moved_right || s->camera.x > before.x;
    moved_left = moved_left || s->camera.x < before.x;
    // Holding right never drags the view left.
    if (input.right) CHECK(s->camera.x >= before.x);
    // Inside the dead zone unless held back by a level edge.
    const Fixed dx = center_x(s->player.box) - view_mid_x(s->camera);
    const bool at_left = s->camera.x == Fixed();
    const bool at_right = s->camera.x == Fixed::from_int(s->map.width()) - kViewWidth;
    CHECK(at_left || dx >= -kDeadZoneX);
    CHECK(at_right || dx <= kDeadZoneX);
  }
  CHECK(moved_right && moved_left);
  CHECK(!(s->camera == start));
}

void hero_does_not_shift_on_screen_while_being_followed() {
  auto s = level_of(4, 1, 20, 13);
  const auto pixel = [](Fixed v) { return Fixed::from_raw(v.raw() * 16).floor(); };
  for (int i = 0; i < 40; ++i) update(*s, {.right = true});
  const int on_screen = pixel(s->player.box.x) - pixel(s->camera.x);
  for (int i = 0; i < 100; ++i) {
    update(*s, {.right = true});
    CHECK(pixel(s->player.box.x) - pixel(s->camera.x) == on_screen);
  }
}

void clamps_at_all_four_edges() {
  auto left = level_of(2, 2, 1, 29);
  for (int i = 0; i < 100; ++i) update(*left, {.left = true});
  CHECK(left->camera.x == Fixed());
  CHECK(left->camera.y == Fixed::from_int(32) - kViewHeight);  // bottom

  auto right = level_of(2, 2, 29, 0);
  CHECK(right->camera.y == Fixed());  // top
  for (int i = 0; i < 100; ++i) update(*right, {.right = true});
  CHECK(right->camera.x == Fixed::from_int(32) - kViewWidth);

  // Following upward past the top stops at the top.
  auto top = level_of(2, 2, 16, 1);
  top->camera.y = Fixed::from_int(10);
  update(*top, {});
  CHECK(top->camera.y == Fixed());
}

void centers_an_axis_smaller_than_the_view() {
  // One room is 16 tiles wide, 4 narrower than the view.
  auto narrow = level_of(1, 1, 2, 13);
  CHECK(narrow->camera.x == Fixed::from_int(-2));
  for (int i = 0; i < 100; ++i) update(*narrow, {.right = true});
  CHECK(narrow->camera.x == Fixed::from_int(-2));

  // No room grid is shorter than the view, so check that axis directly.
  Camera c;
  step_camera(c, box_centered_at(2, 2), 32, 8);
  CHECK(c.y == Fixed::from_raw((Fixed::from_int(8) - kViewHeight).raw() / 2));
  c = {};
  snap_camera(c, box_centered_at(30, 7), 32, 8);
  CHECK(c.y == Fixed::from_raw((Fixed::from_int(8) - kViewHeight).raw() / 2));
}

void level_start_puts_the_camera_on_the_hero() {
  auto level = std::make_unique<Level>();
  level->map.rooms_x = 4;
  level->map.rooms_y = 2;
  level->start = {30, 15};
  auto s = std::make_unique<GameState>(1);
  start_level(*s, *level);
  CHECK(view_mid_x(s->camera) == center_x(s->player.box));
  CHECK(view_mid_y(s->camera) == center_y(s->player.box));
}

void same_inputs_give_the_same_camera() {
  const auto s = level_of(4, 1, 30, 13);
  const auto inputs = route();
  const GameState a = replay(*s, inputs);
  const GameState b = replay(*s, inputs);
  CHECK(a.camera == b.camera);
  CHECK(a == b);
}

}  // namespace

int main() {
  holds_still_inside_the_dead_zone();
  moves_just_enough_to_keep_the_target_at_the_edge();
  follows_the_hero_on_a_replayed_run();
  hero_does_not_shift_on_screen_while_being_followed();
  clamps_at_all_four_edges();
  centers_an_axis_smaller_than_the_view();
  level_start_puts_the_camera_on_the_hero();
  same_inputs_give_the_same_camera();
}
