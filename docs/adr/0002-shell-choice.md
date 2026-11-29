# ADR-0002: Platform shell (SDL3 vs Swift/SpriteKit)
Status: accepted
Date: 2026-11-28
Decided: 2026-11-29

## Context
The core (ADR-0001) needs a thin shell to draw, take input, and play audio on iOS. Candidates: SDL3 (one C++ shell for iOS/desktop) or a Swift/SpriteKit shell (native iOS feel, per-platform code).

Story #16 spiked both under `platform/spike-*` (throwaway; see `platform/README.md`). Each runs `update()` at a fixed 60 Hz, reads the keyboard, and draws the tilemap and player as rectangles.

The handheld target is an RP2350-based custom board. It will need its own shell regardless of this decision (no SpriteKit, no SDL3 on bare metal — raw framebuffer + audio DMA). The C++ core ports directly to it with no changes.

## What was tested
| | SDL3 | Swift/SpriteKit |
|---|---|---|
| Spike code written | yes (`main.cpp`, ~100 lines) | yes (C shim + `GameScene.swift` + macOS `main.swift`) |
| Compiled | yes (SDL3 via Homebrew) | yes |
| Ran on Mac | yes (desktop window) | yes (macOS app) |
| Ran on iOS simulator | headless only | yes — playable on iPhone 18 Pro simulator and device |
| Headless check | `spike_sdl3 --ticks 300` → deterministic result | shim run for 300 ticks: deterministic result |

## Comparison
| | SDL3 | Swift/SpriteKit |
|---|---|---|
| Bridging to the C++ core | None: the shell is C++ and links `core` directly | A C shim (`nl_shim.h`) so Swift avoids C++ interop; ~50 lines for this spike, grows with the core's API |
| Code shared across targets | Desktop and iOS share one shell; handheld needs its own anyway | Apple only; handheld needs its own shell either way |
| iOS toolchain | Needs SDL3 as a managed dependency + CMake iOS setup | SwiftPM or Xcode; no third-party dependency; Cmd+R just works |
| Rendering | Immediate-mode; sprites and parallax are ours to build | Scene graph, sprites, parallax, audio built in |
| Feel on iOS | Same game logic, similar feel | Native; ran on device without friction |

## Decision
**Swift/SpriteKit for iOS.** The handheld (RP2350) will need its own shell regardless, so SDL3's cross-platform argument does not apply. SpriteKit requires no third-party dependency, works natively with Xcode, and ran on device immediately. The C++ core stays portable so the RP2350 shell can reuse it directly.

## Consequences
- `platform/ios/` will be a Swift/SpriteKit Xcode project (not SPM executable).
- The C shim (`nl_shim.h`) grows as the core API grows; keep it minimal.
- The RP2350 shell is a future spike; the core must stay free of heap allocation and OS calls.
- SDL3 is not a project dependency; the spike can be deleted after this story closes.
