#include "battle_tower_trainers.h"

#include <nitro.h>

#include "constants/battle_frontier.h"
#include "constants/battle_tower.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/battle_tower_modes.h"
#include "generated/frontier_trainers.h"
#include "generated/object_events_gfx.h"
#include "generated/species_data_params.h"
#include "generated/trainer_classes.h"

#include "struct_defs/battle_tower.h"
#include "struct_defs/frontier_pokemon_base.h"
#include "struct_defs/frontier_trainer_base.h"
#include "struct_defs/wifi_battle_tower_data.h"

#include "field/field_system.h"

#include "assert.h"
#include "battle_tower.h"
#include "battle_tower_save.h"
#include "communication_system.h"
#include "flags.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "trainer_info.h"

BOOL InitStatTrainer(BattleTower *battleTower, FrontierTrainerBase *trainerData, u16 partnerBattleTowerID, FrontierPokemon *param3, u8 partySize, u16 *param5, u16 *param6, BattleTowerPartnerData *param7, enum HeapID heapID);
static void *BattleTower_GetTrainerBase(u16 trainerID, enum HeapID heapID);
void BattleTower_GetPokemonBase(FrontierPokemonBase *monData, int narcIdx);

extern const u16 sTrainerClassToObjectID[63][2];

StringTemplate *BattleFrontier_MakeSeenBanlistSpeciesMsg(SaveData *saveData, u16 numPokemonRequired, u16 unused2, u8 unused3, u8 *outNumBannedSeen);

u16 BattleTower_GetObjectIDFromTrainerClass(u8 trainerClass);

u16 BattleTower_ReceivePlayerData(FieldSystem *fieldSystem, const u16 *recvBuf);

u16 BattleTower_ReceiveTrainers(FieldSystem *fieldSystem, const u16 *recvBuf);

BOOL BattleTower_ReceiveShouldRetire(FieldSystem *fieldSystem, const u16 *recvBuf);

void BattleTower_SendPlayerData(BattleTower *battleTower, SaveData *saveData)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(saveData);

    battleTower->commPayload[0] = TrainerInfo_Gender(trainerInfo);
    Party *pary = SaveData_GetParty(saveData);

    for (int i = 0; i < 2; i++) {
        battleTower->commPayload[1 + i] = Pokemon_GetValue(Party_GetPokemonBySlotIndex(pary, battleTower->partySlots[i]), MON_DATA_SPECIES, NULL);
    }

    battleTower->commPayload[3] = WifiBattleTowerRecord_UpdateRoomNum(battleTower->wifiRecord, 3, 0);
}

void BattleTower_SendTrainers(BattleTower *battleTower)
{
    MI_CpuCopy8(battleTower->trainerIDs, battleTower->commPayload, TOWER_BATTLES_PER_ROUND * 2 * sizeof(u16));
}

void BattleTower_SendShouldRetire(BattleTower *battleTower, BOOL shouldRetire)
{
    battleTower->isRetiring = shouldRetire;
    battleTower->commPayload[0] = shouldRetire;
}

extern const u16 sBattleTowerOpponentPools[8][2];

extern const u16 sBattleTowerBossOpponentPools[8][2];

u16 BattleTower_GetOpponentTrainerID(BattleTower *battleTower, u8 currentRound, u8 opponentNum, int challengeMode);

FrontierTrainerBase *BattleTower_GetTrainer(FrontierOpponent *trainer, u16 trainerID, enum HeapID heapID);

extern const u16 sBattleTowerReservedItems[4];

u32 InitFrontierPokemon(BattleTower *battleTower, FrontierPokemon *mon, u16 monSetID, u32 otID, u32 personality, u8 ivs, u8 index, BOOL giveReservedItem, enum HeapID heapID);

BOOL BattleTower_InitStatTrainer(BattleTower *battleTower, FrontierOpponent *partner, u16 partnerBattleTowerID, int partysize, u16 *playersSpecies, u16 *playersItems, BattleTowerPartnerData *trainer, enum HeapID heapID);

void BattleTower_RestoreStatTrainer(BattleTower *battleTower, FrontierOpponent *partner, u16 partnerBattleTowerID, BOOL useDefaultItems, const BattleTowerPartnerData *partnerSavedData, enum HeapID heapID);

BOOL InitStatTrainer(BattleTower *battleTower, FrontierTrainerBase *trainerData, u16 partnerBattleTowerID, FrontierPokemon *mons, u8 partySize, u16 *playersSpecies, u16 *playersItems, BattleTowerPartnerData *partner, enum HeapID heapID);

void *BattleTower_GetTrainerBase(u16 trainerID, enum HeapID heapID);

void BattleTower_GetPokemonBase(FrontierPokemonBase *monData, int narcIdx);
