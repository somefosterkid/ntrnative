/* ov15_021D89C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "nitro/gx/gx.h"
#include "sys_task_manager.h"

#include "../notwin/ov15_021D89C0.h"

s32 EasyChatCategoriesContext_New(void *, s32, s32);
s32 EasyChatCategories_DrawInterface(s32);
s32 ov15_021D8998(void *);
s32 ov15_021D8AB4(void *);
s32 ov15_021D8C30(void *);
s32 ov15_021D95E8(void *, s32, s32);
s32 ov15_021D9694(s32);
s32 ov15_021D9FA0(void *, s32, s32);
s32 ov15_021D9FD4(s32);
s32 ov15_021DA828(void *, s32, s32);
s32 ov15_021DA8E8(s32);
s32 ov15_021DAE68(void *, s32, s32);
s32 ov15_021DAEB4(s32);
void GfGfx_DisableEngineAPlanes(void);
void GfGfx_DisableEngineBPlanes(void);
void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);
void GfGfx_EngineBTogglePlanes(u8 layerMask, u8 enable);

void ov15_021D89C0(SysTask *param0, UnkStruct_ov15_021D89C0 *param1) {
    GfGfx_DisableEngineAPlanes();
    GfGfx_DisableEngineBPlanes();
    *(s32 *)0x04000000 &= 0xFFFFE0FF;
    *(s32 *)0x04001000 &= 0xFFFFE0FF;
    *(s32 *)0x04000000 = 0x100010 | (*(s32 *)0x04000000 & 0xFFCFFFEF);
    *(s32 *)0x04001000 = 0x10 | (*(s32 *)0x04001000 & 0xFFCFFFEF);
    ov15_021D8C30(param1);
    ov15_021D8AB4(param1);
    param1->unk_00->unk_1E0 = ov15_021D95E8(param1->unk_00, param1->unk_04, param1->unk_08);
    ov15_021D9694(param1->unk_00->unk_1E0);
    param1->unk_00->unk_1E4 = ov15_021D9FA0(param1->unk_00, param1->unk_04, param1->unk_08);
    ov15_021D9FD4(param1->unk_00->unk_1E4);
    param1->unk_00->unk_1E8 = EasyChatCategoriesContext_New(param1->unk_00, param1->unk_04, param1->unk_08);
    EasyChatCategories_DrawInterface(param1->unk_00->unk_1E8);
    param1->unk_00->unk_1EC = ov15_021DA828(param1->unk_00, param1->unk_04, param1->unk_08);
    ov15_021DA8E8(param1->unk_00->unk_1EC);
    param1->unk_00->unk_1F0 = ov15_021DAE68(param1->unk_00, param1->unk_04, param1->unk_08);
    ov15_021DAEB4(param1->unk_00->unk_1F0);
    GfGfx_EngineATogglePlanes(0x10U, 1U);
    GfGfx_EngineBTogglePlanes(0x10U, 1U);
    GX_DispOn();
    ov15_021D8998(param1);
}
