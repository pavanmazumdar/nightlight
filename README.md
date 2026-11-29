# nightlight
A 2D platformer with minimalist visuals, no ads and no engagement tricks. iOS first, a custom handheld later. See `docs/prd/001-vision.md`.

## Desktop shell (prototype)
Needs SDL3 (`brew install sdl3` on macOS, or a [source build](https://github.com/libsdl-org/SDL)).
```
cmake -S . -B build -DNIGHTLIGHT_BUILD_DESKTOP=ON && cmake --build build
./build/platform/desktop/nightlight_desktop
```
Arrows move, `Z` jumps, `Esc` quits. The default build and CI build only the core and tests.
