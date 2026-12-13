/* sub_0202AF70: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "savedata/save_table.h"

extern s32 UNK_021C59D4;

void sub_0202AF70(void *arg0) {
    if (UNK_021C59D4 == 0) {
        UNK_021C59D4 = SaveData_GetMysteryGift(arg0);
    }
}
