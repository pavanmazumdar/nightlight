# ADR-0004: Level format
Status: accepted
Date: 2026-11-29
Amended: 2026-12-12, a level may have no exit, so it can be built room by room; it cannot be completed until it has one (#72).

## Context
The author approves and edits layouts. The core takes static level data, allocates nothing and runs on a handheld.

## Decision
- A level is a grid of up to 16×8 rooms of 16×16 tiles, with at most 64 enemies, 256 coins, 4 artifact pieces, 16 checkpoints, and exactly one start and at most one exit.
- The exit completes the level only once the player holds every piece the level has. Held pieces survive respawns.
- Source data is text in C++: each room is its grid position and 16 rows of 16 characters (legend in `core/level.hpp`). No editor or conversion step.
- Grid slots with no room are solid. Outside the grid the sides and top are solid; below the bottom row is open, so gaps there are pits.
- `load_level` validates the data and builds a flat tile grid, so collision does not know about rooms.

## Consequences
- Layouts are readable and editable by hand; changing one means rebuilding.
- A loaded tile grid takes 32 KB at any level size.
