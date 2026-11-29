# Art guide

Status: draft. Numbers marked (tentative) are fixed by the art pipeline spike (feature 009). Scope: world 1, Jurassic.

## Style
Flat, minimalist shapes. No outlines, gradients or texture. Light pastel palette per world; the Jurassic uses peach dusk. A high-contrast palette is a second mode. See the sample page from the art style session for reference.

## Roles
- **Author:** hero, enemies, boss, tileset, background, props, pickups, time machine.
- **AI or tool (labeled, needs approval):** stock and prop art (crates, rocks, bushes, signs, coins, UI icons), recolors, tile edges, parallax filler. AI versions of identity art are placeholders only.

## Format (tentative)
- Logical screen 320×180, tile 16×16, a room about 20×12 tiles.
- Paint in Adobe Fresco at 4× (tile 64×64). Export transparent PNG, flat colors only.
- One PNG per frame, named `world1_<subject>_<state>_<nn>.png`, for example `world1_hero_run_01.png`.
- Palette: pick colors from one shared swatch per world. Do not use colors outside it, so recoloring works.
- AI and placeholder art lives in `assets/art/ai/`; the author's lives in `assets/art/original/`. Same file name in `original/` replaces the `ai/` file (`platform/art_lookup.hpp`).
- Sprite size and anchor point are fixed per subject, so a replacement is a file drop.
- Source PSD files stay out of the repo (it is public).

## Jurassic checklist

### Hero (shared by all worlds)
Frame counts are tentative; fewer is fine.

| State | Frames |
|---|---|
| idle | 2 |
| run | 6 |
| jump up, fall, land | 1 each |
| ledge hang, climb | 1, 3 |
| attack | 3 |
| hurt, defeat | 1, 3 |

### Enemies
| Enemy | Role | States |
|---|---|---|
| Small dino | stomp | walk 4, squashed 1 |
| Large dino | needs attack | walk 4, attack 3, hurt 1 |
| Raptor | escape pursuer | run 4 |

### Boss: T-rex
idle 2, walk 4, attack 3, hurt 1, defeat 3. Phases reuse these with a palette change.

### Tileset (one sheet)
Ground top, ground fill, left and right edges, floating platform (3 pieces), wall, ledge-grab edge, spikes, collapsing floor (2 states), gate (open, closed), switch (off, on), pressure plate, checkpoint (off, on), level exit.

### Background
Three parallax layers: far hills, near hills, foreground trees. Each at least 320 px wide and tileable horizontally.

### Pickups and objects
Coin (4-frame spin), artifact, extra life, time machine (idle, powered).

### Interface (tool-made filler, author approves)
Life bars, coin counter, stars (empty and full), pause icon.

## Reuse rules
- Enemy and tile variants for later worlds are recolors of these. Draw new only when the shape changes.
- Do not paint scene-specific details into tiles. One tile must work in every room.
