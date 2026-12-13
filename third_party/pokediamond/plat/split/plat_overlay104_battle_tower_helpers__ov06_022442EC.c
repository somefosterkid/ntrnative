#include "overlay104/battle_tower_helpers.h"

#include <nitro.h>

#include "constants/battle_tower.h"
#include "constants/charcode.h"
#include "constants/pokemon.h"
#include "generated/ai_flags.h"
#include "generated/battle_tower_modes.h"
#include "generated/moves.h"
#include "generated/species_data_params.h"

#include "struct_defs/battle_tower.h"
#include "struct_defs/frontier_pokemon_base.h"
#include "struct_defs/wifi_battle_tower_data.h"

#include "overlay104/frontier_opponents.h"
#include "overlay104/struct_ov104_02230BE4.h"

#include "battle_tower.h"
#include "battle_tower_save.h"
#include "communication_information.h"
#include "field_battle_data_transfer.h"
#include "flags.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "savedata.h"
#include "trainer_info.h"

#define DUMMY_MON_DATA              \
    .otID = 0x12345678,             \
    .form = 0,                      \
    .personality = 0x98765432,      \
    .hpIV = MAX_IVS_SINGLE_STAT,    \
    .atkIV = MAX_IVS_SINGLE_STAT,   \
    .defIV = MAX_IVS_SINGLE_STAT,   \
    .speedIV = MAX_IVS_SINGLE_STAT, \
    .spAtkIV = MAX_IVS_SINGLE_STAT, \
    .spDefIV = MAX_IVS_SINGLE_STAT, \
    .setSpeciesAsNickname = 0,      \
    .hpEV = 32,                     \
    .atkEV = 32,                    \
    .defEV = 32,                    \
    .speedEV = 32,                  \
    .spAtkEV = 32,                  \
    .spDefEV = 32,                  \
    .move0PPUps = 0,                \
    .move1PPUps = 0,                \
    .move2PPUps = 0,                \
    .move3PPUps = 0,                \
    .language = 0,                  \
    .ability = 0,                   \
    .friendship = MAX_FRIENDSHIP_VALUE

extern const FrontierPokemon sDummyFrontierPokemon[17];

#define DUMMY_TRAINER_DATA         \
    .trainerID = 0x12345678,       \
    .objectID = 0,                 \
    .winMsg = { 0xFFFF, 1, 0, 0 }, \
    .loseMsg = { 0xFFFF, 2, 0, 0 }

extern const FrontierTrainer sDummyFrontierTrainers[7];

typedef struct BattleTowerDummyTrainer {
    u16 objectID;
    u8 mons[4];
} BattleTowerDummyTrainer;

extern const BattleTowerDummyTrainer sDummyTrainerParties[7];

static int BattleTower_GetPokemonDataNarcID(u8 challengeMode);
static int BattleFrontier_GetTrainerDataNarcID(u8 challengeMode);
BOOL BattleTower_CreateRandomTrainerParty(BattleTower *battleTower, FrontierTrainerBase *trData, u16 battleTowerTrainerID, FrontierPokemon *mon, u8 partySize, u16 *species, u16 *items, BattleTowerPartnerData *trainer, enum HeapID heapID);
void BattleTower_CreateDummyWiFiTrainer(FrontierOpponent *opponent, const u8 opponentID);
static u32 BattleTower_InitFrontierPokemon(BattleTower *battleTower, FrontierPokemon *mon, u16 setID, u32 otID, u32 givenPersonality, u8 ivs, u8 partyIndex, BOOL giveReservedItem, enum HeapID heapID);
static u32 BattleTower_GetBattleTypeFromChallengeMode(u8 challengeMode);
static void FieldBattleDTO_InitBattleTowerTrainer(FieldBattleDTO *battleDTO, FrontierOpponent *opponent, int partySize, int battlerId, enum HeapID heapID);
static int BattleTower_AreAllConnectedGamesPlatinum(u8 challengeMode);

BOOL BattleTower_CreateTrainerParty(BattleTower *battleTower, FrontierOpponent *opponent, u16 battleTowerTrainerID, int partySize, u16 *species, u16 *items, BattleTowerPartnerData *trainer, enum HeapID heapID);

BOOL BattleTower_CreateRandomTrainerParty(BattleTower *battleTower, FrontierTrainerBase *trData, u16 battleTowerTrainerID, FrontierPokemon *mon, u8 partySize, u16 *species, u16 *items, BattleTowerPartnerData *trainer, enum HeapID heapID);

void BattleTower_CreateWiFiTrainerParty(SaveData *saveData, FrontierOpponent *oppponent, const u8 opponentID);

void BattleTower_CreateDummyWiFiTrainer(FrontierOpponent *opponent, const u8 opponentID)
{
    int i;
    MI_CpuClear8(opponent, sizeof(FrontierOpponent));

    const FrontierTrainer *trainer = &(sDummyFrontierTrainers[opponentID]);
    const FrontierPokemon *sDummyMons = sDummyFrontierPokemon;
    const BattleTowerDummyTrainer *sDummyTrainers = &sDummyTrainerParties[opponentID];

    MI_CpuCopy8(trainer, &opponent->trainer, sizeof(FrontierTrainer));
    opponent->trainer.objectID = sDummyTrainers->objectID;

    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(&sDummyMons[sDummyTrainers->mons[i]], &opponent->pokemon[i], sizeof(FrontierPokemon));
    }
}

extern const u16 sBattleTowerReservedItems[4];

u32 BattleTower_InitFrontierPokemon(BattleTower *battleTower, FrontierPokemon *mon, u16 setID, u32 otID, u32 givenPersonality, u8 ivs, u8 partyIndex, BOOL giveReservedItem, enum HeapID heapID);

FieldBattleDTO *BattleTower_SetupBattle(BattleTower *battleTower, FieldFrontierDTO *fieldData);

void FieldBattleDTO_InitBattleTowerTrainer(FieldBattleDTO *battleDTO, FrontierOpponent *opponent, int partySize, int battlerId, enum HeapID heapID);

u32 BattleTower_GetBattleTypeFromChallengeMode(u8 challengeMode);

void BattleTower_SetIsRetiringFlag(BattleTower *battleTower, u16 isRetiring);

u16 BattleTower_CheckIsRetiring(BattleTower *battleTower, const u16 *payload);

int BattleTower_GetPokemonDataNarcID(u8 challengeMode);

int BattleFrontier_GetTrainerDataNarcID(u8 challengeMode);

int BattleTower_GetTrainerMessagesBankID(u8 challengeMode);

int BattleTower_AreAllConnectedGamesPlatinum(u8 challengeMode);
