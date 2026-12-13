/* LoadFurniturePropModel: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_0224249C.h"
#include "error_handling.h"
#include "field/field_system.h"
#include "field/field_system_sub2_decl.h"
#include "field_task.h"
#include "heap.h"
#include "nitro/fs/file.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "overlay005/map_prop.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"
#include "unk_020655F4.h"

#include "field/field_system_sub2_t.h"

BOOL LoadFurniturePropModel(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    DPSlidingBagTask *env = FieldTask_GetEnv(task);
    FieldSystem_sub2 *mapFeatures = fieldSystem->unk_04;
    DPSlidingBagGym *gym = mapFeatures->dynamicMapFeaturesData;
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (env->state) {
    case 0:
        Sound_PlayEffect(0x616);
        if (gym->moveAnimCode == 4) {
            LocalMapObj_SetAnimationCode(playerObj, 0xF);
        } else {
            LocalMapObj_SetAnimationCode(playerObj, 0xE);
        }
        env->state++;
        break;
    case 1: {
        MapProp *prop = MapPropManager_GetLoadedProp(fieldSystem->mapPropManager, gym->propIndices[gym->movingBag]);
        VecFx32 pos;

        pos = MapProp_GetPosition(prop);

        if (gym->moveAnimCode == 4) {
            pos.x += 2 * FX32_ONE;
            if (pos.x >= gym->moveTargetX) {
                pos.x = gym->moveTargetX;
                env->state++;
            }
        } else if (gym->moveAnimCode == 5) {
            pos.x -= 2 * FX32_ONE;
            if (pos.x <= gym->moveTargetX) {
                pos.x = gym->moveTargetX;
                env->state++;
            }
        } else {
            ErrorHandling_AssertFail();
        }
        MapProp_SetPosition(prop, &pos);
        break;
    }
    case 2: {
        MapObject *mapObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(mapObj) == TRUE) {
            sub_020656AC(mapObj);
            Sound_StopEffect(0x616, 0);
            env->state++;
        }
        break;
    }
    case 3:
        Heap_Free(env);
        return TRUE;
    }

    return FALSE;
}
