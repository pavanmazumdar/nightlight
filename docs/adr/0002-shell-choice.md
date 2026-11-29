# ADR-0002: Platform shell (SDL3 vs Swift/SpriteKit)
Status: proposed
Date: 2026-11-28

## Context
The core (ADR-0001) needs a thin shell to draw, take input, and play audio on iOS. Candidates: SDL3 (one C++ shell for iOS/desktop) or a Swift/SpriteKit shell (native iOS feel, per-platform code).

Story #16 spiked both under `platform/spike-*` (throwaway; see `platform/README.md`). Each runs `update()` at a fixed 60 Hz, reads the keyboard, and draws the tilemap and player as rectangles.

## What was tested
| | SDL3 | Swift/SpriteKit |
|---|---|---|
| Spike code written | yes (`main.cpp`, ~100 lines) | yes (C shim + `GameScene.swift` + macOS `main.swift`) |
| Compiled | **no** (SDL3 not obtainable in the Linux container) | **no** (no Swift toolchain); the C++ shim was compiled with `-Werror` and run on Linux |
| Ran on Mac | **not run** | **not run** |
| Ran on iOS simulator | **not run** | **not run** (needs an Xcode project reusing `GameScene.swift`) |
| Headless check | `spike_sdl3 --ticks N` prints the final state (not run) | shim run for 300 ticks on Linux: deterministic result |

No test or CI step covers the spikes (they are throwaway and off by default). Known risks: SwiftPM may not follow the `core` symlink, and iOS input is keyboard-only, so a simulator run needs a hardware keyboard.

The comparison below is reasoned from the code written and the APIs, not measured. The author fills in the "to measure" rows.

## Comparison
| | SDL3 | Swift/SpriteKit |
|---|---|---|
| Bridging to the C++ core | None: the shell is C++ and links `core` directly | A C shim (`nl_shim.h`) so Swift avoids C++ interop; ~50 lines for this spike, grows with the core's API |
| Code shared across targets | Desktop, iOS and (if SDL supports the board) handheld share one shell | Apple only; the handheld needs a separate shell either way |
| Build | CMake; iOS needs an Xcode project generated from CMake, plus SDL3 as a dependency | SwiftPM or Xcode; no third-party dependency |
| Input and controllers | Keyboard and gamepad API built in | `GameController` for keyboard and controllers; gestures via UIKit |
| Rendering | Immediate-mode rectangles; sprites and parallax are ours to build | Scene graph, sprites, parallax, audio built in |
| Feel on Mac / iOS simulator | to measure | to measure |
| Build time, first-run friction | to measure | to measure |

## Recommendation (provisional)
SDL3, because one C++ shell serves desktop and iOS and keeps the Swift/C++ boundary out of the project. SpriteKit's built-in sprite and audio support is the main argument against this. The recommendation should be confirmed after the author runs both spikes on a Mac and the simulator and fills in the "to measure" rows.

## Decision
Open. The author accepts or changes the recommendation.

## Consequences
Pending.
