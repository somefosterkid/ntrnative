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

u16 BerryPatches_ConvertTagNumberToItemID(int tagNumber)
{
    if (tagNumber == BERRY_TAG_NONE) {
        return ITEM_NONE;
    }

    return tagNumber + FIRST_BERRY_IDX - 1;
}

u16 BerryPatches_ConvertItemIDToTagNumber(int itemID)
{
    if (itemID == ITEM_NONE) {
        return BERRY_TAG_NONE;
    }

    return itemID - FIRST_BERRY_IDX + 1;
}

u16 BerryPatches_ConvertMulchTypeToItemID(enum MulchType mulchType)
{
    if (mulchType == MULCH_TYPE_NONE) {
        return ITEM_NONE;
    }

    return mulchType + FIRST_MULCH_IDX - 1;
}

enum MulchType BerryPatches_ConvertItemIDToMulchType(int itemID)
{
    if (itemID == ITEM_NONE) {
        return MULCH_TYPE_NONE;
    }

    return itemID - FIRST_MULCH_IDX + 1;
}

BerryPatchManager *BerryPatchManager_New(FieldSystem *fieldSystem, enum HeapID heapID)
{
    BerryPatchManager *manager = Heap_Alloc(heapID, sizeof(BerryPatchManager));
    MI_CpuClear8(manager, sizeof(BerryPatchManager));

    manager->heapID = heapID;
    manager->growthData = BerryGrowthData_Init(heapID);

    BerryPatchManager_Init3DRendering(fieldSystem, manager);
    return manager;
}

void BerryPatchManager_Free(BerryPatchManager *manager)
{
    BerryPatchManager_Cleanup3DRendering(manager);
    Heap_Free(manager->growthData);
    Heap_Free(manager);
}

void BerryPatches_ElapseTime(FieldSystem *fieldSystem, int minutes)
{
    if (fieldSystem->unk_04 == NULL) {
        BerryGrowthData *growthData = BerryGrowthData_Init(HEAP_ID_FIELD2);
        BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
        BerryPatches_ElapseMinutes(berryPatches, growthData, minutes);
        Heap_Free(growthData);
    } else {
        BerryGrowthData *growthData = fieldSystem->unk_04->berryPatchManager->growthData;
        BerryPatch *berryPatches = MiscSaveBlock_GetBerryPatches(fieldSystem->saveData);
        BerryPatches_ElapseMinutes(berryPatches, growthData, minutes);
    }
}

void BerryPatchManager_Init3DRendering(FieldSystem *fieldSystem, BerryPatchManager *manager);

void BerryPatchManager_Cleanup3DRendering(BerryPatchManager *manager);

BOOL BerryPatches_IsInView(FieldSystem *fieldSystem, const VecFx32 *position);

void BerryPatches_UpdateGrowthStates(FieldSystem *fieldSystem);

BOOL BerryPatches_HarvestBerry(FieldSystem *fieldSystem, MapObject *mapObject);

void BerryPatches_SetMulchType(FieldSystem *fieldSystem, MapObject *mapObject, u16 mulchItemID);

void BerryPatches_PlantBerry(FieldSystem *fieldSystem, MapObject *mapObject, u16 berryItemID);

void BerryPatches_ResetMoisture(FieldSystem *fieldSystem, MapObject *mapObject);

int BerryPatches_GetGrowthStage(const FieldSystem *fieldSystem, const MapObject *mapObject);

int BerryPatches_GetBerryID(const FieldSystem *fieldSystem, const MapObject *mapObject);

u16 BerryPatches_GetItemID(const FieldSystem *fieldSystem, const MapObject *mapObject);

u16 BerryPatches_GetMulchItemID(const FieldSystem *fieldSystem, const MapObject *mapObject);

int BerryPatches_GetMoisture(const FieldSystem *fieldSystem, const MapObject *mapObject);

int BerryPatches_GetYield(const FieldSystem *fieldSystem, const MapObject *mapObject);

u32 BerryPatches_GetPatchFlags(const FieldSystem *fieldSystem, const MapObject *mapObject);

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
