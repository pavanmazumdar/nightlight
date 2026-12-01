#include "bounce_boost.hpp"

#include <cstdint>

namespace nightlight {

static_assert(CombatConfig{}.double_window_before < Player::kNoPress);

namespace {

// How far a launch at upward speed `v` rises under `gravity`, as the tick loop does it.
Fixed rise_of(Fixed v, Fixed gravity) {
  Fixed total;
  for (v = v - gravity; v > Fixed(); v = v - gravity) total = total + v;
  return total;
}

// The fastest launch that rises no more than `height`.
Fixed speed_for(Fixed height, Fixed gravity, Fixed fastest) {
  std::int32_t lo = 0, hi = fastest.raw();
  while (lo < hi) {
    const std::int32_t mid = lo + (hi - lo + 1) / 2;
    if (rise_of(Fixed::from_raw(mid), gravity) <= height) lo = mid; else hi = mid - 1;
  }
  return Fixed::from_raw(lo);
}

}  // namespace

void start_bounce(Player& player, const CombatConfig& cfg) noexcept {
  const bool doubled = player.press_age <= cfg.double_window_before;
  player.vy = -(doubled ? cfg.double_bounce : cfg.bounce);
  player.on_ground = false;
  player.coyote = 0;
  player.bounce_y = player.box.y;
  player.boost_ticks = doubled ? 0 : cfg.double_window_after;
  if (doubled) player.press_age = Player::kNoPress;  // one press doubles one bounce
}

void step_bounce_boost(Player& player, const MovementConfig& movement, const CombatConfig& cfg) noexcept {
  if (player.boost_ticks == 0) return;
  --player.boost_ticks;
  if (player.vy >= Fixed()) {
    player.boost_ticks = 0;
    return;
  }
  if (player.press_age != 0) return;
  player.boost_ticks = 0;
  player.press_age = Player::kNoPress;
  const Fixed target = rise_of(cfg.double_bounce, movement.gravity);
  const Fixed left = target - (player.bounce_y - player.box.y);
  if (left > Fixed()) player.vy = -speed_for(left, movement.gravity, cfg.double_bounce);
}

}  // namespace nightlight
