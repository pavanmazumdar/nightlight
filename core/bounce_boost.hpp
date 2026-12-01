#pragma once

#include "combat_config.hpp"
#include "movement_config.hpp"
#include "player.hpp"

namespace nightlight {

// A dino bounce: normal height, or double if jump was pressed within the window before it.
// Opens the window after it.
void start_bounce(Player& player, const CombatConfig& cfg) noexcept;

// Call each tick before contacts are resolved. A jump press inside the window after a bounce
// makes it rise to the double height measured from where the bounce started.
void step_bounce_boost(Player& player, const MovementConfig& movement, const CombatConfig& cfg) noexcept;

}  // namespace nightlight
