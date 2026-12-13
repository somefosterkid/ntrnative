/* ov06_0224AE78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_button.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov06_0224AE4C.h"

void ov06_0224AE78(UnkStruct_ov06_0224AE78 *arg0) {
    SysTask *temp_r0;

    temp_r0 = arg0->unk_0C;
    if (temp_r0 != NULL) {
        SysTask_Done(temp_r0);
        arg0->unk_0C = NULL;
        arg0->unk_08 = 0;
    }
    if (arg0->unk_04 == 1) {
        arg0->unk_04 = 0;
        PoketchButtonManager_Free(arg0->unk_6C);
    }
}
