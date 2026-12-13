#include "unk_0204AEA8.h"

#include "global.h"

#include "heap.h"
#include "task.h"
#include "unk_020040F4.h"

extern void EncounterEffect_Start(u32, struct FieldSystem *, u32 *);

BOOL sub_0204AEA8(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    struct UnkStruct_0204AEA8 *v1 = TaskManager_GetEnvironment(taskManager);

    switch (v1->state) {
    case 0:
        EncounterEffect_Start(v1->effect, fieldSystem, &v1->unk04);
        Sound_SetSceneAndPlayBGM(5, v1->bgm, 1);
        v1->state++;
        break;
    case 1:
        if (v1->unk04 == 1) {
            Heap_Free(v1);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void sub_0204AEF8(struct FieldTask *taskManager, u32 a1, u32 a2) // taskManager, effect, bgm
{
    struct UnkStruct_0204AEA8 *v0 = Heap_AllocAtEnd(HEAP_ID_FIELD, sizeof(struct UnkStruct_0204AEA8));

    v0->state = 0;
    v0->unk04 = 0;
    v0->effect = a1;
    v0->bgm = a2;

    TaskManager_Call(taskManager, sub_0204AEA8, v0);
}
