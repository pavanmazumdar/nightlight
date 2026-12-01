# Feature 010: Level 1 and dino rules

PRD: [001-vision](../prd/001-vision.md)

## Outcome
A first level that teaches the whole game by its shape, with no text: a vertical climb through 8-9 rooms of about 2 minutes each. Ground for the level design guide in [feature 009](009-story-art-levels.md).

## Dino rules
- Dinos are never killed. There is no direct attack.
- Landing on a dino from above bounces the player and hurts neither. Swiping up as you land gives a double-height jump; otherwise it is a normal bounce.
- Swipe up is always one jump from solid ground. There is no air jump.
- Green dinos are harmless from every side.
- Red dinos hurt on side contact, not from above. Level 1 has no block; the player jumps over them. Red dinos may be stationary or moving, and telegraph their lunge.
- Each dino type differs in shape as well as colour, for colour-blind players.

## Level rules
- The level holds 4 artifact pieces. Collected together they open the exit.
- Coins give stars. They are never required.
- Verticality is part of the terrain (ledges, trunks, stairs, shelves). No platform floats in mid-air.
- The phone is landscape, so the camera scrolls vertically and looks ahead upward.
- Gestures: swipe left/right to move, swipe up to jump. Nothing else.

## Rooms
| Room | Dinos | Contents |
|---|---|---|
| 1 | none | Piece 1, in plain sight |
| 2 | green, not needed | Teaches that green is safe |
| 3 | green, needed | Piece 2 |
| 4 | red | Dodge only, nothing to collect |
| 5 | red and green | Coins only |
| 6 | both | Coins via red, piece 3 via green |
| 7 | both | Coins via a dino bounce |
| 8 | both | Piece 4 via a red bounce |
| 9 | open | Boss, escape or calm climb |

## Later levels (direction)
2: block (tap), red dinos can be blocked. 3: a second dino type that slides when blocked; dash is decided here. 4: raptors, which cannot be blocked and must be dodged.

## Open
- Room 9.
- Which of yellow and blue is the raptor, and the dino shapes (author's art).
- The timing window of the double-height swipe.
- Levels per world.
- The gesture budget once dash is decided (max four on iOS).
- Handheld controller position (below or at the sides) is undecided and depends on the available screen and printed grip tests.
- The no-kill rule is revisited as worlds and levels are added.

## Proposed stories (not yet filed as issues)
1. **Dino bounce** (see [feature 004](004-enemies-and-combat.md)).
2. **Double-height jump** from a bounce.
3. **Red dino contact and lunge** (side hurts, top safe).
4. **Artifact pieces and exit gate.**
5. **Level 1 blockout** (rooms 1-8).
