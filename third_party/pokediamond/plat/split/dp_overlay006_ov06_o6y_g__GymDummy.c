#include <nitro.h>

#include "field/field_system.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/map_prop.h"

#include "assert.h"
#include "field_system.h"
#include "persisted_map_features.h"
#include "savedata_misc.h"

extern const VecFx32 ov06_0224F7A4;

void GymDummy(FieldSystem *fieldSystem)
{
    VecFx32 position;
    VecFx32 propPos;
    MapProp *prop;
    fx32 height;
    u8 *state = PersistedMapFeatures_GetBuffer(MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem)), 2);

    position = ov06_0224F7A4;
    MapPropManager_LoadOne(fieldSystem->mapPropManager, fieldSystem->areaDataManager, 0x102, &position, NULL, fieldSystem->mapPropAnimMan);
    DynamicTerrainHeightManager_SetPlate(0, 8, 13, 3, 2, 0, fieldSystem->dynamicTerrainHeightMan);

    switch (*state) {
    case 0:
        height = 0;
        break;
    case 1:
        height = FX32_ONE * 160;
        break;
    default:
        GF_ASSERT(FALSE);
        height = 0;
        break;
    }

    prop = MapPropManager_FindLoadedPropByModelID(fieldSystem->mapPropManager, 0x102);
    propPos = MapProp_GetPosition(prop);
    propPos.y = height;
    MapProp_SetPosition(prop, &propPos);
    DynamicTerrainHeightManager_SetHeight(0, height, fieldSystem->dynamicTerrainHeightMan);
}
