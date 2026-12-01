#include "global.h"

#include "constants/heap.h"

#include "field_system.h"
#include "field_types_def.h"
#include "heap.h"
#include "task.h"
#include "overlay_01_follow_mon_hop.h"

void ov01_02205B14();

void ov01_02205AEC(FieldSystem *fieldSystem);

void ov01_02205AEC(FieldSystem *fieldSystem) {
    FollowMonHopEnv *env;

    env = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(FollowMonHopEnv));
    env->state = 0;
    env->step = 0;
    env->timer = 0;
    env->moveIdx = 0;
    TaskManager_Call(fieldSystem->taskman, (TaskFunc)(ov01_02205B14), env);
    return;
}
