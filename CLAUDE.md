# Nightlight

A calm, night-themed 2D platformer (Dangerous Dave / Mario / Rayman spirit). iOS first, a custom handheld later. See `docs/prd/001-vision.md`.
Built with an AI-SLDC workflow: humans set direction and review, agents implement.
This is NOT a vibe-coded project: every change traces to a story, is tested, and is reviewed.

## Workflow (the loop)
1. PRD in `docs/prd/` -> Features in `docs/features/` -> Stories as GitHub Issues (template: `story`).
2. One story = one branch = one PR. Use the `/work-item <issue#>` skill.
3. The implementer posts a summary; the separate `pr-reviewer` agent reviews the PR against the story's acceptance criteria.
4. Human merges. Never push to `main`. Never merge your own PR.
5. Technical decisions get an ADR in `docs/adr/` (copy `template.md`).

## Creative decisions
Never take a creative decision without asking the author first. This covers game feel and tuning values, mechanics a story leaves open, level layout, look, art, audio, names, story and on-screen text. Ask with concrete options and wait for the answer; a "placeholder" or "default" choice counts too.

Unattended runs (the nightly loop) cannot wait for an answer. There, take the smallest reversible default, label it, and list it in the PR body under "Creative decisions to review"; the author approves or replaces it at review. Art made this way goes in `assets/art/ai/`. Story, narrative and music content is never invented, even then: skip those stories.

## Models and cost
- Sonnet for implementation, planning, and PRD work. Haiku for the `pr-reviewer` agent (cheap, fresh-context review). Never Opus, in agents, skills, or CI.
- Keep PRs small. Read only the files you need; do not scan the whole repo.

## Architecture
- `core/`: portable C++20 game logic. NO platform headers (no Apple, SDL, OS calls). Fixed-timestep
  `update(input)` producing state; deterministic (seeded RNG); no heap allocation in the hot loop.
- `platform/`: thin shells (iOS, desktop, handheld). Shell choice (SDL3 vs Swift/SpriteKit) is open: see ADR-0002.
- `tests/`: core tests must run on Linux CI.

## Code rules
- C++20, warnings as errors, no raw `new`/`delete`, prefer value types and fixed-size containers.
- Build: `cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure`
- Every story adds or updates tests. A PR with failing CI is not ready.

## Game design constraints
Low-contrast default palette with a high-contrast option; no flashing or strobing; no sudden loud sounds;
pause and resume anywhere; stakes without frustration (lives, checkpoints, some levels with no danger); no ads, monetization or engagement tricks.
Levels target 10-20 minutes and can be exited at any time.
Input: core takes 4 directions + A/B/X/Y. iOS has no on-screen buttons except two movement arrows that appear under the thumb on the left half and fade after release (max 4 gestures, plus controller support); handheld uses physical buttons.
Story, narrative and music come from the author only: never invent story content; brainstorm options only when asked.
Art: the author draws identity art (characters, enemies, bosses, per-world tilesets and backgrounds, the time machine, artifacts). Once the author has drawn the original of a character, enemy or boss, agents may derive its other animation frames (idle, run, jump, attack, sleep...) from it, in the same style, by script (`tools/`). Stock and prop art (crates, rocks, bushes, signs, coins, UI icons) may be AI-generated. After asking the author, agents may also make placeholders and tool-generated filler (recolors, parallax shapes). All agent-made and AI-generated art lives in `assets/art/ai/`, always labeled; the author's replaces it from `assets/art/original/` by file name. Nothing ships without author approval.

## Docs and structure
- Docs state decisions and current facts, not conversation history or what was ruled out. Keep them short and human-readable.
- No bloat: no speculative code, abstractions, comments or docs that don't earn their place. Prefer fewer words and fewer lines.
- Keep code organized: one clear responsibility per file and module, small files, folders that mirror the architecture.

## Repo is public
Never commit secrets, signing certs, provisioning profiles, `.env`, or API keys. No LICENSE file on purpose (all rights reserved).
