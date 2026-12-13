/* ov85_021D91D8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov85_021D91D8.h"

s32 ov85_021DAC58(void);
s32 ov85_021DACAC(void *);
s32 ov85_021DAEF4(void *, s32);
s32 sub_02005578(s32);

s32 ov85_021D91D8(UnkStruct_ov85_021D91D8 *arg0) {
    s32 var_r0;

    ov85_021DAC58();
    var_r0 = ov85_021DACAC(arg0);
    if (arg0->unk_24 == 1) {
        var_r0 = 2;
    }
    if (var_r0 == 2) {
        ov85_021DAEF4(arg0, 5);
        arg0->unk_00 = 0x38;
        return 0;
    }
    if (var_r0 == 1) {
        ov85_021DAEF4(arg0, 0xC);
        arg0->unk_00 = 0x39;
        return 0;
    }
    sub_02005578(0x23);
    arg0->unk_00 = 0x2A;
    return 0;
}
