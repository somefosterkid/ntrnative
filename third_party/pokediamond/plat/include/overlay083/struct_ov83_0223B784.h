#ifndef POKEPLATINUM_STRUCT_OV83_0223B784_H
#define POKEPLATINUM_STRUCT_OV83_0223B784_H

#include "overlay083/struct_ov83_0223D4CC_decl.h"
#include "overlay083/struct_ov83_0223D784.h"
#include "overlay083/struct_ov83_0223D95C.h"
#include "overlay083/struct_ov83_0223DB30.h"
#include "overlay083/struct_ov83_0223DEA0.h"
#include "overlay083/struct_ov83_0223E138.h"
#include "overlay083/struct_ov83_0223E244.h"
#include "overlay083/struct_ov83_0223E340.h"
#include "overlay083/struct_ov83_0223E5C0.h"
#include "overlay083/struct_ov83_0223E824.h"
#include "overlay083/struct_ov83_0223ED3C.h"
#include "overlay083/struct_ov83_0223F29C.h"
#include "overlay083/struct_ov83_0223F4AC.h"
#include "overlay083/struct_ov83_0223F770.h"
#include "overlay083/struct_ov83_0223F7A4.h"
#include "overlay083/struct_ov83_0223F820.h"
#include "overlay083/struct_ov83_0223FDB0.h"
#include "overlay083/struct_ov83_0223FE50.h"

#include "bg_window.h"
#include "software_sprite.h"

typedef struct {
    enum HeapID heapID;
    BOOL unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    BOOL unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
    u8 unk_1B;
    int unk_1C;
    BgConfig *unk_20;
    int unk_24;
    int unk_28;
    UnkStruct_ov83_0223D784 unk_2C;
    UnkStruct_ov83_0223D95C unk_1CC[6];
    BOOL unk_31C;
    SoftwareSpriteManager *unk_320;
    u32 unk_324;
    u32 unk_328;
    BOOL unk_32C;
    BOOL unk_330;
    UnkStruct_ov83_0223F820 unk_334;
    UnkStruct_ov83_0223FDB0 unk_34C;
    u32 unk_3B4;
    s32 unk_3B8;
    u32 unk_3BC;
    UnkStruct_ov83_0223DB30 unk_3C0;
    UnkStruct_ov83_0223E138 unk_5B0;
    UnkStruct_ov83_0223E244 unk_5E4;
    UnkStruct_ov83_0223E244 unk_5F0;
    UnkStruct_ov83_0223E244 unk_5FC;
    UnkStruct_ov83_0223E340 unk_608;
    UnkStruct_ov83_0223E5C0 unk_680;
    UnkStruct_ov83_0223E824 unk_6A0;
    UnkStruct_ov83_0223ED3C unk_6D8;
    UnkStruct_ov83_0223F29C unk_AEC;
    UnkStruct_ov83_0223F4AC unk_B6C;
    UnkStruct_ov83_0223F770 unk_1478;
    UnkStruct_ov83_0223F7A4 unk_1480;
    int unk_1488;
    UnkStruct_ov83_0223D4CC *unk_148C;
    int unk_1490;
    UnkStruct_ov83_0223FE50 unk_1494;
    UnkStruct_ov83_0223DEA0 unk_15E0;
    u16 unk_1654;
    u32 unk_1658;
    u16 unk_165C[5];
    u16 unk_1666;
} UnkStruct_ov83_0223B784;
#ifndef __LP64__ // D/P DS layout from the twin asm (tools/dp/structalign.py); 64-bit hosts lay pointers out wider
typedef char UnkStruct_ov83_0223B784_dp_heapID[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->heapID == 0x0 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_0C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_0C == 0xC ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_1C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_1C == 0x1C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_20[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_20 == 0x20 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_24[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_24 == 0x24 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_2C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_2C == 0x2C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_1CC[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_1CC == 0x168 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_324[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_324 == 0x2C0 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_328[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_328 == 0x2C4 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_32C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_32C == 0x2C8 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_330[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_330 == 0x2CC ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_334[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_334 == 0x2D0 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_34C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_34C == 0x2E8 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_3B8[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_3B8 == 0x354 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_3C0[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_3C0 == 0x35C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_5B0[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_5B0 == 0x54C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_5E4[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_5E4 == 0x580 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_5F0[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_5F0 == 0x58C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_5FC[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_5FC == 0x598 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_608[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_608 == 0x5A4 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_680[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_680 == 0x61C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_6A0[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_6A0 == 0x63C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_6D8[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_6D8 == 0x670 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_AEC[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_AEC == 0xA84 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_B6C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_B6C == 0xB04 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_1480[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_1480 == 0x1418 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_1488[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_1488 == 0x1420 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_148C[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_148C == 0x1424 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_1490[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_1490 == 0x1428 ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_1494[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_1494 == 0x142C ? 1 : -1];
typedef char UnkStruct_ov83_0223B784_dp_unk_15E0[(unsigned long)&((UnkStruct_ov83_0223B784 *)0)->unk_15E0 == 0x1574 ? 1 : -1];
#endif

#endif // POKEPLATINUM_STRUCT_OV83_0223B784_H
