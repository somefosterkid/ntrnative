/* CommManUnderground_WaitForRoarkSceneTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "savedata.h"
#include "system_flags.h"
#include "vars_flags.h"

#include "../notwin/sub_020500A4.h"

VarsFlags *Save_VarsFlags_Get(SaveData *saveData);

s32 sub_02050094(s32 *, s32);
extern UnkStruct_sub_02050114 *sFieldCommMan;
extern s32 CommManUnderground_CheckForConnectionsTask;

void CommManUnderground_WaitForRoarkSceneTask(void) {
    if (SystemFlag_CheckHasSeenUndergroundRoarkIntro(Save_VarsFlags_Get(sFieldCommMan->unk_18->unk_0C)) != 0) {
        CommManager_ResetUnderground();
        sub_02059524();
        sub_02050094(&CommManUnderground_CheckForConnectionsTask, 0x18);
    }
}
