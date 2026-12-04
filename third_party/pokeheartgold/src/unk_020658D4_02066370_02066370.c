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

void sub_02066420(LocalMapObject *param0, OverworldAnimManager *param1);

void MapObject_SetFlagsBits(LocalMapObject *mapObj, u32 flag);

void *sub_0205F394(LocalMapObject *mapObj);

void MapObject_SetFacingVector(LocalMapObject *mapObj, const VecFx32 *vec);


void sub_02066370(LocalMapObject *mapObj);

void sub_02066370(LocalMapObject *mapObj) {
    UnkStruct_0206A0BC *v0 = sub_0205F394(mapObj);

    v0->unk_00 = 0;
    sub_02066420(mapObj, 0L);

    if (v0->unk_02 == 0) {
        VecFx32 v1 = { 0, (((fx32)0x0000000000001000L) * -32), 0 };

        MapObject_SetFacingVector(mapObj, &v1);
        MapObject_SetFlagsBits(mapObj, (1 << 20));
    }
}
