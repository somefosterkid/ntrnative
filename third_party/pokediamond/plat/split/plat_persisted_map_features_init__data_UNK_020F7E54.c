#include "persisted_map_features_init.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/great_marsh_tram.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/villa_furniture.h"
#include "overlay006/great_marsh_tram.h"
#include "overlay008/gym_features.h"
#include "overlay009/ov9_02249960.h"

#include "field_system.h"
#include "persisted_map_features.h"
#include "savedata_misc.h"

void SetCanalaveGymPlatformInitialState(const u8 index, const u8 startInPositionB, int *platformStates);

const u8 sCanalaveGymPlatformsStartInPositionB[CANALAVE_GYM_NUM_PLATFORMS] = {
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    TRUE,
    TRUE,
    TRUE,
    FALSE,
    TRUE,
    TRUE,
    FALSE,
    FALSE,
    FALSE,
    FALSE,
    TRUE,
    FALSE,
    TRUE,
    TRUE,
    FALSE,
    TRUE,
    FALSE,
    TRUE
};

void PersistedMapFeatures_InitForPastoriaGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForCanalaveGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForSunyshoreGym(FieldSystem *fieldSystem, const u8 roomID);

void PersistedMapFeatures_InitForEternaGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForVeilstoneGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForHearthomeGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForVilla(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForDistortionWorld(FieldSystem *fieldSystem);

void SetCanalaveGymPlatformInitialState(const u8 index, const u8 startInPositionB, int *platformStates);

BOOL PersistedMapFeatures_IsCurrentDynamicMap(FieldSystem *fieldSystem, int dynamicMapFeaturesID);

void PersistedMapFeatures_InitForGreatMarsh(FieldSystem *fieldSystem);
