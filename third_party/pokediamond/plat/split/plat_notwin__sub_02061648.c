/* sub_02061648: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay006/tv_episode.h"
#include "string_template.h"

#include "../notwin/sub_02061618.h"

s32 sub_02060DCC(StringTemplate *, s32, s32);
s32 sub_02060E70(StringTemplate *, s32, u16, u8, s32, s32);

s32 sub_02061648(s32 arg0, StringTemplate *arg1, s32 arg2) {
    UnkStruct_sub_02061648 *temp_r4;

    temp_r4 = TVEpisode_GetSegment(arg2);
    sub_02060DCC(arg1, 0, arg2);
    sub_02060E70(arg1, 1, temp_r4->unk_00, temp_r4->unk_02, (s32) temp_r4->unk_03, (s32) temp_r4->unk_04);
    StringTemplate_SetItemName(arg1, 2U, (u32) temp_r4->unk_06);
    return 0x1D;
}
