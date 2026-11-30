// THROWAWAY spike (story #16).
#include "nl_shim.h"

#include "core/update.hpp"

using namespace nightlight;

namespace {

GameState g_state(1);

float tiles(Fixed f) { return static_cast<float>(f.raw()) / 65536.0f; }

void build_map(GameState& s) {
  for (int x = 0; x < TileMap::kRoomSize; ++x) s.map.set(x, 13, Tile::Solid);
  for (int x = 5; x < 9; ++x) s.map.set(x, 10, Tile::OneWay);
  for (int x = 10; x < 14; ++x) s.map.set(x, 7, Tile::Solid);
}

}  // namespace

extern "C" {

void nl_reset(uint64_t seed) {
  g_state = GameState(seed);
  build_map(g_state);
}

void nl_step(uint8_t b) {
  const auto bit = [b](int n) { return ((b >> n) & 1) != 0; };
  update(g_state, {.up = bit(0), .down = bit(1), .left = bit(2), .right = bit(3),
                   .a = bit(4), .b = bit(5), .x = bit(6), .y = bit(7)});
}

NLRect nl_player(void) {
  const Box& p = g_state.player.box;
  return {tiles(p.x), tiles(p.y), tiles(p.w), tiles(p.h)};
}

int nl_tile(int x, int y) { return static_cast<int>(g_state.map.at(x, y)); }
uint64_t nl_tick(void) { return g_state.tick; }
uint64_t nl_hash(void) { return g_state.input_hash; }

}
