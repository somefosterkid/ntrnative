#include "global.h"

#include "save_vars_flags.h"
#include "sys_flags.h"
#include "field_system.h"
#include "unk_0203BA5C.h"

void FlypointFlagAction(FieldSystem *arg0, s32 arg1);

void FlypointFlagAction(FieldSystem *arg0, s32 arg1) {
    u32 i;

    for (i = 0; i < SPAWN_MAPS_COUNT; i++) {
        if (arg1 == sSpawnMaps[i].flyPointMapNo && sSpawnMaps[i].isFlyPoint) {
            Save_VarsFlags_FlypointFlagAction(Save_VarsFlags_Get(arg0->saveData), 1U, sSpawnMaps[i].flagIdx);
            return;
        }
    }
}
