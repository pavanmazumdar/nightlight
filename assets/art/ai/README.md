# Placeholder art (not final)

Generated 2026-11-29. Tool-generated pixel placeholders, drawn as palette grids in `tools/gen_placeholders.py` (agent-made, no image generator). Regenerate with:

    python3 tools/gen_placeholders.py assets/art/ai   # needs Pillow

Replace any file by adding one with the same name in `assets/art/original/`. Nothing here ships without author approval.

`world1_enemy_smalldino_squashed_01` is the stomped dino, awaiting the author's review.

## World 1 scenery (placeholders)

The `world1_tile_*` and `world1_bg_*` files are placeholders for the author's tileset and backgrounds. Regenerate with:

    python3 tools/gen_world1_scenery.py assets/art/ai   # needs Pillow

- Ground: `world1_tile_ground_top_01`, `world1_tile_ground_fill_01`; ends of the surface: `world1_tile_ground_left_01`, `world1_tile_ground_right_01`; walls below the ends: `world1_tile_ground_side_left_01`, `world1_tile_ground_side_right_01`.
- Floating platform: `world1_tile_platform_left_01`, `world1_tile_platform_mid_01`, `world1_tile_platform_right_01`.
- Objects: `world1_tile_spikes_01`, `world1_tile_pit_spikes_01` (pit spikes, awaiting the author's review), `world1_tile_checkpoint_off_01`, `world1_tile_checkpoint_on_01`, `world1_tile_exit_01`.
- Parallax layers, back to front: `world1_bg_far_01` (includes the sky), `world1_bg_near_01`, `world1_bg_trees_01`.

## Hero frames (agent-made placeholders)

`world1_hero_idle_02`, `run_01`–`run_06`, `jump_01`, `fall_01`, `land_01` and `hurt_01`, derived from the author's idle original by `tools/gen_hero_frames.py`:

    python3 tools/gen_hero_frames.py assets/art/ai   # needs Pillow

## App icon

`ios/Assets.xcassets` holds the iOS app icon: the author's hero idle frame on the sky colour, made by `tools/gen_app_icon.py`.
