#pragma once

#include "collision.hpp"

namespace nightlight {

// Health is counted in sixths of a heart, so thirds and halves are exact.
inline constexpr int kHeart = 6;

struct HealthConfig {
  int hearts = 3;
  int dino_damage = kHeart / 3;  // small dino
  int floor_spike_damage = kHeart / 3;
  int fall_damage = kHeart / 3;  // spike pit or abyss
  int return_ticks = 30;         // 0.5 s frozen before returning to the ledge
  int game_over_ticks = 60;      // input is ignored for 1 s

  friend bool operator==(const HealthConfig&, const HealthConfig&) = default;
};

// One shared pool of hearts.
struct Health {
  int points = HealthConfig{}.hearts * kHeart;
  bool game_over = false;
  int wait = 0;  // ticks of game over left before input is accepted

  friend bool operator==(const Health&, const Health&) = default;
};

// The way back from a spike pit or abyss.
struct LedgeReturn {
  Box ledge;     // where the player last stood on safe ground
  int wait = 0;  // ticks frozen before going back; 0 if not falling

  friend bool operator==(const LedgeReturn&, const LedgeReturn&) = default;
};

// A full pool.
constexpr Health make_health(const HealthConfig& cfg) { return {cfg.hearts * kHeart, false, 0}; }

// Takes `amount` from the pool; emptying it is game over.
constexpr void damage(Health& health, const HealthConfig& cfg, int amount) {
  health.points = health.points > amount ? health.points - amount : 0;
  if (health.points > 0 || health.game_over) return;
  health.game_over = true;
  health.wait = cfg.game_over_ticks;
}

}  // namespace nightlight
