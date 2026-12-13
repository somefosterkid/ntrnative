#include <nitro.h>

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/map_prop.h"

#include "field_system.h"
#include "heap.h"
#include "notwin/ov06_0224249C.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "savedata_misc.h"

u8 CanalaveGym_CheckIfPlatformInPositionB(const u8 index, const int platformStates);

extern const DPSlidingBagStop ov06_0224F834[DP_SLIDING_BAG_STOP_COUNT];
extern const DPSlidingBag ov06_0224F8B8[DP_SLIDING_BAG_COUNT];
extern const DPSlidingBagRangePair ov06_0224F918[DP_SLIDING_BAG_COUNT];

u8 ov06_0224249C(DPSlidingBagGym *gym, int direction);

void Villa_DynamicMapFeaturesInit(FieldSystem *fieldSystem)
{
    int i;
    VecFx32 pos;
    DPSlidingBagGym *gym;
    u32 *bagStates = PersistedMapFeatures_GetBuffer(MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem)), 4);

    fieldSystem->unk_04->dynamicMapFeaturesData = Heap_Alloc(HEAP_ID_FIELD1, sizeof(DPSlidingBagGym));
    gym = fieldSystem->unk_04->dynamicMapFeaturesData;
    gym->fieldSystem = fieldSystem;

    for (i = 0; i < DP_SLIDING_BAG_COUNT; i++) {
        if (CanalaveGym_CheckIfPlatformInPositionB(i, *bagStates)) {
            pos.x = ov06_0224F8B8[i].tileXB * (FX32_ONE * 16);
            pos.y = -(FX32_ONE * 16);
            pos.z = ov06_0224F8B8[i].tileZ * (FX32_ONE * 16);
            gym->bagTileX[i] = ov06_0224F8B8[i].tileXB;
            gym->bagRanges[i] = &ov06_0224F918[i].positionB;
        } else {
            pos.x = ov06_0224F8B8[i].tileXA * (FX32_ONE * 16);
            pos.y = -(FX32_ONE * 16);
            pos.z = ov06_0224F8B8[i].tileZ * (FX32_ONE * 16);
            gym->bagTileX[i] = ov06_0224F8B8[i].tileXA;
            gym->bagRanges[i] = &ov06_0224F918[i].positionA;
        }

        pos.x += FX32_ONE * 16 * 2;
        pos.z += FX32_ONE * 8;
        gym->propIndices[i] = MapPropManager_LoadOne(fieldSystem->mapPropManager, fieldSystem->areaDataManager, ov06_0224F8B8[i].modelID, &pos, NULL, fieldSystem->mapPropAnimMan);
    }
}

BOOL FieldSystem_TrySetVillaFurnitureScript(FieldSystem *fieldSystem, int tileX, int tileZ, int direction, BOOL *blocked);
