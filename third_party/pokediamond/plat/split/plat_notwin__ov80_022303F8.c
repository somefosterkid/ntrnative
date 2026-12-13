/* GTSSearchListing_HandleConfirmationMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov80_022302F8.h"

s32 ov80_0222E7A8(void *, s32, s32);
u32 sub_020021AC(Menu *menu, u32 heapID);

s32 GTSSearchListing_HandleConfirmationMenu(UnkStruct_ov80_022303F8 *arg0) {
    u32 temp_r0;

    temp_r0 = sub_020021AC(arg0->unk_FCC, 0x3EU);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            arg0->unk_2C = 2;
            ov80_0222E7A8(arg0, 4, 0);
        } else {
            arg0->unk_2C = 2;
            ov80_0222E7A8(arg0, 5, 6);
        }
    }
    return 3;
}
