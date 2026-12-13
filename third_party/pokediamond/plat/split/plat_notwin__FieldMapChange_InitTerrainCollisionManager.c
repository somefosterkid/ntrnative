/* FieldMapChange_InitTerrainCollisionManager: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/field/map_load.h"
#include "field/field_system.h"
#include "generated/hidden_locations.h"
#include "global/assert.h"
#include "map_matrix.h"
#include "struct_defs/map_load_mode.h"
#include "system_vars.h"
#include "terrain_attributes.h"
#include "terrain_collision_manager.h"
#include "vars_flags.h"

extern const MapLoadMode sMapLoadMode[5];

void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem)
{
    sub_02048904(fieldSystem);
    GF_ASSERT(fieldSystem->terrainCollisionMan == NULL);
    MapMatrix_Load(fieldSystem->location->mapHeaderID, fieldSystem->mapMatrix);

    if (SystemVars_CheckHiddenLocation(SaveData_GetVarsFlags(fieldSystem->saveData), HIDDEN_LOCATION_SEABREAK_PATH)) {
        MapMatrix_RevealSeabreakPath(fieldSystem->mapMatrix);
    }

    if (!SystemVars_CheckHiddenLocation(SaveData_GetVarsFlags(fieldSystem->saveData), HIDDEN_LOCATION_SPRING_PATH)) {
        MapMatrix_RevealSpringPath(fieldSystem->mapMatrix);
    }

    GF_ASSERT(fieldSystem->mapLoadType < MAP_LOAD_TYPE_MAX);

    fieldSystem->mapLoadMode = &sMapLoadMode[fieldSystem->mapLoadType];
    fieldSystem->unk_5C = fieldSystem->mapLoadMode->skipMapAttributes;
    fieldSystem->bottomScreen = fieldSystem->mapLoadMode->fieldBottomScreen;

    TerrainCollisionManager_Init(&fieldSystem->terrainCollisionMan, fieldSystem->mapLoadMode->useSimpleTerrainCollisions);

    if (fieldSystem->mapLoadMode->useSeparateTerrainAttributes) {
        TerrainAttributes_New(fieldSystem, fieldSystem->mapLoadMode->separateTerrainAttributesBlockCount);
    }
}
