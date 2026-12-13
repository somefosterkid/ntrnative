/* FieldTask_PlatformLiftGoDown: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_task.h"
#include "global/assert.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro_wl/ARM7/WlParam.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/map_prop.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"

#include "../notwin/sub_02064B70.h"

enum PlatformLiftFieldTaskState { PLATFORM_LIFT_STATE_START_MOVING = 0, PLATFORM_LIFT_STATE_MOVE, PLATFORM_LIFT_STATE_FINISH_MOVING, PLATFORM_LIFT_STATE_END };
void PlatformLift_PlaySoundEffect(const int kind);
void PlatformLift_StopSoundEffect(const int kind);
#include "res/field/props/models/prop_models.naix"

void *TaskManager_GetEnvironment(FieldTask *task);
FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
extern const PlatformLiftModelIDs UNK_020F7D4C[3];

BOOL FieldTask_PlatformLiftGoDown(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskMan);
    PlatformLiftFieldTaskEnv *taskEnv = TaskManager_GetEnvironment(taskMan);

    switch (taskEnv->state) {
    case PLATFORM_LIFT_STATE_START_MOVING:
        PlayerAvatar_SetHeightCalculationEnabled(fieldSystem->playerAvatar, FALSE);
        PlatformLift_PlaySoundEffect(taskEnv->kind);

        taskEnv->state++;
        break;

    case PLATFORM_LIFT_STATE_MOVE: {
        MapProp *platformLiftMapProp;

        if (taskEnv->isIronIslandB2FLeftRoom) {
            platformLiftMapProp = MapPropManager_FindLoadedPropByModelID(fieldSystem->mapPropManager, iron_island_platform_lift_nsbmd);
        } else {
            PlatformLiftModelIDs platformLiftModels = UNK_020F7D4C[2];

            BOOL platformLiftFound = FieldSystem_FindLoadedMapPropByModelIDs(fieldSystem, platformLiftModels.ids, 2, &platformLiftMapProp, NULL);
            GF_ASSERT(platformLiftFound);
        }

        VecFx32 platformLiftPosition;

        platformLiftPosition = MapProp_GetPosition(platformLiftMapProp);
        platformLiftPosition.y -= FX32_ONE;

        if (platformLiftPosition.y <= taskEnv->targetHeight) {
            platformLiftPosition.y = taskEnv->targetHeight;
            PlatformLift_StopSoundEffect(taskEnv->kind);

            taskEnv->state++;
        }

        Player_SetYPos(fieldSystem->playerAvatar, platformLiftPosition.y);
        MapProp_SetPosition(platformLiftMapProp, &platformLiftPosition);

        break;
    }

    case PLATFORM_LIFT_STATE_FINISH_MOVING:
        DynamicTerrainHeightManager_SetHeight(0, taskEnv->targetHeight, fieldSystem->dynamicTerrainHeightMan);
        PlayerAvatar_SetHeightCalculationEnabledAndUpdate(fieldSystem->playerAvatar, TRUE);
        Sound_PlayEffect(SEQ_SE_DP_KI_GASYAN_sseq);

        taskEnv->state++;
        break;

    case PLATFORM_LIFT_STATE_END:
        Heap_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}
