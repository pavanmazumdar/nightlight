# Feature 002: Platformer movement

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Deliberate, responsive movement on a tilemap (Prince of Persia feel with some Mario speed): run, jump, ledge grab, fall damage, collision.

## Proposed stories (not yet filed as issues)
1. **Number representation ADR** (fixed-point vs float) for determinism and handheld.
2. **Tilemap and AABB collision** (solid tiles, one-way platforms), fixed-size map storage.
3. **Player run and jump** with acceleration, variable jump height, coyote time and jump buffering; unit tests for each.
4. **Camera follow** (core-side camera position, deterministic).
