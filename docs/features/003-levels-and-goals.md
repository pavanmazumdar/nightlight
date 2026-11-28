# Feature 003: Levels and goals

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Worlds of room-based levels with collectibles, exit, checkpoints, hazards, lives, level types (standard, puzzle, escape, boss) and 1-3 star scoring.

## Proposed stories (not yet filed as issues)
1. **Level data format and loader** (static, no hot-loop allocation) with a test level.
2. **Collectibles and exit** (collect count, level complete).
3. **Checkpoints, hazards, and respawn** and lives with game over (returns to the last checkpoint, lives reset).
4. **Star scoring** (finish / all items / secret) with tests.
5. **Level select state** in the core (list of levels, stars per level).
