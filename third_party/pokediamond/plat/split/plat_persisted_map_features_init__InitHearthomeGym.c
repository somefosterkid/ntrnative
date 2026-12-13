/*TU*/#include "persisted_map_features_init.h"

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
#include "vars_flags.h"
#include "location.h"
#include "savedata_misc.h"

void SetCanalaveGymPlatformInitialState(const u8 index, const u8 startInPositionB, int *platformStates);

extern const u8 sCanalaveGymPlatformsStartInPositionB[CANALAVE_GYM_NUM_PLATFORMS];

void PersistedMapFeatures_InitForPastoriaGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForCanalaveGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForSunyshoreGym(FieldSystem *fieldSystem, const u8 roomID);

void PersistedMapFeatures_InitForEternaGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForVeilstoneGym(FieldSystem *fieldSystem);

extern BOOL sub_0205ECEC(VarsFlags *varsFlags);

void InitHearthomeGym(FieldSystem *fieldSystem)
{
    PersistedMapFeatures *persistedMapFeatures = MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    PersistedMapFeatures_InitWithID(persistedMapFeatures, DYNAMIC_MAP_FEATURES_HEARTHOME_GYM);

    HearthomeGymPersistedFeatureDP *features = PersistedMapFeatures_GetBuffer(persistedMapFeatures, DYNAMIC_MAP_FEATURES_HEARTHOME_GYM);
    if (fieldSystem->location->y == 22) {
        if (sub_0205ECEC(SaveData_GetVarsFlags(fieldSystem->saveData))) {
            features->isMovingUp = FALSE;
        } else {
            features->isMovingUp = TRUE;
        }
    } else {
        features->isMovingUp = TRUE;
    }
}


void PersistedMapFeatures_InitForVilla(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForDistortionWorld(FieldSystem *fieldSystem);

void SetCanalaveGymPlatformInitialState(const u8 index, const u8 startInPositionB, int *platformStates);

BOOL PersistedMapFeatures_IsCurrentDynamicMap(FieldSystem *fieldSystem, int dynamicMapFeaturesID);

void PersistedMapFeatures_InitForGreatMarsh(FieldSystem *fieldSystem);
