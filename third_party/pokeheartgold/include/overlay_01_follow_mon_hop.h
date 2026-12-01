#ifndef POKEHEARTGOLD_OVERLAY_01_FOLLOW_MON_HOP_H
#define POKEHEARTGOLD_OVERLAY_01_FOLLOW_MON_HOP_H

#include "global.h"

// Environment of the follow-mon hop task (ov01_02205AEC allocates it, ov01_02205B14 runs it, ov01_02205CF0 sets facingEast), DS size 0x48.
typedef struct FollowMonHopEnv {
    u8 state;
    u8 step;
    u8 timer;
    u8 moveIdx;
    u8 unused_04[0x40];
    s32 facingEast;
} FollowMonHopEnv;

#endif
