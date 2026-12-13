/* FieldSystem_InitLandManager: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/honey_tree.h"
#include "overlay005/land_data.h"
#include "../notwin/ov05_021D7CF0.h"

#include "field/field_system.h"
#include "location.h"

extern s32 ov05_021F521C;

void FieldSystem_InitLandManager(FieldSystem *fieldSystem) {
    Location *location;
    fieldSystem->landDataMan = LandDataManager_New(fieldSystem->mapMatrix, fieldSystem->areaDataManager, fieldSystem->mapPropAnimMan, fieldSystem->unk_5C);
    fieldSystem->dynamicTerrainHeightMan = DynamicTerrainHeightManager_New(8U, 4U);
    fieldSystem->unk_A8 = HoneyTree_ShakeDataInit();
    if (fieldSystem->mapLoadType == 0) {
        LandDataManager_SetMapLoadedCallback(fieldSystem->landDataMan, (MapLoadedCallback) &ov05_021F521C, fieldSystem);
    }
    location = fieldSystem->location;
    LandDataManager_InitialLoad(fieldSystem->landDataMan, location->x, location->z);
}
