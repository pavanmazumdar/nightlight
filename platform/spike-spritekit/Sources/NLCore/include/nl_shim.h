// THROWAWAY spike (story #16): C view of core/ for Swift.
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { float x, y, w, h; } NLRect;  // tile units

void nl_reset(uint64_t seed);
// bits: 0 up, 1 down, 2 left, 3 right, 4 A, 5 B, 6 X, 7 Y (same order as the core's input hash)
void nl_step(uint8_t bits);
NLRect nl_player(void);
int nl_tile(int x, int y);  // 0 empty, 1 solid, 2 one-way
uint64_t nl_tick(void);
uint64_t nl_hash(void);

#ifdef __cplusplus
}
#endif
