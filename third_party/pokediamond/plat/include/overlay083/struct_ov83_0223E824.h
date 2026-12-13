#ifndef POKEPLATINUM_STRUCT_OV83_0223E824_H
#define POKEPLATINUM_STRUCT_OV83_0223E824_H

#include "overlay083/struct_ov83_0223DEA0.h"
#include "overlay083/struct_ov83_0223FE50.h"

#include "bg_window.h"
#include "sys_task_manager.h"

typedef struct {
    int unk_00;
    BgConfig *unk_04;
    Window *unk_08[4];
    int unk_18;
    UnkStruct_ov83_0223DEA0 *unk_1C;
    int unk_20;
    UnkStruct_ov83_0223FE50 *unk_24;
    BOOL unk_28;
    SysTask *unk_2C;
    int unk_30;
    // D/P: no wait dial pointer (Platinum's void *unk_34); D/P size 0x34 (ov73_021DA210 memset)
} UnkStruct_ov83_0223E824;
#ifndef __LP64__ // D/P DS layout from the twin asm (tools/dp/structalign.py); 64-bit hosts lay pointers out wider
typedef char UnkStruct_ov83_0223E824_dp_unk_00[(unsigned long)&((UnkStruct_ov83_0223E824 *)0)->unk_00 == 0x0 ? 1 : -1];
typedef char UnkStruct_ov83_0223E824_dp_unk_04[(unsigned long)&((UnkStruct_ov83_0223E824 *)0)->unk_04 == 0x4 ? 1 : -1];
typedef char UnkStruct_ov83_0223E824_dp_unk_08[(unsigned long)&((UnkStruct_ov83_0223E824 *)0)->unk_08 == 0x8 ? 1 : -1];
typedef char UnkStruct_ov83_0223E824_dp_unk_2C[(unsigned long)&((UnkStruct_ov83_0223E824 *)0)->unk_2C == 0x2C ? 1 : -1];
typedef char UnkStruct_ov83_0223E824_dp_unk_30[(unsigned long)&((UnkStruct_ov83_0223E824 *)0)->unk_30 == 0x30 ? 1 : -1];
typedef char UnkStruct_ov83_0223E824_dp_size[sizeof(UnkStruct_ov83_0223E824) == 0x34 ? 1 : -1];
#endif

#endif // POKEPLATINUM_STRUCT_OV83_0223E824_H
