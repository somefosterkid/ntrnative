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

extern const u8 sCanalaveGymPlatformsStartInPositionB[CANALAVE_GYM_NUM_PLATFORMS];

void PersistedMapFeatures_InitForPastoriaGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForCanalaveGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForSunyshoreGym(FieldSystem *fieldSystem, const u8 roomID)
{
    GF_ASSERT(roomID < SUNYSHORE_GYM_NUM_ROOMS);

    PersistedMapFeatures *persistedMapFeatures = MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    PersistedMapFeatures_InitWithID(persistedMapFeatures, DYNAMIC_MAP_FEATURES_SUNYSHORE_GYM);

    SunyshoreGymPersistedFeatures *data = PersistedMapFeatures_GetBuffer(persistedMapFeatures, DYNAMIC_MAP_FEATURES_SUNYSHORE_GYM);
    data->roomID = roomID;

    u16 entranceZ;

    switch (data->roomID) {
    case 0:
        data->rotationState = 2;
        entranceZ = 14;
        break;
    case 1:
        data->rotationState = 1;
        entranceZ = 21;
        break;
    case 2:
        data->rotationState = 0;
        entranceZ = 25;
        break;
    default:
        GF_ASSERT(FALSE);
    }

    if (fieldSystem->location->z == entranceZ) {
        data->rotationState = 0;
    }
}

void PersistedMapFeatures_InitForEternaGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForVeilstoneGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForHearthomeGym(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForVilla(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForDistortionWorld(FieldSystem *fieldSystem);

void SetCanalaveGymPlatformInitialState(const u8 index, const u8 startInPositionB, int *platformStates)
{
    GF_ASSERT(startInPositionB <= 1);

    int allUpperFlags = *platformStates & (0xFFFFFFFF << (index + 1));
    int allLowerFlags = *platformStates & (0xFFFFFFFF >> (32 - index));
    int indexedPlatformFlag = startInPositionB << index;

    *platformStates = allUpperFlags | indexedPlatformFlag | allLowerFlags;
}

BOOL PersistedMapFeatures_IsCurrentDynamicMap(FieldSystem *fieldSystem, int dynamicMapFeaturesID);

void PersistedMapFeatures_InitForGreatMarsh(FieldSystem *fieldSystem);
