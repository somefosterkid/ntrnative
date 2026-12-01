#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "system.h"
#include "overlay_90_unk_struct_ov114_02260284.h"
#include "overlay_90_unk_struct_ov114_0225cef0.h"

void ov90_02258FF0(UnkStruct_ov114_0225CEF0 *param0, GraphicsModes *param1, const UnkStruct_ov114_02260284 *param2, u32 param3, enum HeapID heapID);

void ov90_02258FF0(UnkStruct_ov114_0225CEF0 *param0, GraphicsModes *param1, const UnkStruct_ov114_02260284 *param2, u32 param3, enum HeapID heapID) {
    u32 sp0;
    u32 var_r7;
    unsigned int new_var;
    sp0 = param3;
    SetBothScreensModesAndDisable(param1);
    param0->unk_00 = BgConfig_Alloc(heapID);
    param0->unk_04 = param2;
    param0->unk_08 = sp0;
    gSystem.screensFlipped = 0;
    new_var = 0U;
    GfGfx_SwapDisplay();
    var_r7 = 0;
    if (sp0 > new_var) {
        do {
            InitBgFromTemplate(param0->unk_00, (u8)param2[var_r7].unk_00, &param2[var_r7].unk_04, 0U);
            BG_ClearCharDataRange((u8)param2[var_r7].unk_00, 0x20U, 0U, heapID);
            BgClearTilemapBufferAndCommit(param0->unk_00, (u8)param2[var_r7].unk_00);
            BgSetPosTextAndCommit(param0->unk_00, (u8)param2[var_r7].unk_00, BG_POS_OP_SET_ROT, 0);
            BgSetPosTextAndCommit(param0->unk_00, (u8)param2[var_r7].unk_00, BG_POS_OP_SET_XSCALE, 0);
            var_r7 += 1;
        } while (sp0 > var_r7);
    }
}
