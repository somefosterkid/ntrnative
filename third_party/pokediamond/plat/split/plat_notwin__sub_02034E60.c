/* sub_02034E60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_overworld_state.h"
#include "map_object.h"
#include "savedata.h"
#include "struct_decls/map_object_manager.h"

#include "../notwin/FieldSystem_SyncMapObjectsToSave.h"

void sub_02034E60(UnkStruct_sub_02034E60 *arg0) {
    MapObjectMan_LoadAllObjects(arg0->unk_34, (MapObjectSave *) SaveData_GetFieldOverworldSave(arg0->unk_0C), 0x40);
}
