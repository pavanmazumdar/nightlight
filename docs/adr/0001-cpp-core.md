# ADR-0001: Portable C++20 core
Status: accepted
Date: 2026-11-28

## Context
iOS ships first; a custom handheld (likely RP2040/RP2350 or ESP32 class) follows. Both toolchains build C/C++ natively; Swift on microcontrollers is experimental.

## Decision
Game logic lives in `core/` as C++20 with no platform headers, a fixed-timestep `update(input)`, deterministic behaviour (seeded RNG), and no heap allocation in the hot loop. Core tests run on Linux CI.

## Consequences
One codebase serves iOS, desktop, and the handheld. Costs: a bridging layer on iOS, and stricter C++ discipline (enforced in CLAUDE.md and review).
