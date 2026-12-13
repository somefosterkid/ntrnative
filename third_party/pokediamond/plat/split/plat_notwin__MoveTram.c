/* MoveTram: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "constants/great_marsh_tram.h"
#include "field/field_system.h"
#include "field_task.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "nitro_wl/ARM7/WlParam.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"
#include "nnsys/g3d/kernel.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "sound_playback.h"

#define GREAT_MARSH_TRAM_ANIMATION_TAG 16
#include "res/field/props/models/prop_models.naix"
#include "res/sound/pl_sound_data.naix"
typedef struct GreatMarshTramMovementTask GreatMarshTramMovementTask;
typedef BOOL (*GreatMarshTramMovementFunc)(FieldSystem *, GreatMarshTramMovementTask *, const fx32 *, VecFx32 *);
struct GreatMarshTramMovementTask {
    GreatMarshTramMovementFunc movementFunc;
    u8 isMovingSouth;
    u8 state;
    u8 speedLevel;
    u8 calledTramElapsedFrames;
    int movementType;
    fx32 destPos;
    int slowDownZ;
};

BOOL MoveTram(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    GreatMarshTramMovementTask *task = FieldTask_GetEnv(taskMan);

    switch (task->state) {
    case 0: {
        MapProp *mapProp = MapPropManager_FindLoadedPropByModelID(fieldSystem->mapPropManager, great_marsh_train_nsbmd);
        NNSG3dRenderObj *renderObj = MapProp_GetRenderObj(mapProp);
        NNSG3dResFileHeader **modelFile = AreaDataManager_GetMapPropModelFile(great_marsh_train_nsbmd, fieldSystem->areaDataManager);
        NNSG3dResMdlSet *modelSet = NNS_G3dGetMdlSet(*modelFile);
        // NNS_G3dGetMdlByIdx(modelSet, 0) of the D/P-era NitroSystem (no index bounds check)
        NNSG3dResMdl *model = (NNSG3dResMdl *)((u8 *)modelSet + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&modelSet->dict + modelSet->dict.ofsEntry))->data)->offset);

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, GREAT_MARSH_TRAM_ANIMATION_TAG, great_marsh_train_nsbmd, renderObj, model, AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager), 1, -1, FALSE);
        MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, GREAT_MARSH_TRAM_ANIMATION_TAG, 0);
        task->state++;
        break;
    }
    case 1:
        if (task->movementType == GREAT_MARSH_TRAM_MOVEMENT_RIDE) {
            Sound_PlayEffect(SEQ_SE_DP_TRAIN04_sseq);
        }

        task->state++;
    case 2:
        if (!Sound_IsEffectPlaying(SEQ_SE_DP_TRAIN04_sseq)) {
            task->state++;
        }
        break;
    case 3: {
        MapProp *tram = MapPropManager_FindLoadedPropByModelID(fieldSystem->mapPropManager, great_marsh_train_nsbmd);
        VecFx32 tramPosition;
        tramPosition = MapProp_GetPosition(tram);

        if (task->movementFunc(fieldSystem, task, &task->destPos, &tramPosition)) {
            task->state++;
        }

        MapProp_SetPosition(tram, &tramPosition);
        break;
    }
    case 4:
        MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, GREAT_MARSH_TRAM_ANIMATION_TAG);
        task->state++;
        break;
    case 5:
        Heap_Free(task);
        return TRUE;
    }

    return FALSE;
}
