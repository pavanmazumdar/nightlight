#pragma once

#include "fixed.hpp"

namespace nightlight {

// Bounce and contact numbers. Units: tiles and ticks (60/s). Upward speeds assume
// MovementConfig::gravity.
struct CombatConfig {
  Fixed bounce = Fixed::from_raw(29971);  // off a dino: rises 5 tiles
  int stomp_pause_ticks = 30;             // a stomped dino stands still this long (0.5 s)
  Fixed knockback_vy = Fixed::from_raw(9926);   // rises half a tile
  Fixed knockback_vx = Fixed::from_raw(13314);  // carries 1 tile with no direction held
  Fixed dino_hop_vy = Fixed::from_raw(9926);    // rises half a tile
  Fixed dino_hop_vx = Fixed::from_raw(4370);    // 1 tile over dino_hop_ticks
  int dino_hop_ticks = 15;
  int invulnerable_ticks = 90;  // 1.5 s

  friend bool operator==(const CombatConfig&, const CombatConfig&) = default;
};

}  // namespace nightlight
