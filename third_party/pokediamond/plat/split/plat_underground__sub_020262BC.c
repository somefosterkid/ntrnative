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

void Underground_MoveTrapInInventory(Underground *underground, int origSlot, int slotToMoveAfter)
{
    int i, index = 0;
    u8 tempArr[MAX_TRAP_SLOTS];

    MI_CpuCopy8(underground->traps, tempArr, MAX_TRAP_SLOTS);

    for (i = 0; i < MAX_TRAP_SLOTS; i++) {
        if (i != origSlot) {
            underground->traps[index] = tempArr[i];
            index++;
        }

        if (i == slotToMoveAfter) {
            underground->traps[index] = tempArr[origSlot];
            index++;
        }
    }
}

void Underground_SaveSpawnedTrap(Underground *underground, enum Trap trapID, int index, int x, int z)
{
    GF_ASSERT(index < MAX_SPAWNED_TRAPS);

    underground->spawnedTrapIDs[index] = trapID;
    underground->spawnedTrapCoordinates[index][X_LOW_BITS_INDEX] = x;
    underground->spawnedTrapCoordinates[index][HIGH_BITS_INDEX] = CONDENSE_HIGH_BITS(x, z);
    underground->spawnedTrapCoordinates[index][Z_LOW_BITS_INDEX] = z;
}

int Underground_GetSpawnedTrapIDAtIndex(Underground *underground, int index)
{
    GF_ASSERT(index < MAX_SPAWNED_TRAPS);
    return underground->spawnedTrapIDs[index];
}

int Underground_GetSpawnedTrapXCoordAtIndex(Underground *underground, int index)
{
    GF_ASSERT(index < MAX_SPAWNED_TRAPS);

    int x = underground->spawnedTrapCoordinates[index][X_LOW_BITS_INDEX];
    x += GET_X_HIGH_BITS(underground->spawnedTrapCoordinates[index][HIGH_BITS_INDEX]);

    return x;
}

int Underground_GetSpawnedTrapZCoordAtIndex(Underground *underground, int index)
{
    GF_ASSERT(index < MAX_SPAWNED_TRAPS);

    int z = underground->spawnedTrapCoordinates[index][Z_LOW_BITS_INDEX];
    z += GET_Z_HIGH_BITS(underground->spawnedTrapCoordinates[index][HIGH_BITS_INDEX]);

    return z;
}

void Underground_RemoveSpawnedTrapAtIndex(Underground *underground, int index)
{
    GF_ASSERT(index < MAX_SPAWNED_TRAPS);

    underground->spawnedTrapIDs[index] = TRAP_NONE;
    MI_CpuClear8(underground->spawnedTrapCoordinates[index], CONDENSED_COORDS_BYTE_COUNT);
}

void Underground_SavePlacedTrap(Underground *underground, enum Trap trapID, int index, int x, int z, int spawnedIndex)
{
    GF_ASSERT(index < MAX_PLACED_TRAPS);

    underground->placedTrapIDs[index] = trapID;
    underground->placedTrapCoordinates[index][X_LOW_BITS_INDEX] = x;
    underground->placedTrapCoordinates[index][HIGH_BITS_INDEX] = CONDENSE_HIGH_BITS(x, z);
    underground->placedTrapCoordinates[index][Z_LOW_BITS_INDEX] = z;
    underground->placedTrapSpawnedIndices[index] = spawnedIndex; // pointless because placed traps aren't spawned
}

int Underground_GetPlacedTrapIDAtIndex(Underground *underground, int index)
{
    return underground->placedTrapIDs[index];
}

int Underground_GetPlacedTrapXCoordAtIndex(Underground *underground, int index)
{
    int x = underground->placedTrapCoordinates[index][X_LOW_BITS_INDEX];

    x += GET_X_HIGH_BITS(underground->placedTrapCoordinates[index][HIGH_BITS_INDEX]);
    return x;
}

int Underground_GetPlacedTrapZCoordAtIndex(Underground *underground, int index)
{
    int z = underground->placedTrapCoordinates[index][Z_LOW_BITS_INDEX];

    z += GET_Z_HIGH_BITS(underground->placedTrapCoordinates[index][HIGH_BITS_INDEX]);
    return z;
}

// spawned indices don't apply to manually placed traps for obvious reasons, so this is completely pointless
int Underground_GetPlacedTrapSpawnedIndexAtIndex(Underground *underground, int index)
{
    return underground->placedTrapSpawnedIndices[index];
}

void Underground_SaveBuriedSphere(Underground *underground, int type, int index, int x, int z, int initialSize, int growth)
{
    GF_ASSERT(index < MAX_BURIED_SPHERES);

    underground->buriedSphereTypes[index] = type;
    underground->buriedSphereCoordinates[index][X_LOW_BITS_INDEX] = x;
    underground->buriedSphereCoordinates[index][HIGH_BITS_INDEX] = CONDENSE_HIGH_BITS(x, z);
    underground->buriedSphereCoordinates[index][Z_LOW_BITS_INDEX] = z;
    underground->buriedSphereInitialSizes[index] = initialSize;
    underground->buriedSphereGrowth[index] = growth;
}

int Underground_GetBuriedSphereTypeAtIndex(Underground *underground, int index)
{
    return underground->buriedSphereTypes[index];
}

int Underground_GetBuriedSphereXCoordAtIndex(Underground *underground, int index)
{
    int x = underground->buriedSphereCoordinates[index][X_LOW_BITS_INDEX];

    x += GET_X_HIGH_BITS(underground->buriedSphereCoordinates[index][HIGH_BITS_INDEX]);
    return x;
}

int Underground_GetBuriedSphereZCoordAtIndex(Underground *underground, int index)
{
    int z = underground->buriedSphereCoordinates[index][Z_LOW_BITS_INDEX];

    z += GET_Z_HIGH_BITS(underground->buriedSphereCoordinates[index][HIGH_BITS_INDEX]);
    return z;
}

int Underground_GetBuriedSphereInitialSizeAtIndex(Underground *underground, int index)
{
    return underground->buriedSphereInitialSizes[index];
}

int Underground_GetBuriedSphereGrowthAtIndex(Underground *underground, int index)
{
    return underground->buriedSphereGrowth[index];
}

int Underground_TryAddMiningSpot(Underground *underground, int x, int z);

void Underground_RemoveMiningSpotAtIndex(Underground *underground, int index);

int Underground_GetMiningSpotXCoordAtIndex(Underground *underground, int index);

int Underground_GetMiningSpotZCoordAtIndex(Underground *underground, int index);

BOOL Underground_HasPlayerNeverMined(Underground *underground);

void Underground_SetHasMined(Underground *underground);

BOOL Underground_ShouldSpawnNewBuriedObjects(Underground *underground);

void Underground_FlagSpawnedNewBuriedObjects(Underground *underground);

void Underground_SetPlateMined(Underground *underground, int miningItemID);

BOOL Underground_HasPlateNeverBeenMined(Underground *underground, int miningItemID);

void Underground_IncrementStepCount(Underground *underground);

int Underground_GetStepCount(Underground *underground);

void SecretBase_Init(SecretBase *secretBase);

void SecretBase_Clear(SecretBase *secretBase);

void SecretBase_SetInactive(SecretBase *secretBase);

void SecretBase_AddGoodAtIndex(SecretBase *secretBase, int index, enum Good goodID, int x, int z);

void SecretBase_SetGoodCoordsAtIndex(SecretBase *secretBase, int index, int x, int z);

int SecretBase_GetPCGoodID(const SecretBase *secretBase);

int SecretBase_GetGoodIDAtIndex(const SecretBase *secretBase, int index);

int SecretBase_GetGoodXCoordAtIndex(const SecretBase *secretBase, int index);

int SecretBase_GetGoodZCoordAtIndex(const SecretBase *secretBase, int index);

int SecretBase_GetUnremovableBoulderCount(const SecretBase *secretBase);

int SecretBase_GetPlacedGoodsLimit(const SecretBase *secretBase);

int UndergroundRecord_GetTrainerScore(const UndergroundRecord *undergroundRecord);

BOOL UndergroundRecord_HasPlatBaseFlag(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_SetTrainerScore(UndergroundRecord *undergroundRecord, int trainerScore);

int UndergroundRecord_GetPeopleMet(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementPeopleMet(UndergroundRecord *undergroundRecord, int unused);

int UndergroundRecord_GetNumGiftsGiven(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementGiftsGiven(UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementFlagsStolen(UndergroundRecord *undergroundRecord);

enum BaseFlagType UndergroundRecord_GetFlagRank(const UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetCapturedFlagCount(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementCapturedFlagCount(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetNumSpheresDug(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_AddNumSpheresDug(UndergroundRecord *undergroundRecord, int amount);

int UndergroundRecord_GetNumFossilsDug(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_AddNumFossilsDug(UndergroundRecord *undergroundRecord, int amount);

void Underground_AddNumNonFossilsDug(UndergroundRecord *undergroundRecord, int amount);

int UndergroundRecord_GetNumTrapHits(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementNumTrapHits(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetNumTrapsTriggered(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementNumTrapsTriggered(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetNumPlayersHelped(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementNumPlayersHelped(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetGiftsReceived(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementGiftsReceived(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetTimesFlagTaken(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementTimesFlagTaken(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetFlagsRecovered(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementFlagsRecovered(UndergroundRecord *undergroundRecord);

int UndergroundRecord_GetTimesBaseMoved(const UndergroundRecord *undergroundRecord);

void UndergroundRecord_IncrementTimesBaseMoved(UndergroundRecord *undergroundRecord);

void SecretBase_SetEntrance(SecretBase *secretBase, int x, int z, int dir);

int SecretBase_GetEntranceXCoord(const SecretBase *secretBase);

int SecretBase_GetEntranceZCoord(const SecretBase *secretBase);

int SecretBase_GetEntranceDir(const SecretBase *secretBase);

BOOL SecretBase_IsActive(const SecretBase *secretBase);

SecretBase *SaveData_GetSecretBase(SaveData *saveData);

UndergroundRecord *SaveData_GetUndergroundRecord(SaveData *saveData);

UndergroundRecord *SecretBase_GetUndergroundRecord(SecretBase *secretBase);

Underground *SaveData_GetUnderground(SaveData *saveData);
