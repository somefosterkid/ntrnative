/* sub_02086E04: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"

#include "../notwin/sub_02086BA8.h"

BOOL IncrementShakeAnimation(UnkStruct_sub_02086E04 *);

BOOL sub_02086E04(UnkStruct_sub_02086E04 *param0, s32 param1) {
    if (IncrementShakeAnimation(param0) == FALSE) {
        return 2;
    }

    if (param1 == 4) {
        if (param0->unk_7C == 6) {
            return TRUE;
        }
    } else {
        if (param0->unk_7C == 6) {
            return TRUE;
        }
    }

    return FALSE;
}
