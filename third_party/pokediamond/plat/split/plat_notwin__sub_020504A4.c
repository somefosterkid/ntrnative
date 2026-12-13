/* CommManUnderground_RestartTaskClient: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"

#include "../notwin/sub_02050478.h"

s32 sub_02050094(s32 *, s32);
extern UnkStruct_sub_020504A4 *sFieldCommMan;
extern s32 CommManUnderground_SendInitialDataTask;

void CommManUnderground_RestartTaskClient(void) {
    u16 temp_r0;

    temp_r0 = sFieldCommMan->unk_3C;
    if (temp_r0 != 0) {
        sFieldCommMan->unk_3C = (u16) (temp_r0 - 1);
        return;
    }
    if (CommSys_CurNetId() == 0) {
        sub_02050094(&CommManUnderground_SendInitialDataTask, 0);
    }
}
