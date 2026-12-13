#include "location.h"

#include "constants/fieldmap.h"

#include "field_overworld_state.h"
#include "savedata.h"

extern const Location sPlayerStartLocation;

extern const Location sPlayerFirstRespawnLocation;

void SetPlayerStartLocation(Location *outLocation)
{
    *outLocation = sPlayerStartLocation;
}

void SetPlayerFirstRespawnLocation(Location *outLocation)
{
    *outLocation = sPlayerFirstRespawnLocation;
}

void InitPlayerStartLocation(SaveData *saveData)
{
    SetPlayerStartLocation(FieldOverworldState_GetPlayerLocation(SaveData_GetFieldOverworldState(saveData)));
}
