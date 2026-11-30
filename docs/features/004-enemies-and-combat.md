# Feature 004: Enemies and combat

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Enemies the player can stomp or attack, and boss fights.

## Small dino
- Walks at 2 tiles/s with a 12×12 px collision box; spawns facing left.
- Turns at walls, and at ledges before overhanging. Two that meet both turn around.
- Falls straight down if unsupported; despawns if it drops out of the level.
- Moves every tick, near the player or not.
- The entity pool holds 64; spawning into a full pool is refused.

## Proposed stories (not yet filed as issues)
1. **Entity pool** (fixed-size) and a patrolling enemy.
2. **Stomp interaction** (jump on enemy defeats it, side contact costs a life).
3. **Attack action** and an enemy that needs it.
4. **Boss fight framework** (health, phases).
