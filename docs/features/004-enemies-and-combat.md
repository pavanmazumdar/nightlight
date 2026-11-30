# Feature 004: Enemies and combat

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Enemies the player can stomp or attack, and boss fights.

## Small dino
- Walks at 2 tiles/s with a 12×12 px collision box; spawns facing left.
- Turns at walls, at ledges before overhanging, and before entering a floor spike cell. Two that meet both turn around.
- Falls straight down if unsupported; despawns if it drops out of the level.
- Moves every tick, near the player or not.
- The entity pool holds 64; spawning into a full pool is refused.

## Stomp and contact
- Stomp: the player is falling and their feet were above the dino's middle before the fall; any overlap counts. The player bounces 1 tile.
- A stomped dino lies squished and harmless for 0.5 s, then goes. Others walk through it; it still falls.
- Only hits from the left or right hurt, including a diagonal corner clip: the player hops half a tile up and 1 tile away, controls live, and can't be hurt again for 1.5 s (stomping still works).
- A dino above the player (fallen onto them, or jumped into) hops half a tile up and 1 tile aside, walks away (the way it faced if centred), and is harmless until landed and clear.
- A stomp and a hit on the same tick both count; the player takes the hurt hop.

## Proposed stories (not yet filed as issues)
1. **Entity pool** (fixed-size) and a patrolling enemy.
2. **Stomp interaction** (jump on enemy defeats it, side contact hurts).
3. **Attack action** and an enemy that needs it.
4. **Boss fight framework** (health, phases).
