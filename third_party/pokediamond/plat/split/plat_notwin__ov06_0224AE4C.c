/* ov06_0224AE4C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov06_0224AE4C.h"

void ov06_0224AEC0(SysTask *, void *);

void ov06_0224AE4C(UnkStruct_ov06_0224AE4C *arg0) {
    if (arg0->unk_04 == 0) {
        arg0->unk_6C = FieldEffectManager_AllocAndReadNARCWholeMember(arg0->unk_10, 0x52, 1);
        arg0->unk_0C = SysTask_ExecuteOnVBlank(ov06_0224AEC0, arg0, 0x80U);
        arg0->unk_04 = 1;
    }
}
