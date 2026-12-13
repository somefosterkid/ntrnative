#include "pch/global_pch.h"
#define AreaDataManager_GetMapPropTexture ov05_021F4C88
#define FieldTask_GetEnv TaskManager_GetEnvironment
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define HallOfFameHealingAnimation_PokeballOffsets ov06_022523C0
#include <nitro.h>
#include <string.h>

#include "constants/pokemon.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "overlay006/healing_machine_animation.h"

#include "field_task.h"
#include "heap.h"
#include "map_matrix.h"
#include "party.h"
#include "terrain_collision_manager.h"

/* D/P prop_models.naix index (Platinum's differs) */
#define DP_PROP_MODEL_POKECENTER_HEALING_MACHINE_MINI_POKEBALL 517
/* NNS_G3dGetMdlByIdx(set, 0) of the D/P-era NitroSystem (no index bounds check) */
#define DP_G3dGetMdlByIdx0(set) ((NNSG3dResMdl *)((u8 *)(set) + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&(set)->dict + (set)->dict.ofsEntry))->data)->offset))

typedef struct HallOfFameHealingAnimation {
    VecFx32 position;
    u8 pokeballCount;
    u8 currentPokeballIndex;
    u8 pokeballTicks;
    u8 state;
    u8 pokeballLoadedPropIDs[MAX_PARTY_SIZE];
} HallOfFameHealingAnimation;

BOOL FieldTask_PlayHealingAnimation_HallOfFame(FieldTask *param0);

extern VecFx32 HallOfFameHealingAnimation_PokeballOffsets[MAX_PARTY_SIZE];

void FieldSystem_PlayHealingAnimation_HallOfFame(FieldSystem *fieldSystem, const u8 pokeballCount);

BOOL FieldTask_PlayHealingAnimation_HallOfFame(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    HallOfFameHealingAnimation *animation = (HallOfFameHealingAnimation *)FieldTask_GetEnv(param0);

    switch (animation->state) {
    case HEALING_MACHINE_ANIMATION_STATE_START: {
        NNSG3dResMdl *pokeballModel;
        NNSG3dResFileHeader **pokeballModelFile;
        NNSG3dRenderObj *unused;

        pokeballModelFile = AreaDataManager_GetMapPropModelFile(DP_PROP_MODEL_POKECENTER_HEALING_MACHINE_MINI_POKEBALL, fieldSystem->areaDataManager);
        { NNSG3dResMdlSet *set = NNS_G3dGetMdlSet(*pokeballModelFile); pokeballModel = DP_G3dGetMdlByIdx0(set); }

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG, DP_PROP_MODEL_POKECENTER_HEALING_MACHINE_MINI_POKEBALL, NULL, pokeballModel, AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager), 1, 1, 0);
        (animation->state)++;
        break;
    }
    case HEALING_MACHINE_ANIMATION_STATE_ADD_POKEBALL: {
        MapProp *pokeballMapProp;
        NNSG3dRenderObj *pokeballRenderObj;
        VecFx32 pokeballPosition;
        VecFx32 pokeballRotation = { 0, 0, 0 };

        pokeballPosition.x = animation->position.x + HallOfFameHealingAnimation_PokeballOffsets[animation->currentPokeballIndex].x;
        pokeballPosition.y = animation->position.y + HallOfFameHealingAnimation_PokeballOffsets[animation->currentPokeballIndex].y;
        pokeballPosition.z = animation->position.z + HallOfFameHealingAnimation_PokeballOffsets[animation->currentPokeballIndex].z;

        animation->pokeballLoadedPropIDs[animation->currentPokeballIndex] = MapPropManager_LoadOne(fieldSystem->mapPropManager, fieldSystem->areaDataManager, DP_PROP_MODEL_POKECENTER_HEALING_MACHINE_MINI_POKEBALL, &pokeballPosition, &pokeballRotation, fieldSystem->mapPropAnimMan);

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
        (animation->state)++;
        break;
    case HEALING_MACHINE_ANIMATION_STATE_WAIT_FOR_FINAL_ANIMATION:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, HEALING_MACHINE_ANIMATION_POKEBALL_TAG)) {
            u8 pokeballIndex;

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
