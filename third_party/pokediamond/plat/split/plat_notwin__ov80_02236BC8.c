/* GTSWFCInit_FatalErrorDisconnectMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022369F0.h"

s32 ov80_0222E7A8(void *, s32, s32);
extern void ov04_021DDBBC(void);
void CommManager_EndGlobalWifi(void);

s32 GTSWFCInit_FatalErrorDisconnectMessage(UnkStruct_ov80_02236BC8 *arg0) {
    CommManager_EndGlobalWifi();
    ov04_021DDBBC();
    ov80_0222E7A8(arg0, 0, 0);
    arg0->unk_2C = 9;
    return 3;
}
