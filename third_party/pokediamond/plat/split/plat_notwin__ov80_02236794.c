/* GTSWFCInit_RestartOrExit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov80_02236488.h"

s32 ov04_021DDD7C(void);
s32 ov80_0222E7A8(void *, s32, s32);
extern void ov04_021DDBBC(void);
u32 sub_020021AC(Menu *menu, u32 heapID);
void CommManager_EndGlobalWifi(void);

s32 GTSWFCInit_RestartOrExit(UnkStruct_ov80_02236794 *arg0) {
    u32 temp_r0;

    temp_r0 = sub_020021AC(arg0->unk_FCC, 0x3EU);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            if (ov04_021DDD7C() == 0) {
                arg0->unk_2C = 0;
            } else {
                ov80_0222E7A8(arg0, 7, 0xB);
                arg0->unk_1C = 1;
                arg0->unk_2C = 9;
            }
        } else {
            if (ov04_021DDD7C() != 0) {
                ov04_021DDBBC();
            }
            CommManager_EndGlobalWifi();
            ov80_0222E7A8(arg0, 0, 0);
            arg0->unk_2C = 9;
        }
    }
    return 3;
}
