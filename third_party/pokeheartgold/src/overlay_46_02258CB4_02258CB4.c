#include "global.h"

#include "constants/heap.h"

#include "gf_gfx_planes.h"
#include "heap.h"
#include "overlay_manager.h"
#include "system.h"
#include "unk_0203A3B0.h"
#include "bg_window.h"
#include "save.h"
#include "overlay_46.h"
#include "overlay_46_unk_struct_ov67_0225d154.h"

void ov46_02258F78(UnkStruct_ov67_0225D154 *, enum HeapID);

void ov46_022594E0(UnkStruct_ov67_0225D210 *, u32);

void ov46_02258F70(void *);

u32 ov46_02258CB4(OverlayManager *param_1);

u32 ov46_02258CB4(OverlayManager *param_1) {
    UnkStruct_ov67_0225D154 *arg;
    u32 *puVar1;

    Heap_Create(HEAP_ID_3, HEAP_ID_119, 0x20000);
    arg = OverlayManager_CreateAndGetData(param_1, sizeof(UnkStruct_ov67_0225D154), HEAP_ID_119);
    memset(arg, 0, sizeof(UnkStruct_ov67_0225D154));
    puVar1 = OverlayManager_GetArgs(param_1);
    arg->saveData = *(SaveData **)puVar1;
    ov46_02258F78(arg, HEAP_ID_119);
    ov46_022592EC(&arg->unk_40, arg->unk_0C, 1, 800, 2, 0x13, 0x1b, 4, 0x28, arg->saveData, HEAP_ID_119);
    ov46_022592EC(&arg->unk_A0, arg->unk_0C, 0, 800, 4, 4, 0x17, 0x10, 0x94, arg->saveData, HEAP_ID_119);
    ov46_022592EC(&arg->unk_10, arg->unk_0C, 1, 0x30a, 5, 1, 0x16, 2, 0x204, arg->saveData, HEAP_ID_119);
    ov46_022594E0(&arg->unk_10, 0x15);
    sub_0203A880();
    Main_SetVBlankIntrCB(ov46_02258F70, arg);
    HBlankInterruptDisable();
    gSystem.screensFlipped = 1;
    GfGfx_SwapDisplay();
    return 1;
}
