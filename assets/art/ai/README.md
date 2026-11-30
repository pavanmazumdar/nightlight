# Placeholder art (not final)

Generated 2026-11-29. Tool-generated pixel placeholders, drawn as palette grids in `tools/gen_placeholders.py` (agent-made, no image generator). Regenerate with:

    python3 tools/gen_placeholders.py assets/art/ai   # needs Pillow

Replace any file by adding one with the same name in `assets/art/original/`. Nothing here ships without author approval.

## Hero frames (agent-made placeholders)

`world1_hero_idle_02`, `run_01`–`run_06`, `jump_01`, `fall_01`, `land_01` and `hurt_01`, derived from the author's idle original by `tools/gen_hero_frames.py`:

    python3 tools/gen_hero_frames.py assets/art/ai   # needs Pillow
