# Feature 006: Platform shell

PRD: [001-vision](../prd/001-vision.md) · ADR: [0002](../adr/0002-shell-choice.md)

## Outcome
A thin shell that draws the core's state, plays audio, and feeds input, first on desktop/iOS.

## Proposed stories (not yet filed as issues)
1. **Spike: SDL3 vs Swift/SpriteKit** (timeboxed; accepts or rejects ADR-0002).
2. **Desktop shell** that runs the core loop at a fixed timestep and draws rectangles.
3. **iOS shell** that runs on the simulator.
