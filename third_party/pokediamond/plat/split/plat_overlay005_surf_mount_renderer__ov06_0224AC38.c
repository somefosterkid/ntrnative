#include "overlay005/surf_mount_renderer.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/field_effect_renderer.h"
#include "constants/map_object.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

#define RENDERER_MIN_Y_OFFSET     FX32_ONE
#define RENDERER_MAX_Y_OFFSET     (FX32_ONE * 4)
#define RENDERER_INITIAL_Y_OFFSET FX32_ONE
#define RENDERER_INITIAL_Y_DELTA  0x400

#define MAP_OBJECT_BASE_POS_OFFSET_X 0
#define MAP_OBJECT_BASE_POS_OFFSET_Y (FX32_ONE * 7)
#define MAP_OBJECT_BASE_POS_OFFSET_Z (FX32_ONE * 4)

typedef struct SurfMountResources {
    FieldEffectManager *fieldEffMan;
    Simple3DModel surfMountModel;
    Simple3DRenderObj surfMountRenderObj;
} SurfMountResources;

typedef struct SurfMountUserData {
    int dir;
    FieldEffectManager *fieldEffMan;
    SurfMountResources *resources;
    MapObject *playerMapObj;
} SurfMountUserData;

typedef struct SurfMountRenderer {
    BOOL inactive;
    int dirRaw;
    int dir;
    int mapObjLocalID;
    int mapHeaderID;
    int counter;
    BOOL syncPos;
    fx32 yOffset;
    fx32 yDelta;
    SurfMountUserData userData;
} SurfMountRenderer;

void SurfMountResources_Init(SurfMountResources *resources);
void SurfMountResources_Free(SurfMountResources *resources);

extern const OverworldAnimManagerFuncs sSurfMountRendererAnimFuncs;

void *SurfMountRenderer_New(FieldEffectManager *fieldEffMan);

void SurfMountRenderer_Free(void *context);

void SurfMountResources_Init(SurfMountResources *resources);

void SurfMountResources_Free(SurfMountResources *resources);

OverworldAnimManager *SurfMountRenderer_HandleSurfBegin(MapObject *playerMapObj, int tileX, int tileZ, int dir, BOOL syncPos);

BOOL SurfMountRenderer_AnimInit(OverworldAnimManager *animMan, void *context)
{
    SurfMountRenderer *renderer = context;
    const SurfMountUserData *userData = OverworldAnimManager_GetUserData(animMan);
    MapObject *playerMapObj = userData->playerMapObj;

    renderer->userData = *userData;
    renderer->mapObjLocalID = MapObject_GetLocalID(playerMapObj);
    renderer->mapHeaderID = MapObject_GetMapHeaderID(playerMapObj);
    renderer->dir = userData->dir;
    renderer->syncPos = OverworldAnimManager_GetUserInt(animMan);
    renderer->yOffset = RENDERER_INITIAL_Y_OFFSET;
    renderer->yDelta = RENDERER_INITIAL_Y_DELTA;

    return TRUE;
}

void SurfMountRenderer_AnimExit(OverworldAnimManager *animMan, void *context)
{
    SurfMountRenderer *renderer = context;
    MapObject *playerMapObj = renderer->userData.playerMapObj;
    VecFx32 spritePosOffset = { 0, 0, 0 };

    MapObject_SetSpritePosOffset(playerMapObj, &spritePosOffset);
}

void SurfMountRenderer_AnimTick(OverworldAnimManager *animMan, void *context)
{
    SurfMountRenderer *renderer = context;
    MapObject *playerMapObj = renderer->userData.playerMapObj;

    if (!sub_02062764(playerMapObj, renderer->mapObjLocalID, renderer->mapHeaderID)) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    renderer->inactive = FALSE;
    renderer->dirRaw = MapObject_GetFacingDir(playerMapObj);

    if (renderer->dirRaw == DIR_NONE) {
        renderer->inactive = TRUE;
        return;
    }

    if (!renderer->syncPos) {
        return;
    }

    renderer->dir = renderer->dirRaw;
    renderer->yOffset += renderer->yDelta;

    if (renderer->yOffset >= RENDERER_MAX_Y_OFFSET) {
        renderer->yOffset = RENDERER_MAX_Y_OFFSET;
        renderer->yDelta = -renderer->yDelta;
    } else if (renderer->yOffset <= RENDERER_MIN_Y_OFFSET) {
        renderer->yOffset = RENDERER_MIN_Y_OFFSET;
        renderer->yDelta = -renderer->yDelta;
    }

    VecFx32 spritePosOffset;
    spritePosOffset.x = MAP_OBJECT_BASE_POS_OFFSET_X;
    spritePosOffset.y = MAP_OBJECT_BASE_POS_OFFSET_Y + renderer->yOffset;
    spritePosOffset.z = MAP_OBJECT_BASE_POS_OFFSET_Z;

    MapObject_SetSpritePosOffset(playerMapObj, &spritePosOffset);

    VecFx32 mapObjPos;

    MapObject_GetPosPtr(playerMapObj, &mapObjPos);
    mapObjPos.y += renderer->yOffset - FX32_ONE;
    OverworldAnimManager_SetPosition(animMan, &mapObjPos);
}

void SurfMountRenderer_AnimRender(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_SetSyncPos(OverworldAnimManager *animMan, BOOL syncPos);

extern const OverworldAnimManagerFuncs sSurfMountRendererAnimFuncs;
