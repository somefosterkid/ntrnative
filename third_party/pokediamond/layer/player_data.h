#ifndef LAYER_PLAYER_DATA_H
#define LAYER_PLAYER_DATA_H

#include <nitro/types.h>

struct PlayerData {
    /* 0x00 */ u16 cyclingGear;
    /* 0x02 */ u16 runningShoes;
    /* 0x04 */ u32 playerState;
};

#endif // LAYER_PLAYER_DATA_H
