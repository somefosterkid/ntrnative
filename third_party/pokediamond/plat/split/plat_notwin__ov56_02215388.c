/* ov56_02215388: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"
#include "unk_020363E8.h"
#include "unk_0203909C.h"

#include "../notwin/ov56_02215388.h"

s32 ov56_022151B4(void *);
s32 ov56_02216120(void *);
s32 ov56_0221617C(void *, s32);
s32 NintendoWFC_GetHostFriendIdx(void);
void sub_02031400(s32);

s32 ov56_02215388(UnkStruct_ov56_02215388 *arg0, s32 arg1)
{
    u8 sp_buf[0x20];
    u8 v;
    s32 idx;

    if (ov56_022151B4(arg0) == 0 && CommTiming_IsSyncState(0x12) != 0) {
        sub_020391DC(arg0->unk_C4, sp_buf, 0x36);
        ov56_02216120(arg0);
        idx = NintendoWFC_GetHostFriendIdx();
        v = arg0->unk_04->unk_24[idx].unk_1B;
        if (v == 0xF || v == 8) {
            v = 8;
            arg0->unk_3B4 = 7;
        } else if (v == 9 || v == 2) {
            v = 2;
            arg0->unk_3B4 = 1;
        } else if (v == 0xA || v == 3) {
            v = 3;
            arg0->unk_3B4 = 2;
        } else if (v == 0xB || v == 4) {
            v = 4;
            arg0->unk_3B4 = 3;
        } else if (v == 0xC || v == 5) {
            v = 5;
            arg0->unk_3B4 = 4;
        } else if (v == 0xD || v == 6) {
            v = 6;
            arg0->unk_3B4 = 5;
        } else if (v == 0xE || v == 7) {
            v = 7;
            arg0->unk_3B4 = 6;
        }
        ov56_0221617C(arg0, v);
        sub_02031400(1);
        StartScreenFade(0, 0, 0, 0, 6, 1, 0x36);
        arg1 = 2;
    }
    return arg1;
}
