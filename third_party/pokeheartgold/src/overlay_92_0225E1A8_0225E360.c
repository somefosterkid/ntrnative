#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "render_window.h"
#include "overlay_92_unk_struct_ov116_02262a8c.h"
#include "overlay_92_unk_struct_ov116_022649e4.h"

void ov92_0225E360(UnkStruct_ov116_02262A8C *param_1);

void ov92_0225E360(UnkStruct_ov116_02262A8C *param_1) {
    BOOL BVar1;
    s32 iVar2;
    Window *window;

    iVar2 = 0;
    if (0 < param_1->unk_04) {
        window = param_1->unk_1FD8;
        do {
            if (iVar2 != param_1->unk_00) {
                BVar1 = WindowIsInUse(window);
                if (BVar1 == 1) {
                    ClearWindowPixelBuffer(window, 1);
                    ClearWindowTilemapAndCopyToVram(window);
                    RemoveWindow(window);
                }
                window = window + 1;
            }
            iVar2 = iVar2 + 1;
        } while (iVar2 < param_1->unk_04);
    }
    GfGfxLoader_LoadScrnDataFromOpenNarc(param_1->unk_14->unk_00, 0x4e, param_1->unk_14->unk_10, GF_BG_LYR_SUB_3, 0, 0, 0, HEAP_ID_113);
    return;
}
