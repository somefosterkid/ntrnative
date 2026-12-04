#ifndef POKEHEARTGOLD_UNK_02069F48_H
#define POKEHEARTGOLD_UNK_02069F48_H

#include "global.h"

struct LocalMapObject;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s16 unk_04;
    u16 unk_06;
#if defined(SDK_PORT) || defined(NONMATCHING)
    u32 unk_08; // the LocalMapObject followed, as a DS address (PortHg_DsAddr): saved with the map object (unkD8 buffer)
#else
    struct LocalMapObject *unk_08;
#endif
} UnkStruct_02069F48;

#endif // POKEHEARTGOLD_UNK_02069F48_H
