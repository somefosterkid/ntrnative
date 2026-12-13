#include "field_overworld_state.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/player_data.h"

#include "field/field_system.h"

#include "location.h"
#include "map_object.h"
#include "overworld_map_history.h"
#include "player_avatar.h"
#include "savedata.h"
#include "spawn_locations.h"

void FieldSystem_SyncMapObjectsToSave(FieldSystem *fieldSystem)
{
    MapObjectSave *mapObjSave = ((FieldOverworldSave *)SaveData_GetFieldOverworldSave(fieldSystem->saveData))->unk_00;
    MapObjectMan_SaveAll(fieldSystem, fieldSystem->mapObjMan, mapObjSave, 64);
}
