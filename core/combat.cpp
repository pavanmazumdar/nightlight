#include "combat.hpp"

namespace nightlight {

namespace {

// -1, 0 or 1: where the middle of `a` is relative to the middle of `b`.
int side_of(const Box& a, const Box& b) {
  const Fixed ca = a.x + a.x + a.w;  // twice the centre, to avoid halving
  const Fixed cb = b.x + b.x + b.w;
  return ca < cb ? -1 : ca > cb ? 1 : 0;
}

// Sends a dino off the player's head, away to the side it is on, or onwards if centred.
void hop_off(Entity& e, const Box& player, const CombatConfig& cfg) {
  const int side = side_of(e.box, player);
  if (side != 0) e.facing = side < 0 ? Facing::Left : Facing::Right;
  e.vx = e.facing == Facing::Left ? -cfg.dino_hop_vx : cfg.dino_hop_vx;
  e.vy = -cfg.dino_hop_vy;
  e.drift = cfg.dino_hop_ticks;
  e.bouncing = true;
  e.on_ground = false;
}

}  // namespace

Contact classify_contact(const Motion& player, const Motion& enemy) noexcept {
  const Box& p = player.box;
  const Box& e = enemy.box;
  if (!overlaps(p, e)) return Contact::None;

  const Fixed feet_before = p.y + p.h - player.dy;
  if (player.dy > Fixed() && feet_before < e.y + Fixed::from_raw(e.h.raw() / 2)) return Contact::Bounce;

  const Fixed px = p.x - player.dx;
  const Fixed ex = e.x - enemy.dx;
  const bool same_column = px < ex + e.w && ex < px + p.w;
  const bool was_above = e.y - enemy.dy + e.h <= p.y - player.dy;
  return same_column && was_above ? Contact::FromAbove : Contact::Side;
}

void hurt(Player& player, const Box& source, const CombatConfig& cfg) noexcept {
  const int side = side_of(player.box, source);
  player.vx = side < 0 ? -cfg.knockback_vx : side > 0 ? cfg.knockback_vx : Fixed();
  player.vy = -cfg.knockback_vy;
  player.invulnerable = cfg.invulnerable_ticks;
  player.on_ground = false;
  player.coyote = 0;  // no jumping from mid-air
}

bool resolve_contacts(Player& player, EntityPool& enemies, const Box& player_before,
                      const EntityPool& enemies_before, const CombatConfig& cfg) noexcept {
  if (player.invulnerable > 0) --player.invulnerable;

  const Motion p{player.box, player.box.x - player_before.x, player.box.y - player_before.y};
  const Entity* hitter = nullptr;
  bool bounced = false;
  for (std::size_t i = 0; i < enemies.slots.size(); ++i) {
    Entity& e = enemies.slots[i];
    if (!e.active) continue;
    // A bounced dino is harmless until it has landed and is clear of the player.
    if (e.bouncing && e.on_ground && !overlaps(p.box, e.box)) e.bouncing = false;

    // A dino the player bounced off is harmless until the player has left it.
    if (e.underfoot) {
      if (overlaps(p.box, e.box)) continue;
      e.underfoot = false;
    }

    const Box& before = enemies_before.slots[i].box;
    const Contact c = classify_contact(p, {e.box, e.box.x - before.x, e.box.y - before.y});
    if (c == Contact::Bounce) {
      e.underfoot = true;
      e.stunned = cfg.stomp_pause_ticks;
      e.drift = 0;
      bounced = true;
    } else if (!e.bouncing && c == Contact::FromAbove) {
      hop_off(e, p.box, cfg);
    } else if (!e.bouncing && c == Contact::Side && e.stunned == 0 && e.kind == EnemyKind::RedDino) {
      hitter = &e;
    }
  }

  const bool hit = hitter != nullptr && player.invulnerable == 0;
  if (hit) {  // takes precedence over a bounce
    hurt(player, hitter->box, cfg);
  } else if (bounced) {
    player.vy = -cfg.bounce;
    player.on_ground = false;
    player.coyote = 0;
  }
  return hit;
}

}  // namespace nightlight
