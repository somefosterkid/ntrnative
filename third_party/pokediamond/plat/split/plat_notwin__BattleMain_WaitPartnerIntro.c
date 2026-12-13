/* BattleMain_WaitPartnerIntro: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/battle.h"
#include "heap.h"
#include "overlay_manager.h"
#include "struct_defs/battle_system.h"

BOOL BattleMain_WaitPartnerIntro(ApplicationManager *appMan)
{
    BattleSystem *battleSys = ApplicationManager_Data(appMan);
    int i;

    if (battleSys->trainerIntroData->isDone) {
        for (i = 0; i < MAX_BATTLERS; i++) {
            if (battleSys->trainerIntroData->trainerNames[i]) {
                Heap_Free(battleSys->trainerIntroData->trainerNames[i]);
            }
        }

        Heap_Free(battleSys->trainerIntroData);
        return TRUE;
    }

    return FALSE;
}
