# Art guide

Status: draft. Scope: world 1, Jurassic.

## Style
First version: native pixel art, drawn in Pixaki. Vector or raster for later art is open (PRD question 3).
Dark colored outline, flat shading (about 3 tones per color), no gradients. Light pastel palette per world; the Jurassic uses peach dusk. A high-contrast palette is a second mode.

## Roles
- **Author:** draws the original of every character, enemy, boss, tileset, background, the time machine and artifacts. Their art in `assets/art/original/` always wins over agent art.
- **Agents (labeled, author approves):** once the author has drawn the original of a character, enemy or boss, derive its other animation frames (idle, run, jump, attack, sleep...) from it, in the same style, by script, into `assets/art/ai/`. Also stock and prop art (crates, rocks, bushes, signs, coins, UI icons), recolors, parallax filler and placeholders.

## Format
- Logical screen 320×180, tile 16×16, a room about 20×12 tiles. Pixaki canvas max is 160×160.
- Draw at native size and export transparent PNG. Scale only by whole numbers.
- One PNG per frame, named `world1_<subject>_<state>_<nn>.png`, for example `world1_hero_run_01.png`.
- Palette: pick colors from one shared swatch per world. Do not use colors outside it, so recoloring works.
- AI and placeholder art lives in `assets/art/ai/`; the author's lives in `assets/art/original/`. Same file name in `original/` replaces the `ai/` file (`platform/art_lookup.hpp`).
- Sprite size and anchor are fixed per subject, so a replacement is a file drop. The anchor is the bottom center of the cell.
- Source files (Pixaki projects) stay out of the repo (it is public).

### Sizes
| Subject | Size |
|---|---|
| Hero | up to 16×28 |
| Small dino | 16×16 |
| Raptor | 32×20 |
| Large dino | 32×32 |
| T-rex boss | 80×48 |
| Tile | 16×16 |
| Small pickups | 8×8 |
| Background layer | 320×180, tileable horizontally |

Hero frames sit in a 32×32 cell, so attack and ledge poses have room.

The hero's collision box is 12×26 px. It is a core value (`core/player.hpp`), not part of the art.

## Jurassic checklist

### Hero (shared by all worlds)
Frame counts are tentative; fewer is fine.

| State | Frames |
|---|---|
| idle | 2 |
| run | 6 |
| jump up, fall, land | 1 each |
| ledge hang, climb | 1, 3 |
| attack | undecided (block comes in level 2) |
| hurt, defeat | 1, 3 |

### Enemies
| Enemy | Role | States |
|---|---|---|
| Small dino | bounce | walk 4 |
| Large dino | open | walk 4, attack 3, hurt 1 |
| Raptor | escape pursuer | run 4 |

### Boss: T-rex
idle 2, walk 4, attack 3, hurt 1, defeat 3. Phases reuse these with a palette change.

### Tileset (one sheet)
Ground top, ground fill, left and right edges, floating platform (3 pieces), wall, ledge-grab edge, spikes, collapsing floor (2 states), gate (open, closed), switch (off, on), pressure plate, checkpoint (off, on), level exit.

### Background
Three parallax layers: far hills, near hills, foreground trees. Each 180 px tall, at least 320 px wide, tileable horizontally.

### Pickups and objects
Coin (4-frame spin), artifact, extra life, time machine (idle, powered).

### Interface (tool-made filler, author approves)
Life bars, coin counter, stars (empty and full), pause icon.

## Reuse rules
- Enemy and tile variants for later worlds are recolors of these. Draw new only when the shape changes.
- Do not paint scene-specific details into tiles. One tile must work in every room.
