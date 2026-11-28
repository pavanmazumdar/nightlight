# Feature 008: Save and pause

PRD: [001-vision](../prd/001-vision.md)

## Outcome
Pause and resume anywhere, and persistent star progress.

## Proposed stories (not yet filed as issues)
1. **Pause state in the core** (update is a no-op while paused; tested).
2. **Serialize progress** (stars per level) to a fixed-size blob in the core, with tests.
3. **Persistence in the shell** (iOS storage) and auto-pause on backgrounding.
4. **Resume mid-level** (snapshot of core state).
