#include "nl_shim.h"

#include <cstdio>
#include <fstream>

#include "animation.hpp"
#include "art_lookup.hpp"
#include "clock.hpp"
#include "levels/level_1.hpp"
#include "nl_level.hpp"
#include "touch.hpp"
#include "update.hpp"

using namespace nightlight;

namespace {

GameState g_state(1);
const LevelData* g_data = &kLevel1;
Level g_level;
HeroAnim g_hero;
std::uint64_t g_anim_tick = 0;  // stands still while the world is frozen
AnimSpeed g_speed = AnimSpeed::Normal;
Clock g_clock;
TouchControls g_touch;
TouchControls::Timing g_timing = TouchControls::kCurrent;
uint8_t g_held = 0;     // keys and buttons held last frame
uint8_t g_ignored = 0;  // held ones that only woke the game

float tiles(Fixed f) { return static_cast<float>(f.raw()) / 65536.0f; }
NLRect rect(const Box& b) { return {tiles(b.x), tiles(b.y), tiles(b.w), tiles(b.h)}; }

void apply_timing() {
  g_touch.set_swipe_up(g_timing.swipe_up);
  g_state.combat.double_window_before = g_timing.bounce_before;
  g_state.combat.double_window_after = g_timing.bounce_after;
}

}  // namespace

void nl_use_level(const LevelData& data) { g_data = &data; }

extern "C" {

void nl_start(void) {
  // Levels are built into the app and covered by tests, so loading cannot fail here.
  static_cast<void>(load_level(*g_data, g_level));
  g_state = GameState(1);
  start_level(g_state, g_level);
  g_hero = {};
  g_anim_tick = 0;
  g_clock = {};
  g_touch = {};
  apply_timing();
  g_held = g_ignored = 0;
}

void nl_step(uint8_t bits) {
  if (g_state.goals.complete) return;  // the picture freezes with the core
  const bool frozen = g_state.health.game_over || g_state.ledge_return.wait > 0;
  const auto bit = [bits](int n) { return ((bits >> n) & 1) != 0; };
  update(g_state, {.up = bit(0), .down = bit(1), .left = bit(2), .right = bit(3),
                   .a = bit(4), .b = bit(5), .x = bit(6), .y = bit(7)});
  if (frozen) return;
  ++g_anim_tick;
  const Player& p = g_state.player;
  g_hero.step({.on_ground = p.on_ground, .vy = tiles(p.vy), .invulnerable = p.invulnerable,
               .left = bit(2), .right = bit(3), .moving = p.vx != Fixed()});
}

void nl_advance(double now, uint8_t held) {
  const auto pressed = static_cast<uint8_t>(held & ~g_held);
  g_held = held;
  if (g_clock.paused() && pressed != 0) {
    g_clock.resume();
    g_ignored = held;
  }
  g_ignored &= held;
  for (int ticks = g_clock.advance(now); ticks > 0; --ticks) {
    const Input t = g_touch.take();
    const int touch = t.left << 2 | t.right << 3 | t.a << 4 | t.b << 5;
    nl_step(static_cast<uint8_t>((held & ~g_ignored) | touch));
  }
}

void nl_set_easy_jump(bool easy) {
  g_timing = easy ? TouchControls::kEasy : TouchControls::kCurrent;
  apply_timing();
}

void nl_pause(void) {
  g_clock.pause();
  g_touch.clear();
  g_held = 0xFF;  // only a fresh press counts
}

void nl_touch_began(int id, float x, float y, float screen_width) {
  if (g_clock.paused()) {
    g_clock.resume();
    return;
  }
  g_touch.began(id, x, y, screen_width);
}

void nl_touch_moved(int id, float x, float y) { g_touch.moved(id, x, y); }
void nl_touch_ended(int id) { g_touch.ended(id); }

NLMover nl_mover(void) {
  const TouchControls::Mover& m = g_touch.mover();
  return {m.visible, m.x, m.y};
}

bool nl_resolve_art(const char* root, const char* name, char* out, int capacity) {
  const auto path = resolve_art(root, name, [](const std::string& p) { return std::ifstream(p).good(); });
  if (!path || static_cast<int>(path->size()) >= capacity) return false;
  std::snprintf(out, static_cast<std::size_t>(capacity), "%s", path->c_str());
  return true;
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
  return {e.active, rect(e.box), e.facing == Facing::Right};
}

int nl_coin_count(void) { return g_state.goals.coins.count; }

NLCoin nl_coin(int index) {
  const auto i = static_cast<std::size_t>(index);
  return {rect(coin_box(g_state.goals.coins.items[i])), g_state.goals.collected[i]};
}

NLRect nl_exit(void) { return rect(g_state.goals.exit); }

int nl_checkpoint_count(void) { return g_state.checkpoints.cells.count; }

NLCheckpoint nl_checkpoint(int index) {
  const auto i = static_cast<std::size_t>(index);
  return {rect(checkpoint_box(g_state.checkpoints.cells.items[i])), g_state.checkpoints.active[i]};
}

bool nl_complete(void) { return g_state.goals.complete; }

void nl_set_calm_animation(bool calm) { g_speed = calm ? AnimSpeed::Calm : AnimSpeed::Normal; }

int nl_frame(NLLoop loop, int frame_count) {
  return loop_frame(static_cast<Loop>(loop), g_speed, g_anim_tick, frame_count);
}

}
