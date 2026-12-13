/* sub_0208A258: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system_decl.h"
#include "field_task.h"

#include "../notwin/unk_0208A258.h"

#include "field_task.h"

void *TaskManager_GetEnvironment(FieldTask *task);
FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
u8 sub_0208A294(FieldSystem *fieldSystem, UnkStruct_sub_0208A258 *env);
void sub_0208A2C4(FieldTask *task);

BOOL sub_0208A258(FieldTask *task)
{
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(task);
    UnkStruct_sub_0208A258 *env = TaskManager_GetEnvironment(task);

    switch (env->unk_22F) {
    case 16:
        env->unk_22F = sub_0208A294(fieldSystem, env);
        break;
    case 17:
        sub_0208A2C4(task);
        break;
    }

    return FALSE;
}
