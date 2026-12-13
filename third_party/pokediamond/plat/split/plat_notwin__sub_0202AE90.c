/* sub_0202AE90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0202AE90.h"

BOOL sub_0202AE90(UnkStruct_sub_0202AE90 *arg0, s32 arg1) {
    s32 i;

    if (arg1 != 0) {
        for (i = 0; i < 8; i++) {
            if (arg1 == arg0->unk_12E[i].unk_00_0) {
                return 1;
            }
        }
    }
    return 0;
}
