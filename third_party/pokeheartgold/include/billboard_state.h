#ifndef POKEHEARTGOLD_BILLBOARD_STATE_H
#define POKEHEARTGOLD_BILLBOARD_STATE_H

#include "global.h"

#include "billboard.h"

typedef struct UnkStruct_ov5_021ED01C {
    u16 unk_00;
    u16 unk_02;
    fx32 unk_04;
} UnkStruct_ov5_021ED01C;

typedef struct UnkStruct_ov5_021EB2EC {
    s16 unk_00;
    s8 unk_02;
    s8 unk_03;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EB2EC;

#endif // POKEHEARTGOLD_BILLBOARD_STATE_H
