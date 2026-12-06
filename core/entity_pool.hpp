#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "collision.hpp"
#include "level.hpp"

namespace nightlight {

enum class Facing : std::uint8_t { Left, Right };

struct Entity {
  bool active = false;
  EnemyKind kind = EnemyKind::RedDino;
  Facing facing = Facing::Left;
  bool on_ground = false;
  Box box;
  Fixed vx, vy;
  bool underfoot = false;  // the player bounced off it; harmless until the player is clear
  int drift = 0;          // ticks of sideways movement left in a hop off the player
  int stunned = 0;        // ticks left standing still after a stomp; harmless meanwhile
  bool bouncing = false;  // hopped off the player; harmless until landed and clear

  friend bool operator==(const Entity&, const Entity&) = default;
};

// Fixed-size entity storage. A slot keeps its index for as long as its entity is active.
struct EntityPool {
  static constexpr int kCapacity = 64;
  static_assert(kCapacity >= Level::kMaxEnemies);

  std::array<Entity, kCapacity> slots{};

  // Puts `e` in the first free slot and returns its index. When full, returns -1 and changes nothing.
  constexpr int spawn(Entity e) {
    for (int i = 0; i < kCapacity; ++i) {
      Entity& slot = slots[static_cast<std::size_t>(i)];
      if (slot.active) continue;
      e.active = true;
      slot = e;
      return i;
    }
    return -1;
  }

  // Frees a slot. Ignores indices outside the pool.
  constexpr void despawn(int index) {
    if (index >= 0 && index < kCapacity) slots[static_cast<std::size_t>(index)] = Entity{};
  }

  friend bool operator==(const EntityPool&, const EntityPool&) = default;
};

}  // namespace nightlight
