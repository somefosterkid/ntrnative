/* FieldTask_UseSurf: no Platinum/HGSS twin; hand-written from the D/P asm (Platinum's SurfTaskEnv as the guide) */
#include <nitro.h>

#include "constants/map_object.h"
#include "generated/movement_actions.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F2850.h"
#include "overlay005/surf_mount_renderer.h"

#include "../notwin/ov05_021E6484.h"

#include "field_bgm.h"
#include "field_task.h"
#include "map_object.h"
#include "player_avatar.h"
#include "unk_020655F4.h"

BOOL FieldTask_UseSurf(FieldTask *task)
{
    SurfTaskEnv *env = FieldTask_GetEnv(task);

    switch (env->state) {
    case 0:
        FieldBGM_SetOverride(env->fieldSystem, 0);
        FieldBGM_TryFadeOut(env->fieldSystem, 0x47F, 1);
        env->state++;
        env->state++;
        break;

    case 1:
        env->counter++;

        if (env->counter > 10) {
            env->counter = 0;
            env->state++;
        }

        break;

    case 2:
        if (env->monRideTask.playCutIn == 1) {
            NewMonRideCutIn(env->fieldSystem, &env->monRideTask);
            env->state++;
        } else {
            env->state = 4;
        }

        break;

    case 3:
        if (CheckMonRideCutInFinished(&env->monRideTask) == 1) {
            env->state++;
        }

        break;

    case 4: {
        int x = PlayerAvatar_GetXPos(env->playerAvatar) + MapObject_GetDxFromDir(env->direction);
        int z = PlayerAvatar_GetZPos(env->playerAvatar) + MapObject_GetDzFromDir(env->direction);

        env->surfMount = SurfMountRenderer_HandleSurfBegin(env->playerObject, x, z, env->direction, FALSE);
        PlayerAvatar_SetSurfMountAnimManager(env->playerAvatar, env->surfMount);
        PlayerAvatar_SetPlayerState(env->playerAvatar, 2);
        env->state++;
        break;
    }

    case 5:
        env->counter++;

        if (env->counter > 10) {
            PlayerAvatar_Redraw(env->playerAvatar, Player_GetSpriteFromStateAndGender(0, PlayerAvatar_GetGender(env->playerAvatar)));
            env->counter = 0;
            env->state++;
        }

        break;

    case 6:
        if (LocalMapObj_IsAnimationSet(env->playerObject) == TRUE) {
            int movementAction = MovementAction_TurnActionTowardsDir(env->direction, MOVEMENT_ACTION_JUMP_NEAR_FAST_NORTH);

            LocalMapObj_SetAnimationCode(env->playerObject, movementAction);
            env->state++;
        }

        break;

    case 7:
        if (LocalMapObj_CheckAnimationFinished(env->playerObject)) {
            sub_020656AC(env->playerObject);
            SurfMountRenderer_SetSyncPos(env->surfMount, TRUE);
            PlayerAvatar_Redraw(env->playerAvatar, Player_GetSpriteFromStateAndGender(2, PlayerAvatar_GetGender(env->playerAvatar)));
            MonRideTaskEnv_Free(env);
            return TRUE;
        }

        break;
    }

    return FALSE;
}
