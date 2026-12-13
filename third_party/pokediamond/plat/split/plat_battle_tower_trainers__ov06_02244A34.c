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

void BattleTower_SendPlayerData(BattleTower *battleTower, SaveData *saveData);

void BattleTower_SendTrainers(BattleTower *battleTower);

void BattleTower_SendShouldRetire(BattleTower *battleTower, BOOL shouldRetire);

extern const u16 sBattleTowerOpponentPools[8][2];

extern const u16 sBattleTowerBossOpponentPools[8][2];

u16 BattleTower_GetOpponentTrainerID(BattleTower *battleTower, u8 currentRound, u8 opponentNum, int challengeMode);

FrontierTrainerBase *BattleTower_GetTrainer(FrontierOpponent *trainer, u16 trainerID, enum HeapID heapID);

extern const u16 sBattleTowerReservedItems[4];

u32 InitFrontierPokemon(BattleTower *battleTower, FrontierPokemon *mon, u16 monSetID, u32 otID, u32 personality, u8 ivs, u8 index, BOOL giveReservedItem, enum HeapID heapID);

BOOL BattleTower_InitStatTrainer(BattleTower *battleTower, FrontierOpponent *partner, u16 partnerBattleTowerID, int partysize, u16 *playersSpecies, u16 *playersItems, BattleTowerPartnerData *trainer, enum HeapID heapID)
{
    BOOL hadConflicts = FALSE;
    FrontierTrainerBase *trainerData = BattleTower_GetTrainer(partner, partnerBattleTowerID, heapID);
    hadConflicts = InitStatTrainer(battleTower, trainerData, partnerBattleTowerID, &partner->pokemon[0], partysize, playersSpecies, playersItems, trainer, heapID);

    Heap_Free(trainerData);

    return hadConflicts;
}

void BattleTower_RestoreStatTrainer(BattleTower *battleTower, FrontierOpponent *partner, u16 partnerBattleTowerID, BOOL useDefaultItems, const BattleTowerPartnerData *partnerSavedData, enum HeapID heapID)
{
    u8 ivs = 0;
    FrontierTrainerBase *trainerBase = BattleTower_GetTrainer(partner, partnerBattleTowerID, heapID);
    ivs = BattleTower_GetIVsFromTrainerID(partnerBattleTowerID);

    for (int i = 0; i < 2; i++) {
        InitFrontierPokemon(battleTower, &partner->pokemon[i], partnerSavedData->monSetIDs[i], partnerSavedData->otID, partnerSavedData->personalities[i], ivs, i, useDefaultItems, heapID);
    }

    Heap_Free(trainerBase);
}

BOOL InitStatTrainer(BattleTower *battleTower, FrontierTrainerBase *trainerData, u16 partnerBattleTowerID, FrontierPokemon *mons, u8 partySize, u16 *playersSpecies, u16 *playersItems, BattleTowerPartnerData *partner, enum HeapID heapID)
{
    int i;
    u8 ivs;
    u8 random;
    u32 otID;
    int setID;
    int setIDs[BT_DOUBLES_PARTY_SIZE];
    u32 personalities[BT_DOUBLES_PARTY_SIZE];
    int partyIndex, dupeItemFailsafeCount;
    BOOL giveReservedItem = FALSE;
    FrontierPokemonBase monDataPrev;
    FrontierPokemonBase monDataCurr;

    GF_ASSERT(partySize <= BT_DOUBLES_PARTY_SIZE);

    partyIndex = 0;
    dupeItemFailsafeCount = 0;

    while (partyIndex != partySize) {
        u8 rand = BattleTower_GetRandom(battleTower) % trainerData->numSets;
        setID = trainerData->setIDs[rand];

        BattleTower_GetPokemonBase(&monDataCurr, setID);

        for (i = 0; i < partyIndex; i++) {
            BattleTower_GetPokemonBase(&monDataPrev, setIDs[i]);

            if (monDataPrev.species == monDataCurr.species) {
                break;
            }
        }

        if (i != partyIndex) {
            continue;
        }

        if (playersSpecies != NULL) {
            for (i = 0; i < partySize; i++) {
                if (playersSpecies[i] == monDataCurr.species) {
                    break;
                }
            }

            if (i != partySize) {
                continue;
            }
        }

        if (dupeItemFailsafeCount < 50) {
            for (i = 0; i < partyIndex; i++) {
                BattleTower_GetPokemonBase(&monDataPrev, setIDs[i]);

                if (monDataPrev.item && monDataPrev.item == monDataCurr.item) {
                    break;
                }
            }

            if (i != partyIndex) {
                dupeItemFailsafeCount++;
                continue;
            }

            if (playersItems != NULL) {
                for (i = 0; i < partySize; i++) {
                    if (playersItems[i] == monDataCurr.item && playersItems[i] != 0) {
                        break;
                    }
                }

                if (i != partySize) {
                    dupeItemFailsafeCount++;
                    continue;
                }
            }
        }

        setIDs[partyIndex] = setID;
        partyIndex++;
    }

    ivs = BattleTower_GetIVsFromTrainerID(partnerBattleTowerID);
    otID = BattleTower_GetRandom(battleTower) | (BattleTower_GetRandom(battleTower) << 16);

    if (dupeItemFailsafeCount >= 50) {
        giveReservedItem = TRUE;
    }

    for (i = 0; i < partyIndex; i++) {
        personalities[i] = InitFrontierPokemon(battleTower, &mons[i], setIDs[i], otID, 0, ivs, i, giveReservedItem, heapID);
    }

    if (partner == NULL) {
        return giveReservedItem;
    }

    partner->otID = otID;

    for (i = 0; i < 2; i++) {
        partner->monSetIDs[i] = setIDs[i];
        partner->personalities[i] = personalities[i];
    }

    return giveReservedItem;
}

void *BattleTower_GetTrainerBase(u16 trainerID, enum HeapID heapID);

void BattleTower_GetPokemonBase(FrontierPokemonBase *monData, int narcIdx);
