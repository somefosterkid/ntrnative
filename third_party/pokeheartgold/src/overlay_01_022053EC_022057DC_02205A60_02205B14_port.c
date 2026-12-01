#include "global.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// asm-only on the DS (asm/overlay_01_022053EC_022057DC_02205A60_02205B14.s): typed body for the native port.
#include "billboard.h"
#include "field_system.h"
#include "field_types_def.h"
#include "follow_mon.h"
#include "heap.h"
#include "map_object.h"
#include "overlay_01.h"
#include "overlay_01_follow_mon_hop.h"
#include "task.h"
#include "unk_02062108.h"

Billboard *ov01_021F771C(MapObjectManager *);
u32 ov01_02205CF0(FieldSystem *fieldSystem, FollowMonHopEnv *env);
void sub_02023E78(Billboard *billboard, const VecFx32 *scale);

typedef struct FollowMonHopTable {
    s8 yOffsets[8];
    u32 moves[2];
} FollowMonHopTable;

extern const FollowMonHopTable ov01_022096E0;
extern const s8 ov01_022096F0[8];
extern const VecFx32 ov01_02209704;

u32 ov01_02205B14(TaskManager *taskman) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskman);
    FollowMonHopEnv *env = TaskManager_GetEnvironment(taskman);
    LocalMapObject *mapObj;
    VecFx32 pos;
    VecFx32 scale;

    switch (env->state) {
    case 0:
        if (FollowMon_IsActive(fieldSystem) == 0) {
            Heap_Free(env);
            return 1;
        }
        if (ov01_022057C4(fieldSystem) != 0) {
            Heap_Free(env);
            return 1;
        }
        mapObj = FollowMon_GetMapObject(fieldSystem);
        MapObject_UnpauseMovement(mapObj);
        env->state++;
        // fallthrough
    case 1:
        mapObj = FollowMon_GetMapObject(fieldSystem);
        if (MapObject_IsMovementPaused(mapObj) != 0) {
            env->state = ov01_02205CF0(fieldSystem, env);
        }
        break;
    case 2:
        mapObj = FollowMon_GetMapObject(fieldSystem);
        if (MapObject_IsMovementPaused(mapObj) != 0) {
            u8 idx = env->moveIdx;
            env->moveIdx = idx + 1;
            MapObject_SetHeldMovement(mapObj, ov01_022096E0.moves[idx]);
            if (env->moveIdx >= 2) {
                env->state++;
            }
        }
        break;
    case 3:
        mapObj = FollowMon_GetMapObject(fieldSystem);
        if (MapObject_IsMovementPaused(mapObj) != 0) {
            MapObject_SetHeldMovement(mapObj, 0);
            env->state++;
        }
        break;
    case 4: {
        s32 dx = 0x2000;
        mapObj = FollowMon_GetMapObject(fieldSystem);
        if (env->facingEast == 0) {
            dx = -dx;
        }
        MapObject_CopyPositionVector(mapObj, &pos);
        pos.z -= ov01_022096F0[env->step] * 0x1000;
        pos.x += dx;
        pos.y += ov01_022096E0.yOffsets[env->step] * 0x1000;
        MapObject_SetPositionVector(mapObj, &pos);
        env->step++;
        if (env->step >= 8) {
            env->state++;
        }
        break;
    }
    case 5:
        mapObj = FollowMon_GetMapObject(fieldSystem);
        ov01_0220329C(mapObj, 3);
        env->state++;
        break;
    case 6:
        env->timer++;
        if (env->timer >= 0x14) {
            ov01_02205790(fieldSystem, 0);
            scale = ov01_02209704;
            sub_02023E78(ov01_021F771C(fieldSystem->mapObjectManager), &scale);
            sub_02069E84(fieldSystem->followMon.mapObject, 1);
            env->state++;
        }
        break;
    case 7:
        Heap_Free(env);
        return 1;
    }
    return 0;
}
#endif
