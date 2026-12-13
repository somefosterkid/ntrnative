/* EncounterEffect_EliteFourBertha: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task_extensions.h"
#include "sys_task_manager.h"

s32 EncounterEffect_EliteFourChampion(s32, s32, s32 *);
extern s32 ov05_021F7918;

void EncounterEffect_EliteFourBertha(SysTask *arg0, void *arg1) {
    if (EncounterEffect_EliteFourChampion(arg1, 4, &ov05_021F7918) == 1) {
        SysTask_FinishAndFreeParam(arg0);
    }
}
