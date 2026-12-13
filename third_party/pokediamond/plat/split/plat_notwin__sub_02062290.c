/* sub_02062290: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_02062290.h"

extern UnkStruct_sub_02062290 UNK_020F78A4[];
extern u8 UNK_020F78A6[];

u8 sub_02062290(u32 arg0, u32 arg1)
{
    u32 i;
    UnkStruct_sub_02062290 *p;
    p = UNK_020F78A4;
    for (i = 0; i < 110; i++) {
        if (arg0 == p->unk_00 && arg1 == p->unk_01) {
            return UNK_020F78A6[i * 3];
        }
        p++;
    }
    return 3;
}
