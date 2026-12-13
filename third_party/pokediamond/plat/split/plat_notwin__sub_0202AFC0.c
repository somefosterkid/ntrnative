/* MysteryGift_TryGetPgtType: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

u16 *sub_0202AC2C(s32, s32);
s32 sub_0202AE28(s32, s32);
extern s32 UNK_021C59D4;

u16 MysteryGift_TryGetPgtType(s32 arg0) {
    u16 *temp_r0;

    if (arg0 == 0) {
        return 0U;
    }
    if ((s32) (arg0 - 1) >= 8) {
        ErrorHandling_AssertFail();
    }
    if (sub_0202AE28(UNK_021C59D4, arg0 - 1) == 1) {
        temp_r0 = sub_0202AC2C(UNK_021C59D4, arg0 - 1);
        if (temp_r0 != NULL) {
            return *temp_r0;
        }
    }
    return 0U;
}
