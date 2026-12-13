/* BattleMain_InitPartnerIntro: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_main.h"
#include "battle/battle_system.h"
#include "communication_system.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "field_battle_data_transfer.h"
#include "game_overlay.h"
#include "heap.h"
#include "nitro/fs/overlay.h"
#include "nitro/mi/memory.h"
#include "nitro/types.h"
#include "overlay010/ov10_0221F800.h"
#include "overlay_manager.h"
#include "struct_defs/battle_system.h"

void BattleSys_New(BattleSystem *battleSys, FieldBattleDTO *dto);

FS_EXTERN_OVERLAY(overlay10);

BOOL BattleMain_InitPartnerIntro(ApplicationManager *appMan)
{
    BattleSystem *battleSys = ApplicationManager_NewData(appMan, sizeof(BattleSystem), HEAP_ID_BATTLE);
    FieldBattleDTO *dto = ApplicationManager_Args(appMan);
    u8 netID = CommSys_CurNetId();

    MI_CpuClearFast(battleSys, sizeof(BattleSystem));
    BattleSys_New(battleSys, dto);

    if ((battleSys->battleType & BATTLE_TYPE_LINK) == FALSE
        || battleSys->battleType & BATTLE_TYPE_FRONTIER) {
        return FALSE;
    }

    Overlay_LoadByID((u32)(uintptr_t)&SDK_OVERLAY_overlay10_ID, OVERLAY_LOAD_ASYNC);

    if ((battleSys->battleType & BATTLE_TYPE_2vs2) == FALSE) {
        return FALSE;
    }

    battleSys->trainerIntroData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(TrainerIntroData));
    MI_CpuClearFast(battleSys->trainerIntroData, sizeof(TrainerIntroData));

    switch (sub_020362F4(netID)) {
    case 0:
    case 3:
        battleSys->trainerIntroData->party[0] = battleSys->parties[netID];
        battleSys->trainerIntroData->party[2] = battleSys->parties[BattleSystem_GetPartner(battleSys, netID)];
        break;
    case 1:
    case 2:
        battleSys->trainerIntroData->party[0] = battleSys->parties[BattleSystem_GetPartner(battleSys, netID)];
        battleSys->trainerIntroData->party[2] = battleSys->parties[netID];
        break;
    }

    battleSys->trainerIntroData->heapID = HEAP_ID_BATTLE;
    battleSys->trainerIntroData->mode = 0;

    switch (sub_020362F4(netID)) {
    case 0:
    case 3:
        battleSys->trainerIntroData->playerSide = 0;
        break;
    case 1:
    case 2:
        battleSys->trainerIntroData->playerSide = 1;
        break;
    }

    ov10_0221F800(battleSys->trainerIntroData);

    return TRUE;
}
