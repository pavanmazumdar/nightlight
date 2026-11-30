// C view of core/ for the Swift shell. Units are tiles (16 px), y grows downwards.
// One game at a time; call nl_start before anything else.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { float x, y, w, h; } NLRect;
typedef struct { NLRect box; float vx, vy; bool on_ground; int invulnerable; } NLPlayer;
typedef struct { bool active; NLRect box; bool facing_right, squished; } NLEnemy;
typedef struct { NLRect box; bool collected; } NLCoin;
typedef enum { NLTileEmpty, NLTileSolid, NLTileOneWay } NLTile;

void nl_start(void);
// bits: 0 up, 1 down, 2 left, 3 right, 4 A, 5 B, 6 X, 7 Y
void nl_step(uint8_t bits);  // one 60 Hz tick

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
NLRect nl_checkpoint(int index);  // its cell
bool nl_complete(void);

#ifdef __cplusplus
}
#endif
