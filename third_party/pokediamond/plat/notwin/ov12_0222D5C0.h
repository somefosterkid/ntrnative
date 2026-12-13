/* w8g: D/P layout of the acting competition work struct (Platinum UnkStruct_ov17_02246F24, asm offsets) */
#ifndef DP_NOTWIN_OV12_0222D5C0_H
#define DP_NOTWIN_OV12_0222D5C0_H

#include "g3d_pipeline.h"
#include "sys_task_manager.h"
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02233A8C.h"

typedef struct UnkStruct_ActingCompetition_1648 {
    u8 unk_00[2];
    u16 unk_02;
    u8 unk_04[4];
} UnkStruct_ActingCompetition_1648;

typedef struct UnkStruct_ActingCompetition {
    struct Contest *unk_00;
    SysTask *unk_04;
    G3DPipelineBuffers *unk_08;
    UnkStruct_ov12_02233A8C unk_0C;
    u8 unk_154[0x230 - 0x154];
    u8 unk_230[0x81C - 0x230];
    void *unk_81C;
    u8 unk_820[2];
    u16 unk_822;
    u8 unk_824;
    u8 unk_825[0xC30 - 0x825];
    u8 unk_C30[0x1648 - 0xC30];
    UnkStruct_ActingCompetition_1648 unk_1648;
    u8 unk_1650;
    u8 unk_1651[0x1658 - 0x1651];
} UnkStruct_ActingCompetition;

#endif /* DP_NOTWIN_OV12_0222D5C0_H */
