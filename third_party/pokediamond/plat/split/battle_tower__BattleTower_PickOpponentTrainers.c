#include "pch/global_pch.h"
#include "battle_tower.h"

#include <nitro.h>

#include "constants/battle_tower.h"
#include "generated/battle_tower_modes.h"
#include "generated/frontier_trainers.h"
#include "generated/game_records.h"
#include "generated/trainer_score_events.h"

#include "struct_defs/battle_frontier.h"
#include "struct_defs/battle_tower.h"
#include "struct_defs/wifi_battle_tower_data.h"

#include "applications/party_menu/defs.h"
#include "field/field_system.h"
#include "savedata/save_table.h"

#include "battle_frontier_save.h"
#include "battle_frontier_stats.h"
#include "battle_tower_save.h"
#include "battle_tower_trainers.h"
#include "field_overworld_state.h"
#include "field_task.h"
#include "game_records.h"
#include "heap.h"
#include "journal.h"
#include "location.h"
#include "main.h"
#include "math_util.h"
#include "party.h"
#include "player_avatar.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "unk_0206B9D8.h"
#include "vars_flags.h"

typedef struct {
    u16 species;
    u16 item;
} BattleFrontierEligibleMon;

u16 GiveRibbonToPartyMembers(SaveData *saveData, enum PokemonDataParam param, BattleTower *battleTower);
u16 CheckIfRibbonsEarned(BattleTower *battleTower);
void SaveTeamToTowerRecord(BattleTower *battleTower, SaveData *saveData, int param2);

u16 BattleTower_GetPartySizeForChallengeMode(u16 challengeMode);

BOOL CheckIfItemIsAlreadyUsed(BattleFrontierEligibleMon *param0, u16 species, u16 item, int count);

BOOL CheckThatMonsAreAllUnique(BattleFrontierEligibleMon *mons, int numNeeded);

BOOL CheckForValidPartySubset(BattleFrontierEligibleMon *eligibleMons, int numNeeded, int numEligible, int firstCount);

BOOL BattleTower_CheckIfPartyIsEligible(u16 numMonsNeeded, SaveData *saveData, u8 checkItems);

void BattleTower_ResetSystem(void);

void BattleTower_ClearSave(BattleTowerSave *save);

BOOL BattleTower_CheckRunInProgress(BattleTowerSave *save);

void BattleTower_SetCommunicationClubAccessible(FieldSystem *fieldSystem);

void BattleTower_ClearCommunicationClubAccessible(FieldSystem *fieldSystem);

u16 BattleTower_GetLatestStreak(SaveData *saveData, u16 challengeMode);

void sub_0204A030(SaveData *saveData, u8 set);

u16 sub_0204A050(SaveData *saveData);

u16 sub_0204A064(SaveData *saveData);

u16 BattleTower_CheckHaveWifiDownloadData(SaveData *saveData);

void BattleTower_SetNull(BattleTower **battleTower);

BattleTower *BattleTower_Init(SaveData *saveData, u16 resumingFromSave, u16 challengeMode);

void BattleTower_Free(BattleTower *battleTower);

void BattleTower_SelectPokemonFromPartyMenu(BattleTower *battleTower, FieldTask *task, void **partyMenu);

BOOL BattleTower_StorePartySelectionResults(BattleTower *battleTower, void **data, SaveData *saveData);

int BattleTower_CheckDuplicateSpeciesAndHeldItems(BattleTower *battleTower, SaveData *saveData);

BOOL BattleTower_IsTrainerAlreadyUsed(u16 *trainerIDs, u16 trainerID, u16 currOpponentNum);

void BattleTower_PickOpponentTrainers(BattleTower *battleTower, SaveData *saveData)
{
    u16 trainerID, currentRound;

    if (battleTower->challengeMode == BATTLE_TOWER_MODE_MULTI || battleTower->challengeMode == BATTLE_TOWER_MODE_LINK_MULTI) {
        if (battleTower->challengeMode == BATTLE_TOWER_MODE_LINK_MULTI && battleTower->unk_14 > battleTower->roomNum) {
            currentRound = battleTower->unk_14;
        } else {
            currentRound = battleTower->roomNum;
        }

        for (int opponentNum = 0; opponentNum < TOWER_BATTLES_PER_ROUND * 2; opponentNum++) {
            do {
                trainerID = BattleTower_GetOpponentTrainerID(battleTower, currentRound, opponentNum / 2, battleTower->challengeMode);
            } while (BattleTower_IsTrainerAlreadyUsed(battleTower->trainerIDs, trainerID, opponentNum));

            battleTower->trainerIDs[opponentNum] = trainerID;
        }
    } else {
        for (int opponentNum = 0; opponentNum < TOWER_BATTLES_PER_ROUND; opponentNum++) {
            do {
                trainerID = BattleTower_GetOpponentTrainerID(battleTower, battleTower->roomNum, opponentNum, battleTower->challengeMode);
            } while (BattleTower_IsTrainerAlreadyUsed(battleTower->trainerIDs, trainerID, opponentNum));

            battleTower->trainerIDs[opponentNum] = trainerID;
        }
    }
}

u16 BattleTower_GetNextOpponentNum(BattleTower *battleTower);

BOOL BattleTower_HasDefeatedSevenTrainers(BattleTower *battleTower);

void sub_0204A5A0(BattleTower *battleTower, SaveData *saveData, u16 streak);

void sub_0204A5EC(BattleTower *battleTower, SaveData *saveData, u8 didWin, u16 streak);

void BattleTower_UpdateGameRecords(BattleTower *battleTower, SaveData *saveData);

void BattleTower_UpdateGameRecordsAndJournal(BattleTower *battleTower, SaveData *saveData, JournalEntry *journalEntry);

void BattleTower_Save(BattleTower *battleTower);

void BattleTower_InitAllStatTrainers(BattleTower *battleTower);

u16 BattleTower_GetObjectIDFromOpponentID(BattleTower *battleTower, u16 opponentID);

u16 BattleTower_GetChallengeMode(BattleTower *battleTower);

u16 BattleTower_GetBeatPalmer(BattleTower *battleTower);

extern const u8 ov06_02250C48[];
extern const u8 ov06_02250C5C[];

u16 BattleTower_GiveBattlePointsReward(BattleTower *battleTower);

u16 sub_0204AA7C(BattleTower *battleTower, SaveData *saveData);

u16 BattleTower_WifiRankOperation(BattleTower *battleTower, SaveData *saveData, u8 param2);

u16 BattleTower_GiveBeatTycoonRibbon(BattleTower *battleTower, SaveData *saveData);

u16 BattleTower_TryGive50WinsRibbons(BattleTower *battleTower, SaveData *saveData);

u16 BattleTower_SetRngSeeds(BattleTower *battleTower, SaveData *saveData);

u16 GiveRibbonToPartyMembers(SaveData *saveData, enum PokemonDataParam ribbon, BattleTower *battleTower);

u16 CheckIfRibbonsEarned(BattleTower *battleTower);

void CopyPokemonToFrontierMon(FrontierPokemon *frontierMon, Pokemon *mon);

void SaveTeamToTowerRecord(BattleTower *battleTower, SaveData *saveData, int teamIdx);

u8 BattleTower_GetIVsFromTrainerID(u16 battleTowerID);

u16 BattleTower_GetRandom(BattleTower *battleTower);
