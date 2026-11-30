#pragma once

#include "collision.hpp"
#include "input.hpp"
#include "movement_config.hpp"
#include "tilemap.hpp"

namespace nightlight {

struct Player {
  // 12x26 px at 16 px per tile: 0.75 x 1.625 tiles (for a hero sprite up to 16x28).
  Box box{Fixed::from_int(2), Fixed::from_int(2), Fixed::from_raw(49152), Fixed::from_raw(106496)};
  Fixed vx, vy;
  bool on_ground = false;
  int coyote = 0;  // ticks left to jump after leaving the ground
  int buffer = 0;  // ticks left on a jump pressed too early
  int invulnerable = 0;  // hurt state: ticks left; set when a hit costs a life

  friend bool operator==(const Player&, const Player&) = default;
};

// One tick of player movement. `previous` is last tick's input (for jump press detection).
// Jump is button A.
void step_player(Player& p, const MovementConfig& cfg, const TileMap& map, const Input& previous,
                 const Input& input) noexcept;

}  // namespace nightlight
