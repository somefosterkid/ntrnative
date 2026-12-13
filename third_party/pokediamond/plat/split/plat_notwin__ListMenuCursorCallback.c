/* ListMenuCursorCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/SetEternaGymFlowerClockState.h"
#include "field_task.h"
#include "heap.h"

BOOL ListMenuCursorCallback(FieldTask *arg0)
{
    EternaGymFlowerClock *env = FieldTask_GetEnv(arg0);

    switch (env->unk_5C) {
    case 0:
        ov06_02242F1C(env);
        break;
    case 1:
        ov06_02242F54(env);
        break;
    case 2:
        ov06_02242FEC(env);
        break;
    case 3:
        ov06_02243018(env);
        break;
    case 4:
        ov06_02243024(env);
        Heap_Free(env);
        return 1;
    }
    return 0;
}
