# PRD 001: Nightlight

Status: draft

## Summary
Nightlight is a 2D platformer in the spirit of Dangerous Dave, Mario and Rayman: tight controls, collectibles, stompable enemies, fluid movement, minimalist visuals. It is a complete, fun game with no ads, no monetization and no engagement tricks.

## Platforms
- iOS first.
- Later, a custom handheld built on a microcontroller board with a D-pad and A/B/X/Y buttons.

## Game
- **Levels:** side-scrolling, 10-20 minutes each, chosen from a level select screen. A level can be exited at any time.
- **Verbs:** run, jump, stomp enemies, collect items, reach the exit. Up to four action inputs in total.
- **Stars:** 1 for reaching the exit, 2 for also collecting every item, 3 for also finding the hidden secret.
- **Failure:** no lives and no game over. A hit respawns the player at the last checkpoint.
- **Progress:** stars per level persist. The game pauses and resumes anywhere.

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
3. The four actions beyond move and jump.
4. Art pipeline (vector shapes or pixel tiles) and resolution.
5. Level format and authoring tool.
6. Music format per platform.
7. Handheld board choice (RP2040, RP2350 or ESP32).

## Features
1. [Core skeleton](../features/001-core-skeleton.md)
2. [Platformer movement](../features/002-platformer-movement.md)
3. [Levels and goals](../features/003-levels-and-goals.md)
4. [Enemies and stomp](../features/004-enemies-and-stomp.md)
5. [Input mapping](../features/005-input-mapping.md)
6. [Platform shell](../features/006-platform-shell.md)
7. [Look and audio](../features/007-look-and-audio.md)
8. [Save and pause](../features/008-save-and-pause.md)
9. [Story, art and levels](../features/009-story-art-levels.md)
