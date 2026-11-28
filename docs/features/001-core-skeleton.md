# Feature 001: Core skeleton

PRD: [001-vision](../prd/001-vision.md) · ADR: [0001](../adr/0001-cpp-core.md)

## Outcome
A portable C++20 core that builds and tests on Linux CI, with the fixed-timestep, deterministic `update(input)` shape every later feature plugs into.

## Proposed stories (not yet filed as issues)
1. **Core skeleton with tests.** CMake `core` library, `Input` struct (4 directions + A/B/X/Y), `GameState`, `update(state, input)`, seeded RNG, warnings-as-errors, ctest target, CI green. Tests: update is deterministic for the same seed + input log; no platform headers.
2. **Input log record/replay in tests.** Test helper that replays an input sequence and compares state hashes, to support determinism testing for later stories.
