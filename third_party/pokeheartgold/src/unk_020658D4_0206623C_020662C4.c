#include "global.h"
#include "unk_0206A0BC.h"

#include "overworld_anim_manager.h"
#include "sys_task.h"

typedef struct LocalMapObject LocalMapObject;

struct SysTask;

struct SysTaskQueue;


enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

void MapObject_SetFlagsBits(LocalMapObject *mapObj, u32 flag);

void sub_0205F328(LocalMapObject *mapObj, u32 param1);

void *sub_0205F370(LocalMapObject *mapObj, int size);

void MapObject_ClearSingleMovement(LocalMapObject *mapObj);

void MapObject_SetFacingVector(LocalMapObject *mapObj, const VecFx32 *vec);


void sub_020662C4(LocalMapObject *mapObj, int param1);

void sub_020662C4(LocalMapObject *mapObj, int param1) {
    UnkStruct_0206A0BC *v0 = sub_0205F370(mapObj, (sizeof(UnkStruct_0206A0BC)));

    v0->unk_01 = param1;

    sub_0205F328(mapObj, 0x0);
    MapObject_ClearSingleMovement(mapObj);
    MapObject_SetFlagsBits(mapObj, (1 << 20));

    VecFx32 v1 = { 0, ((fx32)0x0000000000001000L) * -32, 0 };

    MapObject_SetFacingVector(mapObj, &v1);
}
