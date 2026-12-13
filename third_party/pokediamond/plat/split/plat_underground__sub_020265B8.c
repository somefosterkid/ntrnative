#include "underground.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"
#include "constants/items.h"
#include "constants/map_object.h"
#include "generated/goods.h"
#include "generated/sphere_types.h"
#include "generated/traps.h"

#include "underground/mining.h"
#include "underground/secret_bases.h"

#include "heap.h"
#include "math_util.h"
#include "play_time.h"
#include "rtc.h"
#include "savedata.h"
#include "system.h"
#include "trainer_info.h"

#define FLAG_CAPTURED_COUNT_PLATINUM 50
#define FLAG_CAPTURED_COUNT_GOLD     10
#define FLAG_CAPTURED_COUNT_SILVER   3
#define FLAG_CAPTURED_COUNT_BRONZE   1
#define FLAG_CAPTURED_COUNT_NORMAL   0

#define MINING_TREASURE_START MINING_TREASURE_OVAL_STONE

#define MINING_PLATES_START MINING_TREASURE_FLAME_PLATE
#define MINING_PLATES_MAX   MINING_TREASURE_IRON_PLATE

#define CONDENSE_HIGH_BITS(x, z) ((x & 0xF00) >> 8) + ((z & 0xF00) >> 4)
#define GET_X_HIGH_BITS(field)   ((field << 8) & 0xF00)
#define GET_Z_HIGH_BITS(field)   ((field << 4) & 0xF00)

enum GiftPenaltyState {
    GIFT_PENALTY_STATE_NONE = 0,
    GIFT_PENALTY_STATE_PRIMED,
    GIFT_PENALTY_STATE_ACTIVE,
};

void Underground_UpdatePlacedGoodSlots(Underground *underground, int startSlot, int modifier);

extern u16 sMiningItems[];

int Underground_SaveSize(void);

int SecretBase_Size(void);

int UndergroundRecord_Size(void);

UndergroundRecord *UndergroundRecord_Init(enum HeapID heapID);

void Underground_Init(Underground *underground);

int Underground_FindEmptyGoodsSlotBag(Underground *underground);

int Underground_FindEmptySphereSlot(Underground *underground);

int Underground_FindEmptyTreasureSlot(Underground *underground);

int Underground_FindEmptyTrapSlot(Underground *underground);

void Underground_HandleDailyEvents(SaveData *saveData, int daysPassed);

void Underground_ProgressGiftPenalty(SaveData *saveData, s32 minutes, BOOL hasTimePenalty);

void Underground_UpdateGiftPenaltyState(SaveData *saveData);

void Underground_SetGiftPenaltyPrimedFlag(SaveData *saveData);

void Underground_ClearGiftPenaltyPrimedFlag(SaveData *saveData);

BOOL Underground_CanExchangeGifts(SaveData *saveData);

void Underground_SetUnusedCollectedOrbFlag(Underground *underground);

void Underground_StoreRegisteredFlagOwnerInfo(Underground *underground, const TrainerInfo *info);

TrainerInfo *Underground_GetRegisteredFlagOwnerInfo(const Underground *underground, enum HeapID heapID, int offset);

u32 Underground_GetRandomSeed(Underground *underground);

int Underground_ConvertTreasureToBagItem(int treasureID);

BOOL Underground_TryAddGoodPC(Underground *underground, enum Good goodID);

BOOL Underground_IsRoomForGoodsInPC(Underground *underground, int unused);

int Underground_GetGoodsCountPC(Underground *underground);

int Underground_GetGoodAtSlotPC(Underground *underground, int slot);

enum Good Underground_RemoveGoodAtSlotPC(Underground *underground, int slot);

void Underground_MoveGoodPC(Underground *underground, int origSlot, int slotToMoveAfter);

int Underground_AddPlacedGood(Underground *underground, int slot, int index);

BOOL Underground_IsGoodAtSlotPlacedInBase(Underground *underground, int slot);

void Underground_RemovePlacedGood(Underground *underground, int index);

void Underground_InitPlacedGoodSlots(Underground *underground);

void Underground_UpdatePlacedGoodSlots(Underground *underground, int startSlot, int modifier);

int Underground_GetGoodsCountBag(Underground *underground);

int Underground_GetGoodAtSlotBag(Underground *underground, int slot);

int Underground_RemoveGoodAtSlotBag(Underground *underground, int slot);

BOOL Underground_TryAddGoodBag(Underground *underground, enum Good goodID);

void Underground_MoveGoodBag(Underground *underground, int origSlot, int slotToMoveAfter);

int Underground_GetSphereCount(Underground *underground);

int Underground_GetSphereTypeAtSlot(Underground *underground, int slot);

int Underground_GetSphereSizeAtSlot(Underground *underground, int slot);

int Underground_RemoveSphereAtSlot(Underground *underground, int slot);

BOOL Underground_TryAddSphere(Underground *underground, enum SphereType sphereType, int sphereSize);

void Underground_MoveSphereInInventory(Underground *underground, int origSlot, int slotToMoveAfter);

int Underground_GetTreasureCount(Underground *underground);

int Underground_GetTreasureAtSlot(Underground *underground, int slot);

int Underground_RemoveTreasureAtSlot(Underground *underground, int slot);

BOOL Underground_TryAddTreasure(Underground *underground, int treasureID);

void Underground_MoveTreasureInInventory(Underground *underground, int origSlot, int slotToMoveAfter);

int Underground_GetTrapCount(Underground *underground);

int Underground_GetTrapAtSlot(Underground *underground, int slot);

int Underground_RemoveTrapAtSlot(Underground *underground, int slot);

BOOL Underground_TryAddTrap(Underground *underground, enum Trap trapID);

void Underground_MoveTrapInInventory(Underground *underground, int origSlot, int slotToMoveAfter);

void Underground_SaveSpawnedTrap(Underground *underground, enum Trap trapID, int index, int x, int z);

int Underground_GetSpawnedTrapIDAtIndex(Underground *underground, int index);

int Underground_GetSpawnedTrapXCoordAtIndex(Underground *underground, int index);

int Underground_GetSpawnedTrapZCoordAtIndex(Underground *underground, int index);

void Underground_RemoveSpawnedTrapAtIndex(Underground *underground, int index);

void Underground_SavePlacedTrap(Underground *underground, enum Trap trapID, int index, int x, int z, int spawnedIndex);

int Underground_GetPlacedTrapIDAtIndex(Underground *underground, int index);

int Underground_GetPlacedTrapXCoordAtIndex(Underground *underground, int index);

int Underground_GetPlacedTrapZCoordAtIndex(Underground *underground, int index);

// spawned indices don't apply to manually placed traps for obvious reasons, so this is completely pointless
int Underground_GetPlacedTrapSpawnedIndexAtIndex(Underground *underground, int index);

void Underground_SaveBuriedSphere(Underground *underground, int type, int index, int x, int z, int initialSize, int growth);

int Underground_GetBuriedSphereTypeAtIndex(Underground *underground, int index);

int Underground_GetBuriedSphereXCoordAtIndex(Underground *underground, int index);

int Underground_GetBuriedSphereZCoordAtIndex(Underground *underground, int index);

int Underground_GetBuriedSphereInitialSizeAtIndex(Underground *underground, int index);

int Underground_GetBuriedSphereGrowthAtIndex(Underground *underground, int index);

int Underground_TryAddMiningSpot(Underground *underground, int x, int z);

void Underground_RemoveMiningSpotAtIndex(Underground *underground, int index)
{
    GF_ASSERT(index < MAX_MINING_SPOTS + 5);
    MI_CpuFill8(underground->miningSpotCoordinates[index], 0, CONDENSED_COORDS_BYTE_COUNT);
}

int Underground_GetMiningSpotXCoordAtIndex(Underground *underground, int index)
{
    int x = underground->miningSpotCoordinates[index][X_LOW_BITS_INDEX];

    x += GET_X_HIGH_BITS(underground->miningSpotCoordinates[index][HIGH_BITS_INDEX]);
    return x;
}

int Underground_GetMiningSpotZCoordAtIndex(Underground *underground, int index)
{
    int z = underground->miningSpotCoordinates[index][Z_LOW_BITS_INDEX];

    z += GET_Z_HIGH_BITS(underground->miningSpotCoordinates[index][HIGH_BITS_INDEX]);
    return z;
}

BOOL Underground_HasPlayerNeverMined(Underground *underground)
{
    return underground->hasMined == FALSE;
}

void Underground_SetHasMined(Underground *underground)
{
    underground->hasMined = TRUE;
}

BOOL Underground_ShouldSpawnNewBuriedObjects(Underground *underground)
{
    return underground->shouldSpawnNewBuriedObjects;
}

void Underground_FlagSpawnedNewBuriedObjects(Underground *underground)
{
    underground->shouldSpawnNewBuriedObjects = FALSE;
}

void Underground_SetPlateMined(Underground *underground, int miningItemID)
{
    if (miningItemID < MINING_PLATES_START || MINING_PLATES_MAX < miningItemID) {
        return;
    }

    underground->minedPlates |= (0x1 << (miningItemID - MINING_PLATES_START));
}

BOOL Underground_HasPlateNeverBeenMined(Underground *underground, int miningItemID)
{
    if (miningItemID < MINING_PLATES_START || MINING_PLATES_MAX < miningItemID) {
        return TRUE;
    }

    if (underground->minedPlates & (0x1 << (miningItemID - MINING_PLATES_START))) {
        return FALSE;
    }

    return TRUE;
}

void Underground_IncrementStepCount(Underground *underground)
{
    if (underground->stepCount >= 100 - 1) {
        underground->stepCount = 0;
    } else {
        underground->stepCount++;
    }
}

int Underground_GetStepCount(Underground *underground)
{
    return underground->stepCount;
}

void SecretBase_Init(SecretBase *secretBase)
{
    MI_CpuFill8(secretBase, 0, sizeof(SecretBase));
}

void SecretBase_Clear(SecretBase *secretBase)
{
    MI_CpuClear8(secretBase->placedGoods, MAX_PLACED_GOODS * sizeof(PlacedGood));
    MI_CpuClear8(secretBase->boulders, MAX_BASE_BOULDERS * sizeof(SecretBaseBoulder));

    secretBase->entranceX = 0;
    secretBase->entranceZ = 0;
    secretBase->entranceDir = DIR_NORTH;
    secretBase->active = FALSE;
}

void SecretBase_SetInactive(SecretBase *secretBase)
{
    secretBase->active = FALSE;
}

void SecretBase_AddGoodAtIndex(SecretBase *secretBase, int index, enum Good goodID, int x, int z)
{
    GF_ASSERT(index < MAX_SECRET_BASE_GOODS);
    GF_ASSERT(x < SECRET_BASE_WIDTH);
    GF_ASSERT(z < SECRET_BASE_DEPTH);
    GF_ASSERT(secretBase);

    if (index == 0) {
        return;
    } else if (index < MAX_PLACED_GOODS + 1) {
        secretBase->placedGoods[index - 1].x = x;
        secretBase->placedGoods[index - 1].z = z;
        secretBase->placedGoods[index - 1].goodID = goodID;
    } else {
        secretBase->boulders[index - 1 - MAX_PLACED_GOODS].x = x;
        secretBase->boulders[index - 1 - MAX_PLACED_GOODS].z = z;
    }
}

void SecretBase_SetGoodCoordsAtIndex(SecretBase *secretBase, int index, int x, int z)
{
    enum Good goodID = SecretBase_GetGoodIDAtIndex(secretBase, index);
    SecretBase_AddGoodAtIndex(secretBase, index, goodID, x, z);
}

int SecretBase_GetPCGoodID(const SecretBase *secretBase)
{
    int numFlags = secretBase->undergroundRecord.capturedFlagCount;

    if (numFlags >= FLAG_CAPTURED_COUNT_PLATINUM) {
        return UG_GOOD_PC_PLATINUM_FLAG;
    } else if (numFlags >= FLAG_CAPTURED_COUNT_GOLD) {
        return UG_GOOD_PC_GOLD_FLAG;
    } else if (numFlags >= FLAG_CAPTURED_COUNT_SILVER) {
        return UG_GOOD_PC_SILVER_FLAG;
    } else if (numFlags >= FLAG_CAPTURED_COUNT_BRONZE) {
        return UG_GOOD_PC_BRONZE_FLAG;
    }

    return UG_GOOD_PC_NORMAL_FLAG;
}

int SecretBase_GetGoodIDAtIndex(const SecretBase *secretBase, int index)
{
    GF_ASSERT(index < MAX_SECRET_BASE_GOODS);

    if (index == 0) {
        return SecretBase_GetPCGoodID(secretBase);
    } else if (index < (MAX_PLACED_GOODS + 1)) {
        return secretBase->placedGoods[index - 1].goodID;
    } else if (secretBase->boulders[index - 1 - MAX_PLACED_GOODS].x != 0 && secretBase->boulders[index - 1 - MAX_PLACED_GOODS].z != 0) {
        return UG_GOOD_BIG_BOULDER;
    }

    return UG_GOOD_NONE;
}

int SecretBase_GetGoodXCoordAtIndex(const SecretBase *secretBase, int index)
{
    GF_ASSERT(index < MAX_SECRET_BASE_GOODS);

    if (index == 0) {
        return PC_COORDINATE_X;
    } else if (index < (MAX_PLACED_GOODS + 1)) {
        return secretBase->placedGoods[index - 1].x;
    }

    return secretBase->boulders[index - 1 - MAX_PLACED_GOODS].x;
}

int SecretBase_GetGoodZCoordAtIndex(const SecretBase *secretBase, int index)
{
    GF_ASSERT(index < MAX_SECRET_BASE_GOODS);

    if (index == 0) {
        return PC_COORDINATE_Z;
    } else if (index < MAX_PLACED_GOODS + 1) {
        return secretBase->placedGoods[index - 1].z;
    }

    return secretBase->boulders[index - 1 - MAX_PLACED_GOODS].z;
}

int SecretBase_GetUnremovableBoulderCount(const SecretBase *secretBase)
{
    if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_PLATINUM) {
        return 0;
    } else if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_GOLD) {
        return 6;
    } else if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_SILVER) {
        return 11;
    } else if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_BRONZE) {
        return 15;
    }

    return MAX_BASE_BOULDERS;
}

int SecretBase_GetPlacedGoodsLimit(const SecretBase *secretBase)
{
    if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_PLATINUM) {
        return MAX_PLACED_GOODS;
    } else if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_GOLD) {
        return MAX_PLACED_GOODS;
    } else if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_SILVER) {
        return MAX_PLACED_GOODS;
    } else if (secretBase->undergroundRecord.capturedFlagCount >= FLAG_CAPTURED_COUNT_BRONZE) {
        return 12;
    }

    return 10;
}

int UndergroundRecord_GetTrainerScore(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->trainerScore;
}

BOOL UndergroundRecord_HasPlatBaseFlag(const UndergroundRecord *undergroundRecord)
{
    return UndergroundRecord_GetFlagRank(undergroundRecord) == BASE_FLAG_PLATINUM;
}

void UndergroundRecord_SetTrainerScore(UndergroundRecord *undergroundRecord, int trainerScore)
{
    undergroundRecord->trainerScore = trainerScore;
}

int UndergroundRecord_GetPeopleMet(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->peopleMet;
}

void UndergroundRecord_IncrementPeopleMet(UndergroundRecord *undergroundRecord, int unused)
{
    if (undergroundRecord->peopleMet < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->peopleMet++;
    }
}

int UndergroundRecord_GetNumGiftsGiven(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numGiftsGiven;
}

void UndergroundRecord_IncrementGiftsGiven(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->numGiftsGiven < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->numGiftsGiven++;
    }
}

void UndergroundRecord_IncrementFlagsStolen(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->flagsStolen < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->flagsStolen++;
    }
}

enum BaseFlagType UndergroundRecord_GetFlagRank(const UndergroundRecord *undergroundRecord)
{
    int capturedFlagCount = undergroundRecord->capturedFlagCount;

    if (capturedFlagCount >= FLAG_CAPTURED_COUNT_PLATINUM) {
        return BASE_FLAG_PLATINUM;
    } else if (capturedFlagCount >= FLAG_CAPTURED_COUNT_GOLD) {
        return BASE_FLAG_GOLD;
    } else if (capturedFlagCount >= FLAG_CAPTURED_COUNT_SILVER) {
        return BASE_FLAG_SILVER;
    } else if (capturedFlagCount >= FLAG_CAPTURED_COUNT_BRONZE) {
        return BASE_FLAG_BRONZE;
    }

    return BASE_FLAG_NORMAL;
}

int UndergroundRecord_GetCapturedFlagCount(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->capturedFlagCount;
}

void UndergroundRecord_IncrementCapturedFlagCount(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->capturedFlagCount < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->capturedFlagCount++;
    }
}

int UndergroundRecord_GetNumSpheresDug(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numSpheresDug;
}

void UndergroundRecord_AddNumSpheresDug(UndergroundRecord *undergroundRecord, int amount)
{
    if (amount > 0 && undergroundRecord->numSpheresDug > MAX_UNDERGROUND_RECORD_VALUE - amount) {
        undergroundRecord->numSpheresDug = MAX_UNDERGROUND_RECORD_VALUE;
    } else {
        undergroundRecord->numSpheresDug += amount;
    }
}

int UndergroundRecord_GetNumFossilsDug(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numFossilsDug;
}

void UndergroundRecord_AddNumFossilsDug(UndergroundRecord *undergroundRecord, int amount)
{
    if (amount > 0 && undergroundRecord->numFossilsDug > MAX_UNDERGROUND_RECORD_VALUE - amount) {
        undergroundRecord->numFossilsDug = MAX_UNDERGROUND_RECORD_VALUE;
    } else {
        undergroundRecord->numFossilsDug += amount;
    }
}

void Underground_AddNumNonFossilsDug(UndergroundRecord *undergroundRecord, int amount)
{
    if (amount > 0 && undergroundRecord->numNonFossilsDug > MAX_UNDERGROUND_RECORD_VALUE - amount) {
        undergroundRecord->numNonFossilsDug = MAX_UNDERGROUND_RECORD_VALUE;
    } else {
        undergroundRecord->numNonFossilsDug += amount;
    }
}

int UndergroundRecord_GetNumTrapHits(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numTrapHits;
}

void UndergroundRecord_IncrementNumTrapHits(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->numTrapHits < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->numTrapHits++;
    }
}

int UndergroundRecord_GetNumTrapsTriggered(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numTrapsTriggered;
}

void UndergroundRecord_IncrementNumTrapsTriggered(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->numTrapsTriggered < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->numTrapsTriggered++;
    }
}

int UndergroundRecord_GetNumPlayersHelped(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numPlayersHelped;
}

void UndergroundRecord_IncrementNumPlayersHelped(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->numPlayersHelped < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->numPlayersHelped++;
    }
}

int UndergroundRecord_GetGiftsReceived(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->numGiftsReceived;
}

void UndergroundRecord_IncrementGiftsReceived(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->numGiftsReceived < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->numGiftsReceived++;
    }
}

int UndergroundRecord_GetTimesFlagTaken(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->timesFlagTaken;
}

void UndergroundRecord_IncrementTimesFlagTaken(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->timesFlagTaken < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->timesFlagTaken++;
    }
}

int UndergroundRecord_GetFlagsRecovered(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->flagsRecovered;
}

void UndergroundRecord_IncrementFlagsRecovered(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->flagsRecovered < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->flagsRecovered++;
    }
}

int UndergroundRecord_GetTimesBaseMoved(const UndergroundRecord *undergroundRecord)
{
    return undergroundRecord->timesBaseMoved;
}

void UndergroundRecord_IncrementTimesBaseMoved(UndergroundRecord *undergroundRecord)
{
    if (undergroundRecord->timesBaseMoved < MAX_UNDERGROUND_RECORD_VALUE) {
        undergroundRecord->timesBaseMoved++;
    }
}

void SecretBase_SetEntrance(SecretBase *secretBase, int x, int z, int dir)
{
    secretBase->entranceX = x;
    secretBase->entranceZ = z;
    secretBase->entranceDir = dir;
    secretBase->active = TRUE;
}

int SecretBase_GetEntranceXCoord(const SecretBase *secretBase)
{
    return secretBase->entranceX;
}

int SecretBase_GetEntranceZCoord(const SecretBase *secretBase)
{
    return secretBase->entranceZ;
}

int SecretBase_GetEntranceDir(const SecretBase *secretBase)
{
    return secretBase->entranceDir;
}

BOOL SecretBase_IsActive(const SecretBase *secretBase)
{
    return secretBase->active;
}

SecretBase *SaveData_GetSecretBase(SaveData *saveData)
{
    Underground *underground = SaveData_SaveTable(saveData, SAVE_TABLE_ENTRY_UNDERGROUND);
    return &underground->secretBase;
}

UndergroundRecord *SaveData_GetUndergroundRecord(SaveData *saveData)
{
    Underground *underground = SaveData_SaveTable(saveData, SAVE_TABLE_ENTRY_UNDERGROUND);
    return &underground->secretBase.undergroundRecord;
}

UndergroundRecord *SecretBase_GetUndergroundRecord(SecretBase *secretBase)
{
    return &secretBase->undergroundRecord;
}

Underground *SaveData_GetUnderground(SaveData *saveData)
{
    return SaveData_SaveTable(saveData, SAVE_TABLE_ENTRY_UNDERGROUND);
}
