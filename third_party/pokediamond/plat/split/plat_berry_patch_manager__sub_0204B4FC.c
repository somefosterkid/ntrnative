#include "berry_patch_manager.h"

#include <nitro.h>

#include "constants/items.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021DFB54.h"

#include "bag.h"
#include "berry_patch_graphics.h"
#include "berry_patches.h"
#include "easy3d.h"
#include "field_task.h"
#include "gfx_box_test.h"
#include "heap.h"
#include "location.h"
#include "map_object.h"
#include "player_avatar.h"
#include "savedata_misc.h"
#include "sys_task_manager.h"
#include "system.h"
#include "terrain_collision_manager.h"
#include "tv_segment.h"
#include "unk_020655F4.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct BerryWateringTask {
    enum BerryWateringState state;
    enum FaceDirection direction;
    int timer;
    SysTask *animationTask;
} BerryWateringTask;

void BerryPatchManager_Init3DRendering(FieldSystem *fieldSystem, BerryPatchManager *manager);
void BerryPatchManager_Cleanup3DRendering(BerryPatchManager *manager);

u16 BerryPatches_ConvertTagNumberToItemID(int tagNumber);

u16 BerryPatches_ConvertItemIDToTagNumber(int itemID);

u16 BerryPatches_ConvertMulchTypeToItemID(enum MulchType mulchType);

enum MulchType BerryPatches_ConvertItemIDToMulchType(int itemID);

BerryPatchManager *BerryPatchManager_New(FieldSystem *fieldSystem, enum HeapID heapID);

void BerryPatchManager_Free(BerryPatchManager *manager);

void BerryPatches_ElapseTime(FieldSystem *fieldSystem, int minutes);

void BerryPatchManager_Init3DRendering(FieldSystem *fieldSystem, BerryPatchManager *manager);

void BerryPatchManager_Cleanup3DRendering(BerryPatchManager *manager);

BOOL BerryPatches_IsInView(FieldSystem *fieldSystem, const VecFx32 *position);

void BerryPatches_UpdateGrowthStates(FieldSystem *fieldSystem);

BOOL BerryPatches_HarvestBerry(FieldSystem *fieldSystem, MapObject *mapObject)
{
    int patchID, yieldAmount, berryID;
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);

    patchID = MapObject_GetDataAt(mapObject, 0);
    berryID = BerryPatches_GetPatchBerryID(berryPatches, patchID);
    yieldAmount = BerryPatches_GetPatchYield(berryPatches, patchID);

    TVSegment_Save_PlantingAndWateringShow(fieldSystem, BerryPatches_ConvertTagNumberToItemID(berryID), BerryPatches_GetPatchYieldRating(berryPatches, patchID), yieldAmount);
    BerryPatches_HarvestPatch(berryPatches, patchID);
    BerryPatchGraphics_MarkForUpdate(mapObject);

    return Bag_TryAddItem(SaveData_GetBag(fieldSystem->saveData), BerryPatches_ConvertTagNumberToItemID(berryID), yieldAmount, HEAP_ID_FIELD1);
}

void BerryPatches_SetMulchType(FieldSystem *fieldSystem, MapObject *mapObject, u16 mulchItemID)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    BerryPatches_SetPatchMulchType(berryPatches, patchID, BerryPatches_ConvertItemIDToMulchType(mulchItemID));
}

void BerryPatches_PlantBerry(FieldSystem *fieldSystem, MapObject *mapObject, u16 berryItemID)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    BerryPatches_PlantInPatch(berryPatches, patchID, fieldSystem->unk_04->berryPatchManager->growthData, BerryPatches_ConvertItemIDToTagNumber(berryItemID));
}

void BerryPatches_ResetMoisture(FieldSystem *fieldSystem, MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    BerryPatches_ResetPatchMoisture(berryPatches, patchID);
}

int BerryPatches_GetGrowthStage(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    return BerryPatches_GetPatchGrowthStage(berryPatches, patchID);
}

int BerryPatches_GetBerryID(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    return BerryPatches_GetPatchBerryID(berryPatches, patchID);
}

u16 BerryPatches_GetItemID(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    return BerryPatches_ConvertTagNumberToItemID(BerryPatches_GetPatchBerryID(berryPatches, patchID));
}

u16 BerryPatches_GetMulchItemID(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    return BerryPatches_ConvertMulchTypeToItemID(BerryPatches_GetPatchMulchType(berryPatches, patchID));
}

int BerryPatches_GetMoisture(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    return BerryPatches_GetPatchMoisture(berryPatches, patchID);
}

int BerryPatches_GetYield(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
    int patchID = MapObject_GetDataAt(mapObject, 0);
    return BerryPatches_GetPatchYield(berryPatches, patchID);
}

u32 BerryPatches_GetPatchFlags(const FieldSystem *fieldSystem, const MapObject *mapObject)
{
    u32 patchFlags = 0;

    if ((mapObject == NULL) || (MapObject_GetGraphicsID(mapObject) != 100)) {
        return BERRY_PATCH_FLAG_INVALID;
    }

    switch (BerryPatches_GetGrowthStage(fieldSystem, mapObject)) {
    case BERRY_GROWTH_STAGE_NONE:
        patchFlags |= BERRY_PATCH_FLAG_EMPTY;

        if (BerryPatches_GetMulchItemID(fieldSystem, mapObject) == ITEM_NONE) {
            patchFlags |= BERRY_PATCH_FLAG_CAN_MULCH;
        }
        break;
    default:
        patchFlags |= BERRY_PATCH_FLAG_HAS_BERRY;
        break;
    }

    return patchFlags;
}

// Animation sequence for watering berries while facing left
extern const MapObjectAnimCmd BerryWatering_LeftAnimation[2];

// Animation sequence for watering berries while facing right
extern const MapObjectAnimCmd BerryWatering_RightAnimation[2];

BOOL BerryPatches_CheckCollision(FieldSystem *fieldSystem, BerryWateringTask *task, enum FaceDirection direction);

MapObject *BerryPatches_GetAdjacentObject(FieldSystem *fieldSystem, enum FaceDirection direction);

MapObject *BerryPatches_GetTargetPatch(FieldSystem *fieldSystem, BerryWateringTask *task);

BOOL BerryPatches_IsBerryPatch(MapObject *mapObject);

void BerryPatches_WaterPatch(FieldSystem *fieldSystem, BerryWateringTask *task);

void BerryPatches_StartAnimation(FieldSystem *fieldSystem, BerryWateringTask *task, const MapObjectAnimCmd *animationCmd);

BOOL BerryPatches_TaskMain(FieldTask *taskManager);

void BerryPatches_StartWatering(FieldSystem *fieldSystem);

void BerryPatches_EndWatering(FieldSystem *fieldSystem);
