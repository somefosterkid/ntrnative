/* sub_0208A2C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system_decl.h"
#include "field_task.h"

#include "../notwin/sub_0208A2C4.h"

#include "field_task.h"

void *TaskManager_GetEnvironment(FieldTask *task);
FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
BOOL sub_020464A4(FieldSystem *fieldSystem);
void FieldMap_FadeScreen(int fadeIn);
BOOL FieldTask_InitShop(FieldTask *task);

void sub_0208A2C4(FieldTask *task)
{
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(task);
    UnkStruct_sub_0208A2C4 *env = TaskManager_GetEnvironment(task);

    if (sub_020464A4(fieldSystem)) {
        FieldMap_FadeScreen(1);
        FieldTask_InitJump(task, FieldTask_InitShop, env);
        env->unk_22F = 18;
    }
}
