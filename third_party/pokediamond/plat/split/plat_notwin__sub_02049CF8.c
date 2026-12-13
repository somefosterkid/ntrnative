/* sub_02049CF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/fieldmap.h"
#include "field/field_system.h"
#include "field_map_change.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "inlines.h"
#include "location.h"
#include "overlay005/ov5_021E135C.h"

#include "../notwin/sub_02049CF8.h"

#include "field/field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "field_map_change.h"
#include "overlay005/ov5_021E135C.h"
#include "location.h"
#include "heap.h"
void sub_0204ACA8(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID, s32 param2);

BOOL sub_02049CF8(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUnionData *mapChangeData = FieldTask_GetEnv(task);
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case 0:
        sub_0204ACA8(fieldSystem, mapChangeData->location.mapHeaderID, 0);
        FieldSystem_StartWarpAnimation(fieldSystem, 1, &mapChangeData->unk_04);
        (*state)++;
        break;
    case 1:
        if (mapChangeData->unk_04) {
            FieldTransition_FinishMap(task);
            (*state)++;
        }
        break;
    case 2:
        FieldTask_ChangeMapByLocation(task, &mapChangeData->location);
        (*state)++;
        break;
    case 3:
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case 4:
        FieldTransition_FadeIn(task);
        (*state)++;
        break;
    case 5:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}
