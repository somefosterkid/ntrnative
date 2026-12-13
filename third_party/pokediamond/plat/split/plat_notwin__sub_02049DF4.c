/* sub_02049DF4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_map_change.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "inlines.h"
#include "location.h"
#include "overlay005/ov5_021E135C.h"

#include "../notwin/sub_02049DF4.h"

void sub_0204ACA8(FieldSystem *fieldSystem, u32 mapId, int param2);

BOOL sub_02049DF4(FieldTask *task)
{
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(task);
    UnkStruct_sub_02049DF4 *env = TaskManager_GetEnvironment(task);
    u32 *state = TaskManager_GetStatePtr(task);

    switch (*state) {
    case 0:
        sub_0204ACA8(fieldSystem, env->location.mapId, 0);
        FieldTransition_FadeOut(task);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(task);
        (*state)++;
        break;
    case 2:
        FieldTask_ChangeMapByLocation(task, &env->location);
        (*state)++;
        break;
    case 3:
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case 4:
        env->unk_04 = 0;
        FieldSystem_StartWarpAnimation(fieldSystem, 0, &env->unk_04);
        (*state)++;
        break;
    case 5:
        if (env->unk_04) {
            (*state)++;
        }
        break;
    case 6:
        Heap_Free(env);
        return 1;
    }

    return 0;
}
