/* sub_02010280: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/graphics.h"
#include "constants/heap.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/sub_02010280.h"

s32 sub_0200F164(s32, s32);
void sub_0200F330(void *);
s32 sub_0200F55C(void *, u8, enum DSScreen, enum HeapID);
void *sub_0200F5D8(void *, s32);
void sub_0200F5F8(SysTask *, void *);
s32 sub_0200F67C(s32, u8, u8, u8, enum DSScreen, s32, s32, s32, s32, s32);
s32 sub_0200F6E4(s32, s32, enum DSScreen, s32);
s32 sub_02010398(void *);

void sub_02010280(UnkStruct_sub_02010280 *arg0, UnkStruct_sub_02010280_1 *arg1, s32 arg2, s32 arg3, enum DSScreen arg4, s32 arg5, ScreenFadeHBlanks *arg6, enum HeapID arg7) {
    s32 sp1C;
    s32 sp18;
    UnkStruct_sub_02010280_2 *temp_r0;

    sp18 = arg2;
    sp1C = arg3;
    arg0->unk_10 = sub_0200F164(arg1->unk_00, arg1->unk_04);
    sub_0200F55C(arg0, arg1->unk_08, arg4, arg7);
    arg0->unk_0C = (s32) (arg1->unk_00 << 7);
    arg0->unk_14 = sp18;
    arg0->unk_18 = sp1C;
    arg0->unk_1C = 0;
    arg0->unk_24 = arg5;
    arg0->unk_28 = arg6;
    arg0->unk_2C = arg7;
    arg0->unk_20 = (s32) arg1->unk_0B;
    sub_02010398(arg0);
    SysTask_ExecuteAfterVBlank(sub_0200F5F8, arg0, 0x3FFU);
    temp_r0 = sub_0200F5D8(arg0, 0);
    sub_0200F67C(arg5, arg1->unk_09, arg1->unk_0A, arg1->unk_08, arg4, (s32) temp_r0->unk_300, 0, (s32) temp_r0->unk_480, 0xC0, arg0->unk_20);
    if (arg1->unk_08 == 0) {
        sub_0200F6E4(arg5, 1, arg4, arg0->unk_20);
    } else {
        sub_0200F6E4(arg5, 2, arg4, arg0->unk_20);
    }
    RequestEnableScreenHBlank(arg0->unk_28, arg0, sub_0200F330, arg4, arg7);
}
