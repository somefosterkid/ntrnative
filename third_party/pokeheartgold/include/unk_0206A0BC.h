#ifndef POKEHEARTGOLD_UNK_0206A0BC_H
#define POKEHEARTGOLD_UNK_0206A0BC_H

#include "global.h"

struct OverworldAnimManager;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
#if defined(SDK_PORT) || defined(NONMATCHING)
    u32 unk_04; // an OverworldAnimManager, as a DS address (PortHg_DsAddr): saved with the map object (unkD8 buffer)
#else
    struct OverworldAnimManager *unk_04;
#endif
} UnkStruct_0206A0BC;

#endif // POKEHEARTGOLD_UNK_0206A0BC_H
