# PRD 001: Nightlight vision

Status: draft, awaiting human review
Date: 2026-11-28

## One-liner
A calm, night-themed 2D platformer in the spirit of Dangerous Dave, Mario and Rayman: tight, fun, nostalgic play with minimalist moonlit visuals, no ads, no pressure.

## Why
Most phone games are loud, bright, and monetized. Nightlight is the opposite: a proper, replayable video game from the player's childhood, tuned so it is pleasant to play late in the evening. "Bedtime" describes the mood (dim, quiet, forgiving), not a slow simulation or a sleep timer.

## Players and platforms
- Primary: the author and people like them, playing on iPhone, in bed or on the couch, in the evening.
- Later: a custom handheld with a D-pad and four action buttons (A/B/X/Y).
- Same game on both: the core takes one abstract input (4 directions + 4 buttons) and platforms map to it.

## Game loop
Play a **level** (target 10-20 minutes): run and jump through a side-scrolling stage, collect items (Dave-style), stomp or avoid enemies (Mario-style), flow through fluid movement (Rayman-style), and reach the exit. Finishing awards **1-3 stars**, then the player picks the next level. The player can end a level at any time (pause, quit to level select) without penalty.

## Goals and progression
- Level-based, with a level select screen.
- Stars per level, not time- or death-based:
  - 1 star: reach the exit.
  - 2 stars: also collect all items.
  - 3 stars: also find the hidden secret.
- No lives, no game over. A hazard or enemy hit means a quick respawn at the last checkpoint.
- Progress (stars per level) persists.

## Input
- The core consumes `Input { dpad: 4 directions, buttons: A, B, X, Y }`.
- Handheld: physical D-pad and buttons map 1:1.
- iOS: **no visible on-screen buttons**. Touch gestures, limited to 4 so they map to A/B/X/Y, plus some form of movement/navigation. Exact scheme is an open question and needs a prototype and an ADR (see Open questions). External MFi/Bluetooth controllers should also work.
- Game design must therefore need only: move left/right, jump, and at most 3 more actions.

## Look and sound
- Minimalist, flat shapes. Default palette: dim, low-contrast, moonlit.
- A **high-contrast / daytime option** for playing in bright light. Palette is data, selectable in settings.
- Music is composed by the author; the project supplies a way to load and loop tracks and keeps volume levels gentle. Sound effects are soft.

## Bedtime constraints (what "bedtime" still means)
Kept:
- No flashing or strobing; no sudden loud sounds.
- Pause and resume anywhere; app backgrounding pauses automatically.
- Forgiving: no lives, generous checkpoints, instant respawn.
- No ads, no monetization, no timers or pressure mechanics.

Changed from the original CLAUDE.md (updated in this PR):
- "One-handed play" dropped as a hard rule; it fits neither a D-pad + 4-button handheld nor a platformer. iOS has no on-screen buttons instead.
- "Sessions are short" became "levels target 10-20 minutes and can be exited at any time".

## Architecture fit (ADR-0001)
- `core/`: fixed-timestep `update(input)`, deterministic, no heap in the hot loop. Platformer needs: tilemap collision, entities in fixed-size pools, level data loaded from static data.
- Level data format must be loadable without dynamic allocation in the hot loop and be buildable on the handheld.
- `platform/`: rendering, audio, touch/controller input, persistence. Shell choice stays open (ADR-0002).

## Success criteria
- A full playable level (about 10 minutes) runs on iOS simulator/device and desktop.
- Core logic has Linux CI tests, including determinism (same seed + input log gives same state).
- The author finds it fun to replay at night.

## Non-goals
- Multiplayer, online features, leaderboards, accounts, IAP, ads.
- Procedural or user-generated levels (for now).
- Android (for now).

## Open questions
1. iOS gesture scheme: how do 4 gestures map to A/B/X/Y, and how is left/right movement done without buttons (hold-side-of-screen, virtual stick that appears on touch, tilt)? Needs a prototype; decision in an ADR.
2. Does the core use fixed-point or float math? (Determinism and the handheld's lack of an FPU matter.) Needs an ADR.
3. What are the four actions beyond move/jump (e.g. run, attack, interact)? Decide with the movement prototype.
4. Resolution and art pipeline for minimalist visuals (vector shapes vs low-res pixel tiles).
5. Level authoring format and tool.
6. Music format on the handheld vs iOS.

## Story, art and level design (author-led, to be defined)
- **Story:** the author decides. No story is written by agents. Brainstorming is welcome on request, and its output is options only until the author picks. Tracked in `docs/features/009-story-art-levels.md`.
- **Art:** minimalist, flat, night palette; style and pipeline undecided (open question 4).
- **Level patterns:** how levels teach, escalate and relax (intro, teach a mechanic, twist, breather, finale) is undecided; first the movement prototype must feel good.

## Engine
Decision (author, 2026-11-28): the handheld is a microcontroller board, so the C++ core stays and no off-the-shelf engine is used. No off-the-shelf game engine is planned. ADR-0001 chose a portable C++ core because the handheld (RP2040/RP2350/ESP32 class) cannot run Unity or Godot. A platformer's needs (tilemap, AABB, entity pools) are small. The shell (ADR-0002) is a thin SDL3 or SpriteKit layer for drawing, audio and input. Revisit only if the handheld is dropped or the core proves too costly to build.

## Features
See `docs/features/`:
1. 001-core-skeleton
2. 002-platformer-movement
3. 003-levels-and-goals
4. 004-enemies-and-stomp
5. 005-input-mapping
6. 006-platform-shell
7. 007-look-and-audio
8. 008-save-and-pause
9. 009-story-art-levels
