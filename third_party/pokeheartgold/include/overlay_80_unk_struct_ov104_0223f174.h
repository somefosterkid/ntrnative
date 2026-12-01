#ifndef POKEHEARTGOLD_OVERLAY_80_UNK_STRUCT_OV104_0223F174_H
#define POKEHEARTGOLD_OVERLAY_80_UNK_STRUCT_OV104_0223F174_H

#include "global.h"

#include "overlay_07_bg_scroll_context.h"

typedef struct UnkStruct_ov104_0223F1B4 {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u32 unk_08;
    u32 unk_0C;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u16 unk_16;
    u32 unk_18;
    u32 unk_1C;
} UnkStruct_ov104_0223F1B4;

// The 0x3024-byte two-buffer BG scroll context allocated by ov80_0223B544 (freed by ov80_0223B5E8).
typedef struct UnkStruct_ov104_0223F174_t {
    VBlankDMAController dmaController;
    BufferManager *bufferManager;
    UnkStruct_ov104_0223F1B4 unk_20[192];
    UnkStruct_ov104_0223F1B4 unk_1820[192];
    void *unk_3020;
} UnkStruct_ov104_0223F174;

// sizeof(UnkStruct_ov104_0223F174) == 0x3024

#endif // POKEHEARTGOLD_OVERLAY_80_UNK_STRUCT_OV104_0223F174_H
