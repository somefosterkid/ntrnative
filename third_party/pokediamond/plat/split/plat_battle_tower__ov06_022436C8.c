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

void BattleTower_SelectPokemonFromPartyMenu(BattleTower *battleTower, FieldTask *task, void **partyMenu)
{
    BattleTower_SelectPokemon(task, partyMenu, PARTY_MENU_MODE_BATTLE_TOWER, 0, battleTower->partySize, battleTower->partySize, 100, 0);
}

BOOL BattleTower_StorePartySelectionResults(BattleTower *battleTower, void **data, SaveData *saveData)
{
    PartyMenu *partyMenu = *data;

    if (partyMenu->menuSelectionResult != 0 || partyMenu->selectedMonSlot == PARTY_MENU_SLOT_CANCEL) {
        Heap_Free(*data);
        *data = NULL;
        return FALSE;
    }

    Party *pary = SaveData_GetParty(saveData);

    for (u16 i = 0; i < battleTower->partySize; i++) {
        battleTower->partySlots[i] = partyMenu->selectionOrder[i] - 1;
        Pokemon *mon = Party_GetPokemonBySlotIndex(pary, battleTower->partySlots[i]);
        battleTower->selectedSpecies[i] = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
        battleTower->selectedItems[i] = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
    }

    Heap_Free(*data);
    *data = NULL;
    return TRUE;
}

int BattleTower_CheckDuplicateSpeciesAndHeldItems(BattleTower *battleTower, SaveData *saveData)
{
    u16 species[4], heldItems[4];
    Party *party = SaveData_GetParty(saveData);

    for (u16 i = 0; i < battleTower->partySize; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, battleTower->partySlots[i]);
        species[i] = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
        heldItems[i] = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);

        if (i == 0) {
            continue;
        }

        for (u16 j = 0; j < i; j++) {
            if (species[i] == species[j]) {
                return 1;
            }

            if (heldItems[i] != 0 && heldItems[i] == heldItems[j]) {
                return 2;
            }
        }
    }

    return 0;
}

BOOL BattleTower_IsTrainerAlreadyUsed(u16 *trainerIDs, u16 trainerID, u16 currOpponentNum)
{
    for (u16 opponentNum = 0; opponentNum < currOpponentNum; opponentNum++) {
        if (trainerIDs[opponentNum] == trainerID) {
            return TRUE;
        }
    }

    return FALSE;
}

void BattleTower_PickOpponentTrainers(BattleTower *battleTower, SaveData *saveData);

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
