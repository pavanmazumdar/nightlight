#include <array>
#include <cstdint>
#include <vector>

#include "check.hpp"
#include "replay.hpp"

using namespace nightlight;

namespace {

constexpr int kOne = 65536;
constexpr int kFloorRow = 10;
constexpr Fixed kStandingY = Fixed::from_raw(kFloorRow * kOne) - Player{}.box.h;  // floor top minus box height

// Floor on row 10 for columns [0, floor_end); player standing on it at x = 3.
GameState standing(int floor_end = TileMap::kRoomSize) {
  GameState s(1);
  for (int x = 0; x < floor_end; ++x) s.map.set(x, kFloorRow, Tile::Solid);
  s.player.box.x = Fixed::from_int(3);
  s.player.box.y = kStandingY;
  s.player.on_ground = true;
  s.player.coyote = s.movement.coyote_ticks;
  return s;
}

std::vector<Input> repeat(Input in, int n) { return std::vector<Input>(static_cast<std::size_t>(n), in); }

void append(std::vector<Input>& v, Input in, int n) {
  for (int i = 0; i < n; ++i) v.push_back(in);
}

void run_reaches_top_speed_in_four_ticks() {
  const GameState s = standing();
  const auto three = replay(s, repeat({.right = true}, 3));
  const auto four = replay(s, repeat({.right = true}, 4));
  CHECK(three.player.vx > Fixed() && three.player.vx < s.movement.max_speed);
  CHECK(four.player.vx == s.movement.max_speed);
  CHECK(replay(s, repeat({.right = true}, 30)).player.vx == s.movement.max_speed);
}

void run_stops_and_turns_quickly() {
  const GameState s = standing();
  auto run = repeat({.right = true}, 10);
  auto stop = run;
  append(stop, {}, 2);
  CHECK(replay(s, stop).player.vx == Fixed());
  auto turn = run;
  append(turn, {.left = true}, 3);
  CHECK(replay(s, turn).player.vx < Fixed());
}

void air_control_is_weaker_than_ground_control() {
  GameState air = standing();
  air.player.box.y = Fixed::from_int(2);
  air.player.on_ground = false;
  air.player.coyote = 0;
  const auto a = replay(air, repeat({.right = true}, 1));
  const auto g = replay(standing(), repeat({.right = true}, 1));
  CHECK(a.player.vx > Fixed() && a.player.vx < g.player.vx);
}

// Height risen above the standing position by the highest point of the replay.
int peak_rise_raw(const std::vector<Input>& inputs) {
  const GameState s = standing();
  int best = 0;
  for (std::size_t n = 1; n <= inputs.size(); ++n) {
    const auto r = replay(s, std::span<const Input>(inputs).first(n));
    const int rise = (s.player.box.y - r.player.box.y).raw();
    if (rise > best) best = rise;
  }
  return best;
}

void jump_height_depends_on_press_length() {
  auto tap = repeat({.a = true}, 1);
  append(tap, {}, 40);
  auto hold = repeat({.a = true}, 40);
  const int short_rise = peak_rise_raw(tap);
  const int long_rise = peak_rise_raw(hold);
  CHECK(short_rise > kOne / 2 && short_rise < 3 * kOne / 2);
  CHECK(long_rise > 3 * kOne && long_rise < 7 * kOne / 2);
  CHECK(long_rise > 2 * short_rise);
}

void no_double_jump() {
  auto in = repeat({.a = true}, 1);
  append(in, {}, 3);
  in.push_back({.a = true});
  const auto r = replay(standing(), in);
  const auto once = replay(standing(), std::vector<Input>(in.begin(), in.begin() + 4));
  CHECK(r.player.vy > once.player.vy);
}

void jump_returns_to_the_floor() {
  auto hold = repeat({.a = true}, 60);
  const auto r = replay(standing(), hold);
  CHECK(r.player.on_ground);
  CHECK(r.player.box.y == kStandingY);
}

// Walks right off the end of a floor 6 columns wide; returns inputs up to the first airborne tick.
std::vector<Input> walk_off_edge(const GameState& s) {
  std::vector<Input> in;
  for (int i = 0; i < 60; ++i) {
    in.push_back({.right = true});
    const auto r = replay(s, in);
    if (!r.player.on_ground && r.player.vy > Fixed()) return in;
  }
  CHECK(false);
  return in;
}

bool jumps_after(const GameState& s, std::vector<Input> in, int idle_ticks) {
  append(in, {.right = true}, idle_ticks);
  in.push_back({.right = true, .a = true});
  return replay(s, in).player.vy < Fixed();
}

void coyote_time_allows_a_jump_just_after_leaving_the_edge() {
  const GameState s = standing(6);
  const auto off = walk_off_edge(s);
  const int n = s.movement.coyote_ticks;
  CHECK(jumps_after(s, off, 0));
  CHECK(jumps_after(s, off, n - 1));
  CHECK(!jumps_after(s, off, n));
}

void jump_buffer_fires_a_jump_pressed_just_before_landing() {
  GameState s = standing();
  s.player.box.y = Fixed::from_int(4);
  s.player.on_ground = false;
  s.player.coyote = 0;
  std::size_t landing = 0;
  for (std::size_t n = 1; n < 60 && landing == 0; ++n) {
    if (replay(s, repeat({}, static_cast<int>(n))).player.on_ground) landing = n;
  }
  CHECK(landing > 10);
  const int buf = s.movement.buffer_ticks;
  // Press at input index landing - buf + 1 (still buffered) versus landing - buf (too early).
  for (const int early : {buf - 1, buf}) {
    auto in = repeat({}, static_cast<int>(landing) - early);
    in.push_back({.a = true});
    append(in, {}, early + 2);  // run past the landing tick
    const auto r = replay(s, in);
    CHECK((r.player.vy < Fixed()) == (early == buf - 1));
  }
}

void movement_is_deterministic() {
  std::vector<Input> in;
  append(in, {.right = true}, 5);
  append(in, {.right = true, .a = true}, 12);
  append(in, {.left = true}, 20);
  CHECK(replay(standing(), in) == replay(standing(), in));
}

void walls_stop_the_player() {
  GameState s = standing();
  s.map.set(8, kFloorRow - 1, Tile::Solid);
  const auto r = replay(s, repeat({.right = true}, 60));
  CHECK(r.player.vx == Fixed());
  CHECK(r.player.box.x + r.player.box.w == Fixed::from_int(8));
}

// A ceiling over columns 6 and up leaves a gap of `gap_rows` tiles above the floor.
GameState with_gap(int gap_rows) {
  GameState s = standing();
  for (int x = 6; x < TileMap::kRoomSize; ++x) s.map.set(x, kFloorRow - gap_rows - 1, Tile::Solid);
  return s;
}

void player_fits_a_two_tile_gap_but_not_a_one_tile_gap() {
  const auto blocked = replay(with_gap(1), repeat({.right = true}, 60));
  CHECK(blocked.player.box.x + blocked.player.box.w == Fixed::from_int(6));
  const auto through = replay(with_gap(2), repeat({.right = true}, 60));
  CHECK(through.player.box.x > Fixed::from_int(6));
}

void player_box_is_12_by_26_px() {
  const Player p;
  CHECK(p.box.w.raw() == 12 * kOne / 16);
  CHECK(p.box.h.raw() == 26 * kOne / 16);
}

void default_player_lands_on_the_floor() {
  GameState s(1);
  for (int x = 0; x < TileMap::kRoomSize; ++x) s.map.set(x, kFloorRow, Tile::Solid);
  const auto r = replay(s, repeat({}, 60));
  CHECK(r.player.on_ground);
  CHECK(r.player.box.y == kStandingY);
}

}  // namespace

int main() {
  run_reaches_top_speed_in_four_ticks();
  run_stops_and_turns_quickly();
  air_control_is_weaker_than_ground_control();
  jump_height_depends_on_press_length();
  no_double_jump();
  jump_returns_to_the_floor();
  coyote_time_allows_a_jump_just_after_leaving_the_edge();
  jump_buffer_fires_a_jump_pressed_just_before_landing();
  movement_is_deterministic();
  walls_stop_the_player();
  player_fits_a_two_tile_gap_but_not_a_one_tile_gap();
  player_box_is_12_by_26_px();
  default_player_lands_on_the_floor();
}
