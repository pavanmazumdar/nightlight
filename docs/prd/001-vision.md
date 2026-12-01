# PRD 001: Nightlight

Status: draft

## Summary
Nightlight is a 2D puzzle-platformer combining Dangerous Dave (collect and exit), Mario (stomp, discrete levels), Rayman and Prince of Persia (traps, puzzles, loose story): tight controls, minimalist visuals. It is a complete, fun game with no ads, no monetization and no engagement tricks.

## Platforms
- iOS first.
- Later, a custom handheld built on a microcontroller board with a D-pad and A/B/X/Y buttons.

## Game
- **Structure:** worlds of 5 levels (1-1 to 1-5), each level a set of connected rooms of about 12 minutes. Each world is a time period with its own loose story and ends with a boss. Levels can be exited at any time.
- **Verbs:** move, jump, attack, interact, collect. Some enemies are stomped, others need the attack. Traps and puzzles are part of the rooms. No double jump.
- **Level types in a world:** intro, combat, escape (a pursuer or timer), puzzle (no enemies, no danger to lives) and boss.
- **Coins:** collected for the rating. There is no shop or currency.
- **Artifacts:** hidden in each world. Finding one unlocks the boss, and using it powers the time machine to the next world. Artifacts also increase health.
- **Progression:** the boss is available only with the world's artifact and a minimum number of coins. Beating the boss and powering the machine moves the player to the next world. Extra coins at the end of a world can grant extra lives.
- **Health:** 3 hearts in one shared pool, with no separate lives. A hit from a small dino or a floor spike costs 1/3 heart, from a medium one (raptor) 1/2, from a big one (T-rex) 1 heart, and play goes on. A spike pit or bottomless abyss costs 1/3 heart and returns the player to the ledge they fell from.
- **Game over:** losing all hearts. The player restarts at the last checkpoint with 3 hearts and keeps their coins. Boss levels restart the fight, and escape levels reset the timer.
- **Stars:** 1 for reaching the exit, 2 for also collecting every coin, 3 for also finding the hidden secret without a game over.
- **Progress:** stars, coins, artifacts and world progress persist. The game pauses and resumes anywhere.

## Scope
- First release goal: world 1 (Jurassic), 5 levels.
- Target: 6 worlds, 30 levels, about 6 hours. Later up to 10 worlds.

## Input
- The core takes 4 directions and buttons A, B, X, Y: jump, attack, interact, and one spare.
- Handheld: physical controls map directly.
- iOS: no on-screen buttons except two movement arrows, which appear under the thumb on the left half and fade after release; tap or hold one to move. On the right half, swipe up jumps, tap attacks, and tap interacts when something is in range. Controller support too.

## Look and sound
- Pixel art with a light pastel palette (tentative). Each world has its own palette; the Jurassic uses a peach dusk palette.
- Two palette modes: pastel (default) and high-contrast. Palettes are data, switched in settings.
- No flashing or strobing; no sudden loud sounds.
- Music and the original drawing of each character, enemy, boss, tileset, background, the time machine and artifacts are made by the author. Agents may derive the other animation frames of a character, enemy or boss from the author's original, by script, and make labeled stock art, placeholders and filler. Agent-made art lives in `assets/art/ai/` and the author's replaces it by file name. Nothing ships without author approval.

## Story
The player invents a time machine (or finds a wormhole) and is sent back in time. It breaks, and they land in a new era at the end of each world, collecting artifacts to power it and get home. World 1 is the Jurassic. The author writes the details (see feature 009).

## Architecture
- Custom portable C++20 core with no off-the-shelf engine (ADR-0001). The handheld is a microcontroller, which rules out engines such as Unity and Godot.
- Core needs: tilemap collision, fixed-size entity pools, static level data.
- Platform shells draw, play audio, read input and persist progress (ADR-0002).

## Success criteria
- One full level plays on iOS and desktop.
- Core tests run on Linux CI, including determinism (same seed and input log give the same state).

## Non-goals
Multiplayer, online features, accounts, in-app purchases, ads, user-generated levels, Android.

## Open questions
1. iOS movement scheme (left-side touch to prototype).
2. Decided: fixed-point Q16.16 in the core (ADR-0003).
3. Art pipeline: first version is native pixel art (Pixaki, 16×16 tiles, 320×180 screen; see the art guide). Open: vector or raster for later art, and how it renders on both platforms (handheld spike).
4. Decided: levels are rooms written as text rows in C++ source, no editor (ADR-0004).
5. Music format per platform.
6. Handheld board (tentative: RP2350).
7. Checkpoint density, and the coin minimums per world.
8. Decided for now: the camera scrolls freely across rooms. A per-level room-at-a-time mode is open until there are puzzle rooms.
9. Artifact count: one per world hidden in levels 1-4, or one per level.
10. Eras after the Jurassic (author).

## Features
See `docs/features/` (001 core skeleton through 009 story, art and levels).
