# Feature 004: Enemies and combat

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Dinos the player bounces off and dodges. Nothing is killed. See [feature 010](010-level-1.md) for the rules.

## Small dino
- Walks at 2 tiles/s with a 12×12 px collision box; spawns facing left.
- Turns at walls, at ledges before overhanging, and before entering a floor spike cell. Two that meet both turn around.
- Falls straight down if unsupported; returns to its starting place if it drops out of the level.
- Moves every tick, near the player or not.
- The entity pool holds 64; spawning into a full pool is refused.

## Bounce and contact
- Bounce: the player is falling and their feet were above the dino's middle before the fall; any overlap counts. Every stomp bounces the player 5 tiles, with no input needed.
- A stomped dino (green or red) stands still for 0.5 s (30 ticks), harmless, then walks on. The shell squashes it flat and eases it back over the pause.
- Green dinos never hurt. For red dinos, only hits from the left or right hurt, including a diagonal corner clip: the player hops half a tile up and 1 tile away, controls live, and can't be hurt again for 1.5 s (bouncing still works).
- A dino above the player (fallen onto them, or jumped into) hops half a tile up and 1 tile aside, walks away (the way it faced if centred), and is harmless until landed and clear.
- A bounce and a hit on the same tick both count; the player takes the hurt hop.

## Proposed stories (not yet filed as issues)
1. **Entity pool** (fixed-size) and a patrolling enemy.
2. **Dino bounce** and **red dino contact** (see feature 010).
3. **Boss fight framework** (health, phases), if a boss is kept; undecided.
