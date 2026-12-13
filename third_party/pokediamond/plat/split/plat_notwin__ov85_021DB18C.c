/* ov85_021DB18C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay101/ov101_021D59AC.h"

#include "../notwin/ov85_021DB18C.h"

s32 sub_02005578(s32);

s32 ov85_021DB18C(UnkStruct_ov85_021DB18C *arg0) {
    s32 temp_r0;

    temp_r0 = arg0->unk_10 + 1;
    arg0->unk_10 = temp_r0;
    if (temp_r0 >= 0x30) {
        arg0->unk_10 = 0;
        arg0->unk_04 = (s32) (arg0->unk_04 + 1);
        sub_02005578(0x23);
        ov101_021D679C(arg0->unk_30, 4);
    }
    return 0;
}
