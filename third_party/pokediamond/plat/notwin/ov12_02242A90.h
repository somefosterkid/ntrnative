/* o12d: D/P layout of the result-screen work used by the contestant icon setup (Platinum UnkStruct_ov17_0224FCA0);
   only the fields used here are typed. */
#ifndef DP_NOTWIN_OV12_02242A90_H
#define DP_NOTWIN_OV12_02242A90_H

#include "palette.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

typedef struct UnkStruct_ov12_02242A90_1 {
    struct Pokemon *unk_00[4];
} UnkStruct_ov12_02242A90_1;

typedef struct UnkStruct_ov12_02242A90_2 {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov12_02242A90_2;

typedef struct UnkStruct_ov12_02242A90 {
    UnkStruct_ov12_02242A90_1 *unk_00;
    u8 unk_04[0x28 - 0x04];
    SpriteSystem *unk_28;
    SpriteManager *unk_2C;
    u8 unk_30[0xD0 - 0x30];
    PaletteData *unk_D0;
    u8 unk_D4[0x134 - 0xD4];
    SysTask *unk_134;
    ManagedSprite *unk_138[4];
    u8 unk_148[0x3CC - 0x148];
    u8 unk_3CC[4];
} UnkStruct_ov12_02242A90;

#endif
