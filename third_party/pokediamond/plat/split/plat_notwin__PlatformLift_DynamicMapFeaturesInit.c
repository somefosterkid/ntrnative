/* PlatformLift_DynamicMapFeaturesInit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_system.h"
#include "global/assert.h"
#include "nitro/fx/fx.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/map_prop.h"
#include "persisted_map_features.h"
#include "savedata_misc.h"
#include "terrain_collision_manager.h"

#include "../notwin/unk_020647A4.h"

extern const PlatformLiftConfiguration UNK_020F7D70[9];
extern const VecFx32 UNK_020F7D64;
extern const PlatformLiftModelIDs UNK_020F7D4C[3];

void PlatformLift_DynamicMapFeaturesInit(FieldSystem *fieldSystem)
{
    PersistedMapFeatures *persistedMapFeatures = MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    PlatformLiftPersistedData *data = PersistedMapFeatures_GetBuffer(persistedMapFeatures, 7);
    const PlatformLiftConfiguration *platformLiftConfiguration = &UNK_020F7D70[data->id];
    fx32 currentHeight = platformLiftConfiguration->floorHeights[data->floorID];

    MapProp *platformLiftMapProp;

    if (platformLiftConfiguration->isIronIslandB2FLeftRoom) {
        VecFx32 platformLiftInitialPosition = UNK_020F7D64;

        platformLiftInitialPosition.y = currentHeight;
        MapPropManager_LoadOne(fieldSystem->mapPropManager, fieldSystem->areaDataManager, 0x102, &platformLiftInitialPosition, NULL, fieldSystem->mapPropAnimMan);
        platformLiftMapProp = MapPropManager_FindLoadedPropByModelID(fieldSystem->mapPropManager, 0x102);
    } else {
        PlatformLiftModelIDs platformLiftModels = UNK_020F7D4C[1];

        BOOL platformLiftFound = FieldSystem_FindLoadedMapPropByModelIDs(fieldSystem, platformLiftModels.ids, 2, &platformLiftMapProp, NULL);
        GF_ASSERT(platformLiftFound);
    }

    VecFx32 platformLiftPosition;
    platformLiftPosition = MapProp_GetPosition(platformLiftMapProp);
    platformLiftPosition.y = currentHeight;

    MapProp_SetPosition(platformLiftMapProp, &platformLiftPosition);
    DynamicTerrainHeightManager_SetPlate(0, platformLiftConfiguration->startTileX, platformLiftConfiguration->startTileZ, 3, 2, currentHeight, fieldSystem->dynamicTerrainHeightMan);
}
