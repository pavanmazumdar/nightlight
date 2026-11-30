#include "nl_shim.h"

#include "animation.hpp"
#include "test_level.hpp"
#include "update.hpp"

using namespace nightlight;

namespace {

GameState g_state(1);
Level g_level;
HeroAnim g_hero;
AnimSpeed g_speed = AnimSpeed::Normal;

float tiles(Fixed f) { return static_cast<float>(f.raw()) / 65536.0f; }
NLRect rect(const Box& b) { return {tiles(b.x), tiles(b.y), tiles(b.w), tiles(b.h)}; }

}  // namespace

extern "C" {

void nl_start(void) {
  // The level is built into the app and covered by a test, so it cannot fail here.
  static_cast<void>(load_level(kTestLevel, g_level));
  g_state = GameState(1);
  start_level(g_state, g_level);
  g_hero = {};
}

void nl_step(uint8_t bits) {
  const auto bit = [bits](int n) { return ((bits >> n) & 1) != 0; };
  update(g_state, {.up = bit(0), .down = bit(1), .left = bit(2), .right = bit(3),
                   .a = bit(4), .b = bit(5), .x = bit(6), .y = bit(7)});
  const Player& p = g_state.player;
  g_hero.step({.on_ground = p.on_ground, .vy = tiles(p.vy), .invulnerable = p.invulnerable,
               .left = bit(2), .right = bit(3), .moving = p.vx != Fixed()});
}

int nl_width(void) { return g_state.map.width(); }
int nl_height(void) { return g_state.map.height(); }
NLTile nl_tile(int x, int y) { return static_cast<NLTile>(g_state.map.at(x, y)); }

NLRect nl_camera(void) {
  return {tiles(g_state.camera.x), tiles(g_state.camera.y), tiles(kViewWidth), tiles(kViewHeight)};
}

NLPlayer nl_player(void) {
  const Player& p = g_state.player;
  return {rect(p.box), tiles(p.vx), tiles(p.vy), p.on_ground, static_cast<NLPose>(g_hero.pose),
          g_hero.facing_right};
}

int nl_enemy_capacity(void) { return EntityPool::kCapacity; }

NLEnemy nl_enemy(int index) {
  const Entity& e = g_state.entities.slots[static_cast<std::size_t>(index)];
  return {e.active, rect(e.box), e.facing == Facing::Right, e.squish > 0};
}

int nl_coin_count(void) { return g_state.goals.coins.count; }

NLCoin nl_coin(int index) {
  const auto i = static_cast<std::size_t>(index);
  return {rect(coin_box(g_state.goals.coins.items[i])), g_state.goals.collected[i]};
}

NLRect nl_exit(void) { return rect(g_state.goals.exit); }

int nl_checkpoint_count(void) { return g_level.checkpoints.count; }

NLRect nl_checkpoint(int index) {
  const TilePos c = g_level.checkpoints.items[static_cast<std::size_t>(index)];
  return {static_cast<float>(c.x), static_cast<float>(c.y), 1.0f, 1.0f};
}

bool nl_complete(void) { return g_state.goals.complete; }

void nl_set_calm_animation(bool calm) { g_speed = calm ? AnimSpeed::Calm : AnimSpeed::Normal; }

int nl_frame(NLLoop loop, int frame_count) {
  return loop_frame(static_cast<Loop>(loop), g_speed, g_state.tick, frame_count);
}

}
