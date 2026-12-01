#pragma once

#include <cstdint>

#include "combat_config.hpp"
#include "entity_pool.hpp"
#include "player.hpp"

namespace nightlight {

// A box after this tick, and how far it moved to get there.
struct Motion {
  Box box;
  Fixed dx, dy;
};

enum class Contact : std::uint8_t {
  None,
  Bounce,     // the player fell onto it: feet were above its middle before the fall
  FromAbove,  // it was wholly above the player, in the player's column
  Side,       // anything else: the player is hit
};

Contact classify_contact(const Motion& player, const Motion& enemy) noexcept;

// Hops the player up and away from the middle of `source` (straight up if centred) and makes
// them invulnerable for a while.
void hurt(Player& player, const Box& source, const CombatConfig& cfg) noexcept;

// Applies this tick's bounces, hits and head bounces. Call after the player and enemies have
// moved; `player_before` and `enemies_before` are from before that movement.
// Returns true if the player was hit.
bool resolve_contacts(Player& player, EntityPool& enemies, const Box& player_before,
                      const EntityPool& enemies_before, const CombatConfig& cfg) noexcept;

}  // namespace nightlight
