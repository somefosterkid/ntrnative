/* BattleMain_InitTrainerIntro: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_main.h"
#include "communication_system.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "field_battle_data_transfer.h"
#include "heap.h"
#include "nitro/fs/overlay.h"
#include "nitro/mi/memory.h"
#include "overlay010/ov10_0221F800.h"
#include "overlay_manager.h"
#include "struct_defs/battle_system.h"
#include "trainer_info.h"

FS_EXTERN_OVERLAY(overlay10);

BOOL BattleMain_InitTrainerIntro(ApplicationManager *appMan)
{
    BattleSystem *battleSys = ApplicationManager_Data(appMan);
    FieldBattleDTO *dto = ApplicationManager_Args(appMan);
    u8 netID = CommSys_CurNetId();

    if ((battleSys->battleType & BATTLE_TYPE_LINK) == FALSE
        || battleSys->battleType & BATTLE_TYPE_FRONTIER) {
        return FALSE;
    }

    battleSys->trainerIntroData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(TrainerIntroData));
    MI_CpuClearFast(battleSys->trainerIntroData, sizeof(TrainerIntroData));

    if (battleSys->battleType & BATTLE_TYPE_2vs2) {
        for (int i = 0; i < MAX_BATTLERS; i++) {
            battleSys->trainerIntroData->party[sub_020362F4(i)] = battleSys->parties[i];
            battleSys->trainerIntroData->trainerNames[sub_020362F4(i)] = TrainerInfo_NameNewString(battleSys->trainerInfo[i], HEAP_ID_BATTLE);
        }

        battleSys->trainerIntroData->heapID = HEAP_ID_BATTLE;
        battleSys->trainerIntroData->mode = 1;
        battleSys->trainerIntroData->playerSide = 1;
    } else {
        battleSys->trainerIntroData->party[sub_020362F4(netID)] = battleSys->parties[netID];
        battleSys->trainerIntroData->party[sub_020362F4(netID ^ 1)] = battleSys->parties[netID ^ 1];
        battleSys->trainerIntroData->trainerNames[sub_020362F4(netID)] = TrainerInfo_NameNewString(battleSys->trainerInfo[netID], HEAP_ID_BATTLE);
        battleSys->trainerIntroData->trainerNames[sub_020362F4(netID ^ 1)] = TrainerInfo_NameNewString(battleSys->trainerInfo[netID ^ 1], HEAP_ID_BATTLE);
        battleSys->trainerIntroData->heapID = HEAP_ID_BATTLE;
        battleSys->trainerIntroData->mode = 1;
        battleSys->trainerIntroData->playerSide = 0;
    }

    ov10_0221F800(battleSys->trainerIntroData);

    return TRUE;
}
