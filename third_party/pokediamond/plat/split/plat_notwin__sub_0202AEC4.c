/* sub_0202AEC4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0202AE90.h"

s32 sub_0202AD94(void *, s32);

void sub_0202AEC4(UnkStruct_sub_0202AEC4 *arg0, s32 arg1) {
    s32 i;
    UnkStruct_sub_0202AEC4_Entry *p;

    if (arg1 != 0) {
        for (i = 0, p = arg0->unk_12E; i < 8; i++, p++) {
            if (arg1 == (p->unk_00_0)) {
                sub_0202AD94(arg0, i + 1);
                return;
            }
        }
    }
}
