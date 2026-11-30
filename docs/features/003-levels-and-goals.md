# Feature 003: Levels and goals

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Worlds of room-based levels with collectibles, exit, checkpoints, hazards, lives, level types (standard, puzzle, escape, boss) and 1-3 star scoring.

## Proposed stories (not yet filed as issues)
1. **Level data format and loader** (static, no hot-loop allocation) with a test level.
2. **Collectibles and exit** (collect count, level complete).
3. **Checkpoints, hazards, and respawn** and lives with game over (returns to the last checkpoint, lives reset).
4. **Coins, artifacts and boss gate** (minimum coins plus artifact unlock the boss).
5. **Star scoring** (finish / all coins / secret) with tests.
6. **World and level select state** in the core (list of levels, stars per level).

## Coins and exit
- A coin is collected when the player overlaps its 12×12 px box, centred in its cell.
- The level completes when the player overlaps the exit doorway: the exit cell and the one above.
- On completion everything freezes; the state no longer changes.
- Coins stay collected until the level is started again.

## Health, checkpoints and game over
- Hearts, damage and game over: [PRD](../prd/001-vision.md). A dino hit plays as in [feature 004](004-enemies-and-combat.md).
- A checkpoint activates when the player overlaps its 16×32 px area (its cell and the one above) and stays active. The newest activated one is where the player restarts, else the level start.
- At game over the world freezes. After 1 s, a newly pressed button or direction restarts with 1.5 s of invulnerability.
- On restart, defeated dinos stay gone and survivors return to their starting places.
