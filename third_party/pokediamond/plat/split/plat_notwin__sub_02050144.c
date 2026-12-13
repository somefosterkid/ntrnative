/* CommManUnderground_DelayTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_020500A4.h"

s32 sub_02050094(s32 *, s32);
extern UnkStruct_sub_02050144 *sFieldCommMan;
extern s32 CommManUnderground_CheckForConnectionsTask;

void CommManUnderground_DelayTask(void) {
    u16 temp_r0;

    temp_r0 = sFieldCommMan->unk_3C;
    if (temp_r0 != 0) {
        sFieldCommMan->unk_3C = (u16) (temp_r0 - 1);
        return;
    }
    sub_02050094(&CommManUnderground_CheckForConnectionsTask, 0x18);
}
