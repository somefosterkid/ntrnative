/* CommManUnderground_WaitForFlagDataReceiptTaskClient: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "underground/traps.h"

#include "../notwin/sub_02050350.h"

s32 sub_02050094(s32 *, s32);
s32 CommManUnderground_RestartClient(void);
s32 CommManUnderground_MainTaskClient(void);
extern UnkStruct_sub_020503B4 *sFieldCommMan;
extern s32 CommManUnderground_WaitForTrapDataReceiptTaskClient;

void CommManUnderground_WaitForFlagDataReceiptTaskClient(void) {
    u16 temp_r0;

    if (CommInfo_IsReceivingData() != 0) {
        Traps_SendPlacedTraps();
        sub_02050094(&CommManUnderground_WaitForTrapDataReceiptTaskClient, 0);
        return;
    }
    CommManUnderground_MainTaskClient();
    temp_r0 = sFieldCommMan->unk_3C;
    if (temp_r0 != 0) {
        sFieldCommMan->unk_3C = (u16) (temp_r0 - 1);
        return;
    }
    CommManUnderground_RestartClient();
}
