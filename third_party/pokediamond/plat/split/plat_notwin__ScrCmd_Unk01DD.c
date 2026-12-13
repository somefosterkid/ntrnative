/* ScrCmd_Unk01DD: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_script_context.h"
#include "field_task.h"
#include "savedata.h"
#include "script_manager.h"
#include "struct_defs/battle_tower.h"
#include "struct_defs/wifi_battle_tower_data.h"
#include "unk_0206B9D8.h"

u16 BattleTower_GetPartySizeForChallengeMode(u16 challengeMode);
u16 BattleTower_CheckIfPartyIsEligible(u16 partySize, SaveData *saveData);
void BattleTower_ResetSystem(void);
void BattleTower_ClearSave(BattleTowerSave *towerSave);
u16 BattleTower_CheckRunInProgress(BattleTowerSave *towerSave);
void BattleTower_SetCommunicationClubAccessible(FieldSystem *fieldSystem);
void ov06_022433F8(FieldSystem *fieldSystem);
u16 BattleTower_GetLatestStreak(SaveData *saveData, u16 param1);
u16 BattleTower_WifiRankOperation(BattleTower *battleTower, SaveData *saveData, u8 param2);
void sub_0204A030(SaveData *saveData, u8 param1);
u16 sub_0204A050(SaveData *saveData);
u16 sub_0204A064(SaveData *saveData);
u16 BattleTower_CheckHaveWifiDownloadData(SaveData *saveData);
void BattleTower_SelectPokemonFromPartyMenu(BattleTower *battleTower, FieldTask *task, void **partyMenu);
u16 BattleTower_StorePartySelectionResults(BattleTower *battleTower, void **partyMenu, SaveData *saveData);
u16 BattleTower_CheckDuplicateSpeciesAndHeldItems(BattleTower *battleTower, SaveData *saveData);
u16 BattleTower_GetNextOpponentNum(BattleTower *battleTower);
u16 ov06_022438E0(BattleTower *battleTower);
u16 BattleTower_HasDefeatedSevenTrainers(BattleTower *battleTower);
u16 BattleTower_GetCurrentStreak(BattleTower *battleTower);
void ov06_022439F8(BattleTower *battleTower);
void BattleTower_UpdateGameRecordsAndJournal(BattleTower *battleTower);
void BattleTower_Save(BattleTower *battleTower);
void ov06_02243C5C(BattleTower *battleTower, SaveData *saveData);
void BattleTower_InitAllStatTrainers(BattleTower *battleTower);
u16 BattleTower_GetObjectIDFromOpponentID(BattleTower *battleTower, u16 opponentID);
void ov06_02243DB8(FieldTask *task, BattleTower *battleTower, void **partyMenu);
u16 BattleTower_GetChallengeMode(BattleTower *battleTower);
void BattleTower_SetBeatPalmer(BattleTower *battleTower, u16 value);
u16 BattleTower_GetBeatPalmer(BattleTower *battleTower);
u16 BattleTower_GiveBattlePointsReward(BattleTower *battleTower);
void ov06_02243E34(BattleTower *battleTower, SaveData *saveData);
u16 BattleTower_GiveBeatTycoonRibbon(BattleTower *battleTower, SaveData *saveData);
u16 ov06_02243F50(BattleTower *battleTower, SaveData *saveData);
void BattleTower_PickOpponentTrainers(BattleTower *battleTower, SaveData *saveData);
u16 BattleTower_GetPartnerParam(BattleTower *battleTower, u8 param);
u16 ov06_02243F9C(BattleTower *battleTower, SaveData *saveData);
BattleTowerSave *SaveData_GetBattleFrontier(SaveData *saveData);

BOOL ScrCmd_Unk01DD(ScriptContext *ctx)
{
    void **partyMenu;

    u16 functionIndex = ScriptContext_ReadHalfWord(ctx);
    u16 functionArgument = FieldSystem_TryGetVar(ctx->fieldSystem, ScriptContext_ReadHalfWord(ctx));
    u16 varID = ScriptContext_ReadHalfWord(ctx);
    u16 *destVar = FieldSystem_GetVarPointer(ctx->fieldSystem, varID);
    BattleTower *battleTower = ctx->fieldSystem->battleTower;

    switch (functionIndex) {
    case 0:
        *destVar = BattleTower_GetPartySizeForChallengeMode(functionArgument);
        break;
    case 1:
        if (functionArgument == 0) {
            *destVar = BattleTower_CheckIfPartyIsEligible(battleTower->partySize, ctx->fieldSystem->saveData);
        } else {
            *destVar = BattleTower_CheckIfPartyIsEligible(functionArgument, ctx->fieldSystem->saveData);
        }
        break;
    case 2:
        BattleTower_ResetSystem();
        break;
    case 3:
        BattleTower_ClearSave(SaveData_GetBattleFrontier(ctx->fieldSystem->saveData));
        break;
    case 4:
        *destVar = BattleTower_CheckRunInProgress(SaveData_GetBattleFrontier(ctx->fieldSystem->saveData));
        break;
    case 5:
        BattleTower_SetCommunicationClubAccessible(ctx->fieldSystem);
        break;
    case 6:
        ov06_022433F8(ctx->fieldSystem);
        break;
    case 8:
        *destVar = BattleTower_GetLatestStreak(ctx->fieldSystem->saveData, functionArgument);
        break;
    case 9:
        *destVar = BattleTower_WifiRankOperation(NULL, ctx->fieldSystem->saveData, 2);
        break;
    case 10:
        *destVar = BattleTower_WifiRankOperation(NULL, ctx->fieldSystem->saveData, 0);
        break;
    case 11:
        sub_0204A030(ctx->fieldSystem->saveData, functionArgument);
        break;
    case 12:
        *destVar = sub_0204A050(ctx->fieldSystem->saveData);
        break;
    case 14:
        *destVar = sub_0204A064(ctx->fieldSystem->saveData);
        break;
    case 15:
        *destVar = BattleTower_CheckHaveWifiDownloadData(ctx->fieldSystem->saveData);
        break;
    case 16:
        sub_0206BCE4(ctx->task, functionArgument, varID, *destVar);
        return TRUE;
    case 30:
        partyMenu = FieldSystem_GetScriptMemberPtr(ctx->fieldSystem, 19);
        BattleTower_SelectPokemonFromPartyMenu(battleTower, ctx->task, partyMenu);
        return TRUE;
    case 31:
        partyMenu = FieldSystem_GetScriptMemberPtr(ctx->fieldSystem, 19);
        *destVar = BattleTower_StorePartySelectionResults(battleTower, partyMenu, ctx->fieldSystem->saveData);
        break;
    case 32:
        *destVar = BattleTower_CheckDuplicateSpeciesAndHeldItems(battleTower, ctx->fieldSystem->saveData);
        break;
    case 33:
        *destVar = BattleTower_GetNextOpponentNum(battleTower);
        break;
    case 34:
        *destVar = ov06_022438E0(battleTower);
        break;
    case 35:
        *destVar = BattleTower_HasDefeatedSevenTrainers(battleTower);
        break;
    case 36:
        *destVar = BattleTower_GetCurrentStreak(battleTower);
        break;
    case 37:
        ov06_022439F8(battleTower);
        break;
    case 38:
        BattleTower_UpdateGameRecordsAndJournal(battleTower);
        break;
    case 39:
        BattleTower_Save(battleTower);
        break;
    case 40:
        ov06_02243C5C(battleTower, ctx->fieldSystem->saveData);
        break;
    case 56:
        BattleTower_InitAllStatTrainers(battleTower);
        break;
    case 41:
        *destVar = BattleTower_GetObjectIDFromOpponentID(battleTower, functionArgument);
        break;
    case 42:
        partyMenu = FieldSystem_GetScriptMemberPtr(ctx->fieldSystem, 23);
        ov06_02243DB8(ctx->fieldSystem->task, battleTower, partyMenu);
        return TRUE;
    case 43:
        *destVar = BattleTower_GetChallengeMode(battleTower);
        break;
    case 44:
        BattleTower_SetBeatPalmer(battleTower, functionArgument);
        break;
    case 45:
        *destVar = BattleTower_GetBeatPalmer(battleTower);
        break;
    case 46:
        *destVar = BattleTower_GiveBattlePointsReward(battleTower);
        break;
    case 47:
        ov06_02243E34(battleTower, ctx->fieldSystem->saveData);
        break;
    case 48:
        *destVar = BattleTower_GiveBeatTycoonRibbon(battleTower, ctx->fieldSystem->saveData);
        break;
    case 49:
        *destVar = ov06_02243F50(battleTower, ctx->fieldSystem->saveData);
        break;
    case 50:
        battleTower->partnerID = functionArgument;
        break;
    case 51:
        *destVar = battleTower->partnerID;
        break;
    case 52:
        BattleTower_PickOpponentTrainers(battleTower, ctx->fieldSystem->saveData);
        break;
    case 53:
        *destVar = battleTower->partySlots[functionArgument];
        break;
    case 54:
        *destVar = ov06_02243E74(battleTower, ctx->fieldSystem->saveData, 1);
        break;
    case 55:
        *destVar = BattleTower_GetPartnerParam(battleTower, functionArgument);
        break;
    case 57:
        *destVar = ov06_02243F9C(battleTower, ctx->fieldSystem->saveData);
        break;
    case 100:
        if (battleTower == NULL) {
            *destVar = TRUE;
        } else {
            *destVar = FALSE;
        }
        break;
    default:
        *destVar = 0;
        break;
    }

    return FALSE;
}
