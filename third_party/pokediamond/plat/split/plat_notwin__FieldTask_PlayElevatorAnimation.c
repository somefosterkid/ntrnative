/* FieldTask_PlayElevatorAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "constants/elevator_dirs.h"
#include "field/field_system.h"
#include "field_task.h"
#include "global/assert.h"
#include "heap.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"
#include "nnsys/g3d/kernel.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "sound_playback.h"
#include "struct_defs/species.h"
#include "terrain_collision_manager.h"

#include "../notwin/ov06_0224C560.h"

#include "constants/elevator_dirs.h"
#include "res/field/props/models/prop_models.naix"
#include "res/sound/pl_sound_data.naix"
#define ELEVATOR_ANIMATION_TAG 0x1
#define ELEVATOR_ANIMATION_STATE_LOAD               0
#define ELEVATOR_ANIMATION_STATE_PLAY_WITH_SOUND    1
#define ELEVATOR_ANIMATION_STATE_WAIT_FOR_ANIMATION 2
#define ELEVATOR_ANIMATION_STATE_WAIT_FOR_END_SOUND 3
#define ELEVATOR_ANIMATION_STATE_CLEAN_UP           4

BOOL FieldTask_PlayElevatorAnimation(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    ElevatorAnimation *animation = (ElevatorAnimation *)FieldTask_GetEnv(fieldTask);

    switch (animation->state) {
    case ELEVATOR_ANIMATION_STATE_LOAD: {
        NNSG3dResMdl *model;
        NNSG3dResMdlSet *modelSet;
        NNSG3dResFileHeader **modelFile;
        MapProp *mapProp;
        NNSG3dRenderObj *renderObj;
        BOOL mapPropLoaded;

        modelFile = AreaDataManager_GetMapPropModelFile(elevator_lights_nsbmd, fieldSystem->areaDataManager);
        modelSet = NNS_G3dGetMdlSet(*modelFile);
        // NNS_G3dGetMdlByIdx(modelSet, 0) of the D/P-era NitroSystem (no index bounds check)
        model = (NNSG3dResMdl *)((u8 *)modelSet + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&modelSet->dict + modelSet->dict.ofsEntry))->data)->offset);

        mapPropLoaded = FieldSystem_FindLoadedMapPropByModelID(fieldSystem, elevator_lights_nsbmd, &mapProp, NULL);
        GF_ASSERT(mapPropLoaded);
        renderObj = MapProp_GetRenderObj(mapProp);

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, ELEVATOR_ANIMATION_TAG, elevator_lights_nsbmd, renderObj, model, AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager), 2, animation->loopCount, 0);
    }
        (animation->state)++;
        break;
    case ELEVATOR_ANIMATION_STATE_PLAY_WITH_SOUND:
        GF_ASSERT((animation->direction == ELEVATOR_DIR_UP) || (animation->direction == ELEVATOR_DIR_DOWN));

        MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, ELEVATOR_ANIMATION_TAG, animation->direction);
        Sound_PlayEffect(SEQ_SE_DP_ELEBETA2_sseq);

        (animation->state)++;
        break;
    case ELEVATOR_ANIMATION_STATE_WAIT_FOR_ANIMATION:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, ELEVATOR_ANIMATION_TAG)) {
            Sound_StopEffect(SEQ_SE_DP_ELEBETA2_sseq, 0);
            Sound_PlayEffect(SEQ_SE_DP_PINPON_sseq);
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, ELEVATOR_ANIMATION_TAG);
            (animation->state)++;
        }
        break;
    case ELEVATOR_ANIMATION_STATE_WAIT_FOR_END_SOUND:
        if (!Sound_IsEffectPlaying(SEQ_SE_DP_PINPON_sseq)) {
            (animation->state)++;
        }
        break;
    case ELEVATOR_ANIMATION_STATE_CLEAN_UP:
        Heap_Free(animation);
        return TRUE;
    }

    return FALSE;
}
