/* ov05_021E0EAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld2), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gx_layers.h"
#include "inlines.h"
#include "sys_task_manager.h"

#include "../notwin/ov05_021E09D8.h"

s32 ov05_021DCB6C(s32);
s32 ov05_021E1100(s32, s32);
s32 ov05_021E117C(s32);
s32 ov05_021E11CC(s32, s32, u32, s32, s32, s32);
s32 ov05_021E11EC(s32);
s32 ov05_021E1290(s32);

void ov05_021E0EAC(SysTask *param0, UnkStruct_ov05_021E0EAC *param1) {
    s32 temp_r5;
    u16 temp_r2;
    UnkStruct_ov05_021E0EAC_2 *temp_r1;

    temp_r1 = param1->unk_00->unk_104;
    temp_r2 = param1->unk_F62;
    temp_r5 = param1->unk_F58;
    switch (temp_r2) {
    case 0:
        ov05_021E1100(temp_r5, temp_r1->unk_04->unk_1C);
        ov05_021E11CC(temp_r5, 0x100000, 0x100000U >> 3, 0x80, 0x54, 0x1E);
        param1->unk_F62 = 1U;
        return;
    case 1:
        if (ov05_021E11EC(temp_r5) == 1) {
            GXLayers_EngineAToggleLayers(4U, 1U);
            ov05_021E1290(temp_r5);
            param1->unk_F62 = 3U;
            return;
        }
        break;
    case 2:
        GXLayers_EngineAToggleLayers(4U, 1U);
        param1->unk_F62 = 3U;
        return;
    case 3:
        if (param1->unk_F66 == 5) {
            ov05_021E1100(temp_r5, temp_r1->unk_04->unk_1C);
            ov05_021E11CC(temp_r5, 0x20000, 0x100000U, 0x80, 0x54, 0x1E);
            param1->unk_F62 = 4U;
            return;
        }
        break;
    case 4:
        GXLayers_EngineAToggleLayers(4U, 0U);
        if (ov05_021E11EC(temp_r5) == 1) {
            param1->unk_F62 = 5U;
            return;
        }
        break;
    case 5:
        ov05_021E117C(temp_r5);
        ov05_021DCB6C(param1->unk_04);
        break;
    }
}
