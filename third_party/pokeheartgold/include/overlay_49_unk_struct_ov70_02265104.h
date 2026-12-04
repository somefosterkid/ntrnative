#ifndef POKEHEARTGOLD_OVERLAY_49_UNK_STRUCT_OV70_02265104_H
#define POKEHEARTGOLD_OVERLAY_49_UNK_STRUCT_OV70_02265104_H

#include <stddef.h>
#include "global.h"
#include "overlay_49_unk_struct_ov70_02263270.h"

struct UnkStruct_ov70_0225CC54_t;

// Per-player Wi-Fi Plaza list-menu work, allocated 0x18 bytes by ov49_0225EF40 in ov49_02260E2C.
typedef struct UnkStruct_ov70_02265104 {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    s16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
    struct UnkStruct_ov70_0225CC54_t *unk_0C;
    UnkStruct_ov70_02263270 unk_10;
} UnkStruct_ov70_02265104;

#ifdef __MWERKS__
typedef char UnkStruct_ov70_02265104_unk_0C_check[(offsetof(UnkStruct_ov70_02265104, unk_0C) == 0xC) ? 1 : -1];
typedef char UnkStruct_ov70_02265104_unk_10_check[(offsetof(UnkStruct_ov70_02265104, unk_10) == 0x10) ? 1 : -1];
typedef char UnkStruct_ov70_02265104_size_check[(sizeof(UnkStruct_ov70_02265104) == 0x18) ? 1 : -1];
#endif

#endif // POKEHEARTGOLD_OVERLAY_49_UNK_STRUCT_OV70_02265104_H
