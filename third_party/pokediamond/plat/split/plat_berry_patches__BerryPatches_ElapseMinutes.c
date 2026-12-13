#include "pch/global_pch.h"
#include "berry_patches.h"

#include "constants/heap.h"
#include "constants/items.h"

#include "berry_data.h"
#include "heap.h"
#include "narc.h"

#define BASE_HARVEST_STAGES    4
#define BASE_MAX_REPLANT_COUNT 10
#define MAX_MOISTURE_RATING    100
#define MAX_YIELD_RATING       5

static void ZeroBerryPatch(BerryPatch *berryPatch);
static int CalcBerryYield(BerryPatch *berryPatch, const BerryGrowthData *growthData);
static int CalcMinutesRemainingInStage(const BerryGrowthData *growthData, int berryID, enum MulchType mulchType);
static int CalcMoistureDrainRate(const BerryGrowthData *growthData, int berryID, enum MulchType mulchType);
static int GetHarvestTimeWithMulch(const BerryPatch *berryPatch);
static int GetTotalReplantCountWithMulch(const BerryPatch *berryPatch);
static int CalcTotalStageCount(BerryPatch *berryPatch);
static void AdvancePatchGrowth(BerryPatch *berryPatch, const BerryGrowthData *growthData);
static void DrainPatchMoisture(BerryPatch *berryPatch, const BerryGrowthData *growthData, int minutesPassed);

void BerryPatches_Clear(BerryPatch *patches);

void BerryPatches_Init(BerryPatch *patches, enum HeapID heapID, const u16 *initPatches, int initSize);

BerryGrowthData *BerryGrowthData_Init(enum HeapID heapID);

void ZeroBerryPatch(BerryPatch *berryPatch);

int CalcBerryYield(BerryPatch *berryPatch, const BerryGrowthData *growthData);

int CalcMinutesRemainingInStage(const BerryGrowthData *growthData, int berryID, enum MulchType mulchType);

int CalcMoistureDrainRate(const BerryGrowthData *growthData, int berryID, enum MulchType mulchType);

int GetHarvestTimeWithMulch(const BerryPatch *berryPatch);

int GetTotalReplantCountWithMulch(const BerryPatch *berryPatch);

int CalcTotalStageCount(BerryPatch *berryPatch);

enum BerryGrowthStage BerryPatches_GetPatchGrowthStage(const BerryPatch *patches, int patchID);

int BerryPatches_GetPatchBerryID(const BerryPatch *patches, int patchID);

enum SoilMoisture BerryPatches_GetPatchMoisture(const BerryPatch *patches, int patchID);

int BerryPatches_GetPatchYieldRating(const BerryPatch *patches, int patchID);

void BerryPatches_PlantInPatch(BerryPatch *patches, int patchID, const BerryGrowthData *growthData, int berryID);

void BerryPatches_ResetPatchMoisture(BerryPatch *patches, int patchID);

BOOL BerryPatches_IsPatchGrowing(const BerryPatch *patches, int patchID);

void BerryPatches_SetIsPatchGrowing(BerryPatch *patches, int patchID, BOOL isGrowing);

enum MulchType BerryPatches_GetPatchMulchType(const BerryPatch *patches, int patchID);

void BerryPatches_SetPatchMulchType(BerryPatch *patches, int patchID, enum MulchType mulchType);

int BerryPatches_GetPatchYield(const BerryPatch *patches, int patchID);

int BerryPatches_HarvestPatch(BerryPatch *patches, int patchID);

void AdvancePatchGrowth(BerryPatch *berryPatch, const BerryGrowthData *growthData);

void DrainPatchMoisture(BerryPatch *berryPatch, const BerryGrowthData *growthData, int minutesPassed);

void BerryPatches_ElapseMinutes(BerryPatch *patches, const BerryGrowthData *growthData, int minutesPassed)
{
    int i;
    s32 totalMinutes;
    BerryPatch *patch;

    for (i = 0; i < MAX_BERRY_PATCHES; i++) {
        patch = &patches[i];

        if (patch->berryID == 0 || patch->growthStage == BERRY_GROWTH_STAGE_NONE || patch->isGrowing == FALSE) {
            continue;
        }

        int maxPatchLifetime = CalcMinutesRemainingInStage(growthData, patch->berryID, patch->mulchType) * CalcTotalStageCount(patch);
        if (minutesPassed >= maxPatchLifetime) {
            ZeroBerryPatch(patch);
            continue;
        }

        totalMinutes = minutesPassed;
        while (patch->growthStage != BERRY_GROWTH_STAGE_NONE && totalMinutes != 0) {
            if (patch->stageMinutesRemaining > totalMinutes) {
                DrainPatchMoisture(patch, growthData, totalMinutes);
                patch->stageMinutesRemaining -= totalMinutes;
                totalMinutes = 0;
                break;
            } else {
                DrainPatchMoisture(patch, growthData, patch->stageMinutesRemaining);
                AdvancePatchGrowth(patch, growthData);

                totalMinutes -= patch->stageMinutesRemaining;
                patch->stageMinutesRemaining = CalcMinutesRemainingInStage(growthData, patch->berryID, patch->mulchType);

                if (patch->growthStage == BERRY_GROWTH_STAGE_FRUIT) {
                    patch->stageMinutesRemaining *= GetHarvestTimeWithMulch(patch);
                }
            }
        }
    }
}
