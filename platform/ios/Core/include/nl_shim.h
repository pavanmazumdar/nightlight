// C view of core/ for the Swift shell. Units are tiles (16 px), y grows downwards.
// One game at a time; call nl_start before anything else.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { float x, y, w, h; } NLRect;
// Same order as animation.hpp.
typedef enum { NLPoseIdle, NLPoseRun, NLPoseJump, NLPoseFall, NLPoseLand, NLPoseHurt } NLPose;
typedef enum { NLLoopHeroIdle, NLLoopHeroRun, NLLoopDinoWalk, NLLoopCoinSpin } NLLoop;
typedef struct { NLRect box; float vx, vy; bool on_ground; NLPose pose; bool facing_right; } NLPlayer;
typedef struct { bool active; NLRect box; bool facing_right; } NLEnemy;
typedef struct { NLRect box; bool collected; } NLCoin;
// Same order as the core's Tile.
typedef enum { NLTileEmpty, NLTileSolid, NLTileOneWay, NLTileFloorSpike, NLTilePitSpike } NLTile;
typedef struct { bool visible; float x, y; } NLMover;  // the left/right pair, in screen points
typedef struct { NLRect box; bool active; } NLCheckpoint;

void nl_start(void);
// Input bits: 0 up, 1 down, 2 left, 3 right, 4 A, 5 B, 6 X, 7 Y
void nl_step(uint8_t bits);  // one 60 Hz tick
// Once per display frame: `now` in seconds, `held` from keys and controller. Runs the ticks due,
// adding touch input.
void nl_advance(double now, uint8_t held);

// Spike #42: easier jump swipe and dino double-bounce window. Kept across nl_start.
void nl_set_easy_jump(bool easy);

// The game stays frozen until a new touch, key or button; that press does nothing else.
void nl_pause(void);

// Touches in screen points, y downwards. `id` tells fingers apart.
void nl_touch_began(int id, float x, float y, float screen_width);
void nl_touch_moved(int id, float x, float y);
void nl_touch_ended(int id);
NLMover nl_mover(void);

// Writes the path of art file `name` under `root`: original/ wins over ai/. False if neither has it.
bool nl_resolve_art(const char* root, const char* name, char* out, int capacity);

int nl_width(void);
int nl_height(void);
NLTile nl_tile(int x, int y);
NLRect nl_camera(void);  // the 320x180 view
NLPlayer nl_player(void);
int nl_enemy_capacity(void);
NLEnemy nl_enemy(int index);
int nl_coin_count(void);
NLCoin nl_coin(int index);
NLRect nl_exit(void);
int nl_checkpoint_count(void);
NLCheckpoint nl_checkpoint(int index);
bool nl_complete(void);
void nl_set_calm_animation(bool calm);  // kept across nl_start
int nl_frame(NLLoop loop, int frame_count);  // current frame index, from 0

#ifdef __cplusplus
}
#endif
