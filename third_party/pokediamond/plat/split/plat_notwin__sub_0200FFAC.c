/* sub_0200FFAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/graphics.h"
#include "constants/heap.h"
#include "hardware_window.h"
#include "inlines.h"
#include "nitro/gx/gx.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/sub_0200FFAC.h"
#include "notwin/screen_fade_work.h"

int sub_0200F164(int param0, int param1, int param2);
void sub_0200F55C(UnkStruct_02010588 *param0, int param1, enum DSScreen screen, enum HeapID heapID);
void sub_02010168(UnkStruct_0201109C *param0);
void sub_0200F5F8(SysTask *param0, void *param1);
UnkStruct_02010FC0 *sub_0200F5D8(UnkStruct_02010588 *param0, int param1);
void sub_0200F67C(HardwareWindowSettings *param0, int param1, int param2, int param3, enum DSScreen screen, int param5, int param6, int param7, int param8, int param9);
void sub_0200F6E4(HardwareWindowSettings *param0, int param1, enum DSScreen screen, int param3);
void sub_0200F330(void *param0);

void sub_0200FFAC(UnkStruct_0201109C *param0, const UnkStruct_0200FFAC *param1, int param2, int param3, enum DSScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID)
{
    int v0;
    UnkStruct_02010FC0 *v1;

    v0 = sub_0200F164(param1->unk_00, param1->unk_04, param2);
    sub_0200F55C(&param0->unk_00, param1->unk_0C, screen, heapID);

    param0->unk_0C = param1->unk_00 * 128;
    param0->unk_10 = param1->unk_08;
    param0->unk_14 = param1->unk_0A;
    param0->unk_18 = v0;
    param0->unk_1C = param2;
    param0->unk_20 = param3;
    param0->unk_24 = 0;
    param0->unk_30 = param5;
    param0->unk_34 = param6;
    param0->heapID = heapID;
    param0->unk_2C = param1->unk_0F;

    sub_02010168(param0);
    SysTask_ExecuteAfterVBlank(sub_0200F5F8, &param0->unk_00, 1023);

    v1 = sub_0200F5D8(&param0->unk_00, 0);
    sub_0200F67C(param5, param1->unk_0D, param1->unk_0E, param1->unk_0C, screen, v1->unk_300[0][0], 0, v1->unk_300[1][0], 192, param0->unk_2C);

    if (param1->unk_0C == 0) {
        sub_0200F6E4(param5, GX_WNDMASK_W0, screen, param0->unk_2C);
    } else {
        sub_0200F6E4(param5, GX_WNDMASK_W1, screen, param0->unk_2C);
    }

    RequestEnableScreenHBlank(param0->unk_34, &param0->unk_00, sub_0200F330, screen, heapID);
}
