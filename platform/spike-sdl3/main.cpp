// THROWAWAY spike (story #16): SDL3 shell. UNTESTED: SDL3 was not available when written.
// Fixed 60 Hz update(), keyboard input, tilemap and player drawn as rectangles.
// Keys: arrows, Z=A, X=B, A=X, S=Y. `--ticks N` runs N scripted ticks with no window and prints the result.
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "update.hpp"

using namespace nightlight;

namespace {

constexpr int kTilePx = 24;
constexpr int kWindowPx = TileMap::kRoomSize * kTilePx;
constexpr double kStep = 1.0 / 60.0;

GameState make_state() {
  GameState s(1);
  for (int x = 0; x < TileMap::kRoomSize; ++x) s.map.set(x, 13, Tile::Solid);
  for (int x = 5; x < 9; ++x) s.map.set(x, 10, Tile::OneWay);
  for (int x = 10; x < 14; ++x) s.map.set(x, 7, Tile::Solid);
  return s;
}

Input read_keys() {
  const bool* k = SDL_GetKeyboardState(nullptr);
  return {.up = k[SDL_SCANCODE_UP], .down = k[SDL_SCANCODE_DOWN], .left = k[SDL_SCANCODE_LEFT],
          .right = k[SDL_SCANCODE_RIGHT], .a = k[SDL_SCANCODE_Z], .b = k[SDL_SCANCODE_X],
          .x = k[SDL_SCANCODE_A], .y = k[SDL_SCANCODE_S]};
}

float px(Fixed f) { return static_cast<float>(f.raw()) / 65536.0f * kTilePx; }

void fill(SDL_Renderer* r, SDL_FRect rect, Uint8 c0, Uint8 c1, Uint8 c2) {
  SDL_SetRenderDrawColor(r, c0, c1, c2, 255);
  SDL_RenderFillRect(r, &rect);
}

void draw(SDL_Renderer* r, const GameState& s) {
  fill(r, {0, 0, kWindowPx, kWindowPx}, 20, 24, 38);  // dim, low contrast
  for (int y = 0; y < TileMap::kRoomSize; ++y)
    for (int x = 0; x < TileMap::kRoomSize; ++x) {
      const Tile t = s.map.at(x, y);
      if (t == Tile::Empty) continue;
      const float h = t == Tile::OneWay ? kTilePx / 4.0f : static_cast<float>(kTilePx);
      fill(r, {static_cast<float>(x * kTilePx), static_cast<float>(y * kTilePx), kTilePx, h}, 52, 60, 84);
    }
  const Box& b = s.player.box;
  fill(r, {px(b.x), px(b.y), px(b.w), px(b.h)}, 150, 140, 110);
  SDL_RenderPresent(r);
}

int run_headless(int ticks) {
  GameState s = make_state();
  for (int i = 0; i < ticks; ++i) update(s, {.right = true, .a = (i % 90) < 20});
  std::printf("tick=%llu x=%d y=%d hash=%llx\n", static_cast<unsigned long long>(s.tick),
              s.player.box.x.raw(), s.player.box.y.raw(),
              static_cast<unsigned long long>(s.input_hash));
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 3 && std::strcmp(argv[1], "--ticks") == 0) {
    const int n = std::atoi(argv[2]);
    return n > 0 ? run_headless(n) : 1;
  }

  if (!SDL_Init(SDL_INIT_VIDEO)) return 1;
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  if (!SDL_CreateWindowAndRenderer("nightlight spike", kWindowPx, kWindowPx, 0, &window, &renderer)) return 1;
  SDL_SetRenderVSync(renderer, 1);

  GameState state = make_state();
  const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
  Uint64 last = SDL_GetPerformanceCounter();
  double acc = 0;
  for (bool running = true; running;) {
    for (SDL_Event e; SDL_PollEvent(&e);)
      if (e.type == SDL_EVENT_QUIT) running = false;
    const Uint64 now = SDL_GetPerformanceCounter();
    acc += static_cast<double>(now - last) / freq;
    last = now;
    if (acc > 5 * kStep) acc = 5 * kStep;  // no spiral after a stall
    for (; acc >= kStep; acc -= kStep) update(state, read_keys());
    draw(renderer, state);
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
