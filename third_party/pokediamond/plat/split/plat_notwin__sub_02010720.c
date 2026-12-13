/* sub_02010720: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/graphics.h"
#include "constants/heap.h"
#include "global/assert.h"
#include "hardware_window.h"
#include "heap.h"
#include "inlines.h"
#include "nitro/gx/gx.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/sub_02010720.h"
#include "notwin/screen_fade_work.h"

void sub_0200F1A8(UnkStruct_020101B0 *, UnkStruct_020101B0 *, UnkStruct_020101B0 *, const UnkStruct_020101B0 *, const UnkStruct_020101B0 *, int);
void sub_0200F55C(UnkStruct_02010588 *param0, int param1, enum DSScreen screen, enum HeapID heapID);
void sub_02010894(UnkStruct_0201184C *param0);
void sub_0200F5F8(SysTask *param0, void *param1);
UnkStruct_02010FC0 *sub_0200F5D8(UnkStruct_02010588 *param0, int param1);
void sub_0200F67C(HardwareWindowSettings *param0, int param1, int param2, int param3, enum DSScreen screen, int param5, int param6, int param7, int param8, int param9);
void sub_0200F6E4(HardwareWindowSettings *param0, int param1, enum DSScreen screen, int param3);
void sub_0200F330(void *param0);

void sub_02010720(UnkStruct_0201184C *param0, const UnkStruct_02010720 *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID)
{
    int v0;
    UnkStruct_02010FC0 *v1;

    param0->unk_0C = Heap_Alloc(heapID, sizeof(UnkStruct_0201184C_sub1) * param1->unk_08);
    GF_ASSERT(param0->unk_0C != NULL);
    param0->unk_10 = param1->unk_08;

    for (v0 = 0; v0 < param1->unk_08; v0++) {
        sub_0200F1A8(&param0->unk_0C[v0].unk_00, &param0->unk_0C[v0].unk_20, &param0->unk_0C[v0].unk_10, (param1->unk_00 + v0), (param1->unk_04 + v0), param2);
    }

    sub_0200F55C(&param0->unk_00, param1->unk_09, screen, heapID);

    param0->unk_14 = param2;
    param0->unk_18 = param3;
    param0->unk_1C = 0;
    param0->unk_24 = param5;
    param0->unk_28 = param6;
    param0->heapID = heapID;
    param0->unk_20 = param1->unk_0C;

    sub_02010894(param0);
    SysTask_ExecuteAfterVBlank(sub_0200F5F8, &param0->unk_00, 1023);

    v1 = sub_0200F5D8(&param0->unk_00, 0);
    sub_0200F67C(param5, param1->unk_0A, param1->unk_0B, param1->unk_09, screen, v1->unk_300[0][0], 0, v1->unk_300[1][0], 192, param0->unk_20);

    if (param1->unk_09 == 0) {
        sub_0200F6E4(param0->unk_24, GX_WNDMASK_W0, screen, param0->unk_20);
    } else {
        sub_0200F6E4(param0->unk_24, GX_WNDMASK_W1, screen, param0->unk_20);
    }

    RequestEnableScreenHBlank(param0->unk_28, &param0->unk_00, sub_0200F330, screen, heapID);
}
