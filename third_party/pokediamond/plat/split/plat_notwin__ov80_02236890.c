/* ov80_02236890: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_connectinet.h"
#include "base/dwc_error.h"

#include "../notwin/ov80_02236844.h"

s32 ov04_021DD808(s32 *);
s32 ov04_021DD9DC(s32 *);
s32 ov04_021DDC1C(void);
s32 ov04_021DDCE8(void);
s32 ov04_021DDD7C(void);
s32 ov80_0222E8D8(void *);

s32 ov80_02236890(UnkStruct_ov80_02236890 *arg0) {
    ov80_02236890_Local sp;
    s32 temp_r0;

    ov04_021DDCE8();
    if (ov04_021DDD7C() != 0) {
        temp_r0 = ov04_021DDC1C();
        switch (temp_r0) {                          /* irregular */
        case 7:
            arg0->unk_40 = ov04_021DD808(&sp.sp4);
            arg0->unk_44 = sp.sp4;
            DWC_ClearError();
            DWC_CleanupInet();
            ov80_0222E8D8(arg0);
            arg0->unk_2C = 0x15;
            break;
        case 8:
            ov04_021DD808(&sp.sp0);
            ov80_0222E8D8(arg0);
            arg0->unk_2C = 0x13;
            arg0->unk_3C = -2;
            break;
        case 4:
            ov04_021DD9DC(&sp.sp8);
            arg0->unk_2C = 4;
            break;
        }
    }
    return 3;
}
