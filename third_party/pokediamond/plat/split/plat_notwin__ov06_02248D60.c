/* ov06_02248D60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "error_handling.h"
#include "narc.h"

u8 ov06_02248D60(s32 arg0) {
    u8 sp4;

    NARC_ReadFromMemberByIndexPair(&sp4, NARC_INDEX_ARC__TV, 1, (arg0 - 1) * 9, 1);
    if ((u32) sp4 >= 5U) {
        ErrorHandling_AssertFail();
    }
    return sp4;
}
