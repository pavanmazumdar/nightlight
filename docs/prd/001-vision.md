# PRD 001: Nightlight

Status: draft

## Summary
Nightlight is a 2D puzzle-platformer combining Dangerous Dave (collect and exit), Mario (stomp, discrete levels), Rayman (fluid movement) and Prince of Persia (traps, puzzles, loose story): tight controls, minimalist visuals. It is a complete, fun game with no ads, no monetization and no engagement tricks.

## Platforms
- iOS first.
- Later, a custom handheld built on a microcontroller board with a D-pad and A/B/X/Y buttons.

## Game
- **Structure:** worlds of levels (1-1, 1-2, ...). Each world has its own loose story. Each level is a set of connected rooms, 10-20 minutes, and can be exited at any time.
- **Verbs:** run, jump, attack, collect, reach the exit. Some enemies are stomped, others need the attack, which makes bosses possible. Traps and puzzles are part of the rooms.
- **Level types, mixed within a world:**
  - Standard: enemies, traps, puzzles.
  - Puzzle: no enemies and no danger to lives.
  - Escape: timed, one per world.
  - Boss: lives matter most.
- **Lives:** 3 by default, each with a damage bar. Enemies and traps take a fraction of the current life. Losing a life respawns the player at the last checkpoint. Extra lives are found in rooms, and the maximum grows with progress.
- **Game over:** losing every life returns the player to the last checkpoint with lives reset. Items collected since that checkpoint are lost. Levels already beaten up to the checkpoint stay beaten. Boss levels restart the fight, and escape levels reset the timer.
- **Stars:** 1 for reaching the exit, 2 for also collecting every item, 3 for also finding the hidden secret without a game over.
- **Progress:** stars per level and world progress persist. The game pauses and resumes anywhere.

## Input
- The core takes 4 directions and buttons A, B, X, Y.
- Handheld: physical controls map directly.
- iOS: no on-screen buttons. At most four touch gestures map to A/B/X/Y, plus controller support. Scheme to be prototyped.

## Look and sound
- Minimalist, flat visuals.
- Two palettes: low-contrast (default) and high-contrast. Palettes are data, switched in settings.
- No flashing or strobing; no sudden loud sounds.
- Music is composed by the author.

## Story
Written by the author. Not yet defined (see feature 009).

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
1. iOS gesture scheme, including how movement works without buttons.
2. Fixed-point or float math in the core.
3. The two further actions beyond move, jump and attack.
4. Art pipeline (vector shapes or pixel tiles) and resolution.
5. Level format and authoring tool.
6. Music format per platform.
7. Handheld board choice (RP2040, RP2350 or ESP32).
8. How the maximum number of lives grows, and checkpoint density.
9. Room transitions: screen-by-screen or scrolling within a room.

## Features
1. [Core skeleton](../features/001-core-skeleton.md)
2. [Platformer movement](../features/002-platformer-movement.md)
3. [Levels and goals](../features/003-levels-and-goals.md)
4. [Enemies and combat](../features/004-enemies-and-combat.md)
5. [Input mapping](../features/005-input-mapping.md)
6. [Platform shell](../features/006-platform-shell.md)
7. [Look and audio](../features/007-look-and-audio.md)
8. [Save and pause](../features/008-save-and-pause.md)
9. [Story, art and levels](../features/009-story-art-levels.md)
