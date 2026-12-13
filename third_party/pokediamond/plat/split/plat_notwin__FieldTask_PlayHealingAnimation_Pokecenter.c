/* FieldTask_PlayHealingAnimation_Pokecenter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "constants/pokemon.h"
#include "field/field_system.h"
#include "field_task.h"
#include "global/assert.h"
#include "heap.h"
#include "inlines.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"
#include "nnsys/g3d/kernel.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "overlay006/healing_machine_animation.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"

#include "../notwin/ov06_0224C2F4.h"

#include "overlay006/healing_machine_animation.h"
#include "res/field/props/models/prop_models.naix"
#include "res/sound/pl_sound_data.naix"
extern VecFx32 ov06_02252358[MAX_PARTY_SIZE];

BOOL FieldTask_PlayHealingAnimation_Pokecenter(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    PokecenterHealingAnimation *animation = (PokecenterHealingAnimation *)FieldTask_GetEnv(param0);

    switch (animation->state) {
    case HEALING_MACHINE_ANIMATION_STATE_START: {
        NNSG3dResMdl *pokeballModel;
        NNSG3dResMdlSet *pokeballModelSet;
        NNSG3dResMdlSet *screenModelSet;
        NNSG3dResFileHeader **pokeballModelFile;
        NNSG3dResMdl *screenModel;
        NNSG3dResFileHeader **screenModelFile;
        MapProp *screenMapProp;
        NNSG3dRenderObj *screenRenderObj;
        BOOL screenFound;

        pokeballModelFile = AreaDataManager_GetMapPropModelFile(pokecenter_healing_machine_mini_pokeball_nsbmd, fieldSystem->areaDataManager);
        screenModelFile = AreaDataManager_GetMapPropModelFile(pokecenter_healing_machine_tv_nsbmd, fieldSystem->areaDataManager);
        // NNS_G3dGetMdlByIdx(set, 0) of the D/P-era NitroSystem (no index bounds check)
        pokeballModelSet = NNS_G3dGetMdlSet(*pokeballModelFile);
        pokeballModel = (NNSG3dResMdl *)((u8 *)pokeballModelSet + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&pokeballModelSet->dict + pokeballModelSet->dict.ofsEntry))->data)->offset);
        screenModelSet = NNS_G3dGetMdlSet(*screenModelFile);
        screenModel = (NNSG3dResMdl *)((u8 *)screenModelSet + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&screenModelSet->dict + screenModelSet->dict.ofsEntry))->data)->offset);

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG, pokecenter_healing_machine_mini_pokeball_nsbmd, NULL, pokeballModel, AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager), 1, 1, 0);

        screenFound = FieldSystem_FindLoadedMapPropByModelID(fieldSystem, pokecenter_healing_machine_tv_nsbmd, &screenMapProp, NULL);
        GF_ASSERT(screenFound);
        screenRenderObj = MapProp_GetRenderObj(screenMapProp);

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_SCREEN_TAG, pokecenter_healing_machine_tv_nsbmd, screenRenderObj, screenModel, AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager), 1, 1, 0);
        (animation->state)++;
        break;
    }
    case HEALING_MACHINE_ANIMATION_STATE_ADD_POKEBALL: {
        MapProp *pokeballMapProp;
        NNSG3dRenderObj *pokeballRenderObj;
        VecFx32 pokeballPosition;
        VecFx32 pokeballRotation = { 0, 0, 0 };

        pokeballPosition.x = animation->position.x + ov06_02252358[animation->currentPokeballIndex].x;
        pokeballPosition.y = animation->position.y + ov06_02252358[animation->currentPokeballIndex].y;
        pokeballPosition.z = animation->position.z + ov06_02252358[animation->currentPokeballIndex].z;

        Sound_PlayEffect(SEQ_SE_DP_BOWA_sseq);

        animation->pokeballLoadedPropIDs[animation->currentPokeballIndex] = MapPropManager_LoadOne(fieldSystem->mapPropManager, fieldSystem->areaDataManager, pokecenter_healing_machine_mini_pokeball_nsbmd, &pokeballPosition, &pokeballRotation, fieldSystem->mapPropAnimMan);

        pokeballMapProp = MapPropManager_GetLoadedPropSafely(fieldSystem->mapPropManager, animation->pokeballLoadedPropIDs[animation->currentPokeballIndex]);
        pokeballRenderObj = MapProp_GetRenderObj(pokeballMapProp);
        MapPropOneShotAnimationManager_SetAnimationRenderObj(fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG, animation->currentPokeballIndex, pokeballRenderObj);
        (animation->state)++;
        break;
    }
    case HEALING_MACHINE_ANIMATION_STATE_WAIT_FOR_POKEBALL:
        if (animation->pokeballTicks < HEALING_MACHINE_ANIMATION_POKEBALL_MAX_TICKS) {
            animation->pokeballTicks++;
            break;
        } else {
            animation->pokeballTicks = 0;
        }

        animation->currentPokeballIndex++;

        if (animation->currentPokeballIndex < animation->pokeballCount) {
            (animation->state) = HEALING_MACHINE_ANIMATION_STATE_ADD_POKEBALL;
        } else {
            (animation->state)++;
        }

        break;
    case HEALING_MACHINE_ANIMATION_STATE_PLAY_FINAL_ANIMATION:
        MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG, 0);
        MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_SCREEN_TAG, 0);
        Sound_PlayFanfare(SEQ_ASA_sseq);
        (animation->state)++;
        break;
    case HEALING_MACHINE_ANIMATION_STATE_WAIT_FOR_FINAL_ANIMATION:
        if ((MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG)) && (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_SCREEN_TAG)) && (Sound_IsBGMPausedByFanfare() == FALSE)) {
            u8 pokeballIndex;

            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_SCREEN_TAG);
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG);

            for (pokeballIndex = 0; pokeballIndex < animation->pokeballCount; pokeballIndex++) {
                MapPropManager_ClearOne(animation->pokeballLoadedPropIDs[pokeballIndex], fieldSystem->mapPropManager);
            }

            (animation->state)++;
        }
        break;
    case HEALING_MACHINE_ANIMATION_STATE_CLEAN_UP:
        Heap_Free(animation);
        return TRUE;
    }

    return FALSE;
}
