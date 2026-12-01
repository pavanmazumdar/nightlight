#include "player.hpp"

namespace nightlight {

namespace {

constexpr Fixed approach(Fixed v, Fixed target, Fixed step) {
  if (v < target) return (target - v) < step ? target : v + step;
  if (v > target) return (v - target) < step ? target : v - step;
  return v;
}

}  // namespace

Player make_player(TilePos cell) noexcept {
  Player p;
  const Fixed margin = Fixed::from_raw((Fixed::from_int(1) - p.box.w).raw() / 2);
  p.box.x = Fixed::from_int(cell.x) + margin;
  p.box.y = Fixed::from_int(cell.y + 1) - p.box.h;
  return p;
}

void step_player(Player& p, const MovementConfig& cfg, const TileMap& map, const Input& previous,
                 const Input& input) noexcept {
  const Fixed zero;
  const bool was_on_ground = p.on_ground;

  if (p.press_age < Player::kNoPress) ++p.press_age;
  if (input.a && !previous.a) {
    p.press_age = 0;
    p.buffer = cfg.buffer_ticks;
  }
  bool jumped = false;
  if (p.buffer > 0 && p.coyote > 0) {
    jumped = true;
    p.vy = -cfg.jump_speed;
    p.buffer = 0;
    p.coyote = 0;
    p.on_ground = false;
  }

  const int dir = (input.right ? 1 : 0) - (input.left ? 1 : 0);
  const Fixed target = dir > 0 ? cfg.max_speed : dir < 0 ? -cfg.max_speed : zero;
  const bool speeding_up = (dir > 0 && p.vx >= zero) || (dir < 0 && p.vx <= zero);
  const Fixed step = !p.on_ground ? cfg.air_accel : speeding_up ? cfg.accel : cfg.friction;
  p.vx = approach(p.vx, target, step);

  p.vy = p.vy + cfg.gravity;
  if (p.vy > cfg.max_fall) p.vy = cfg.max_fall;

  const auto r = move_and_collide(map, p.box, p.vx, p.vy);
  p.box = r.box;
  if (r.hits.left || r.hits.right) p.vx = zero;
  if (r.hits.up || r.hits.down) p.vy = zero;
  p.on_ground = r.hits.down;

  if (p.buffer > 0) --p.buffer;
  if (p.on_ground || (was_on_ground && !jumped)) {
    p.coyote = cfg.coyote_ticks;
  } else if (p.coyote > 0) {
    --p.coyote;
  }
}

}  // namespace nightlight
