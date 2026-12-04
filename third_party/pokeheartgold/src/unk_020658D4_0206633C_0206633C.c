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

void *sub_0205F394(LocalMapObject *mapObj);


extern int (*const _020FE3CC[])(LocalMapObject *, UnkStruct_0206A0BC *);

int sub_020663B4(LocalMapObject *mapObj, UnkStruct_0206A0BC *param1);

int sub_020663E4(LocalMapObject *mapObj, UnkStruct_0206A0BC *param1);

void sub_0206633C(LocalMapObject *mapObj);

void sub_0206633C(LocalMapObject *mapObj) {
    UnkStruct_0206A0BC *v0 = sub_0205F394(mapObj);

    while (_020FE3CC[v0->unk_00](mapObj, v0) == 1) {
        (void)0;
    }
}
