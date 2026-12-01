#ifndef POKEHEARTGOLD_OVERLAY_80_02239DD0_H
#define POKEHEARTGOLD_OVERLAY_80_02239DD0_H

#include "global.h"

#include "bg_window.h"
#include "sys_task.h"

// Background that flips between two 0x10000-byte tile sets and two tilemaps, driven by ov80_02239ED8.
typedef struct UnkStruct_ov104_0223DB34 {
    SysTask *unk_00;
    BgConfig *unk_04;
    u16 unk_08[2][2048];
    u8 unk_2008[2][65536];
    u8 unk_22008;
    u8 unk_22009;
} UnkStruct_ov104_0223DB34;

#endif
