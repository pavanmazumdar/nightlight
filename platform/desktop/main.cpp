// Desktop shell: fixed-timestep loop, keyboard input, rectangle drawing. No art or audio.
#include <SDL3/SDL.h>

#include <cstdint>

#include "update.hpp"
#include "test_room.hpp"
#include "timestep.hpp"

using namespace nightlight;

namespace {

constexpr std::uint64_t kTickNs = 1'000'000'000ull / 60;  // core ticks at 60 Hz
constexpr int kMaxCatchUpTicks = 5;
constexpr int kTilePx = 40;

// Placeholder palette (low contrast, night-themed). Placeholder art, not final.
struct Rgb { std::uint8_t r, g, b; };
constexpr Rgb kBackground{18, 22, 38};
constexpr Rgb kSolid{52, 62, 92};
constexpr Rgb kOneWay{86, 98, 134};
constexpr Rgb kPlayer{196, 178, 120};

// Keys pressed at any point since the last tick, so a tap that lands in a frame with no tick
// (e.g. 120 Hz display) still reaches the core.
Input merge(const Input& a, const Input& b) {
  return {a.up || b.up, a.down || b.down, a.left || b.left, a.right || b.right,
          a.a || b.a,   a.b || b.b,       a.x || b.x,       a.y || b.y};
}

Input read_input() {
  const bool* k = SDL_GetKeyboardState(nullptr);
  Input in;
  in.up = k[SDL_SCANCODE_UP];
  in.down = k[SDL_SCANCODE_DOWN];
  in.left = k[SDL_SCANCODE_LEFT];
  in.right = k[SDL_SCANCODE_RIGHT];
  in.a = k[SDL_SCANCODE_Z];  // jump
  return in;
}

void fill(SDL_Renderer* r, Rgb c, float x, float y, float w, float h) {
  SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
  const SDL_FRect rect{x, y, w, h};
  SDL_RenderFillRect(r, &rect);
}

float to_px(Fixed f) { return static_cast<float>(f.raw()) / 65536.0f * kTilePx; }

void draw(SDL_Renderer* r, const GameState& s) {
  fill(r, kBackground, 0, 0, TileMap::kWidth * kTilePx, TileMap::kHeight * kTilePx);
  for (int y = 0; y < TileMap::kHeight; ++y) {
    for (int x = 0; x < TileMap::kWidth; ++x) {
      const float px = static_cast<float>(x * kTilePx), py = static_cast<float>(y * kTilePx);
      switch (s.map.at(x, y)) {
        case Tile::Solid: fill(r, kSolid, px, py, kTilePx, kTilePx); break;
        case Tile::OneWay: fill(r, kOneWay, px, py, kTilePx, kTilePx / 4.0f); break;
        case Tile::Empty: break;
      }
    }
  }
  const Box& b = s.player.box;
  fill(r, kPlayer, to_px(b.x), to_px(b.y), to_px(b.w), to_px(b.h));
  SDL_SetRenderDrawColor(r, kOneWay.r, kOneWay.g, kOneWay.b, 255);
  SDL_RenderDebugText(r, 8, 8, "PLACEHOLDER ART");
  SDL_RenderPresent(r);
}

}  // namespace

int main() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  if (!SDL_CreateWindowAndRenderer("Nightlight (placeholder shell)", TileMap::kWidth * kTilePx,
                                   TileMap::kHeight * kTilePx, 0, &window, &renderer)) {
    SDL_Log("window creation failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }
  SDL_SetRenderVSync(renderer, 1);

  GameState state(1);
  load_test_room(state);

  FixedTimestep timestep(kTickNs, kMaxCatchUpTicks);
  Input pending;  // everything pressed since the last tick
  std::uint64_t last = SDL_GetTicksNS();
  for (bool running = true; running;) {
    for (SDL_Event e; SDL_PollEvent(&e);) {
      if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE))
        running = false;
    }
    const std::uint64_t now = SDL_GetTicksNS();
    const int ticks = timestep.advance(now - last);
    last = now;
    const Input in = read_input();
    pending = merge(pending, in);
    for (int i = 0; i < ticks; ++i) {
      update(state, i == 0 ? pending : in);
      if (i == 0) pending = {};
    }
    draw(renderer, state);
    SDL_Delay(1);
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
