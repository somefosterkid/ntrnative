/* WifiBattleTower_State_ErrorCleanup: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F390.h"

extern void ov04_021DDBBC(void);
void CommManager_EndGlobalWifi(void);

s32 WifiBattleTower_State_ErrorCleanup(UnkStruct_ov82_0222F430 *arg0) {
    CommManager_EndGlobalWifi();
    ov04_021DDBBC();
    WifiBattleTower_SetExitMode(arg0, 0, 0);
    arg0->unk_1C = 0x2C;
    return 3;
}
