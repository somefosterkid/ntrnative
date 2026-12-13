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

OverworldAnimManager *SurfMountRenderer_HandleSurfBegin(MapObject *playerMapObj, int tileX, int tileZ, int dir, BOOL syncPos)
{
    SurfMountUserData userData;
    VecFx32 mapObjPos = { 0, 0, 0 };

    userData.dir = dir;
    userData.fieldEffMan = MapObject_GetFieldEffectManager(playerMapObj);
    userData.resources = FieldEffectManager_GetRendererContext(userData.fieldEffMan, 0x11);
    userData.playerMapObj = playerMapObj;

    if (!syncPos) {
        FieldSystem *fieldSystem = MapObject_FieldSystem(playerMapObj);

        mapObjPos.x = MAP_OBJECT_COORD_CENTER_TO_FX32(tileX);
        mapObjPos.z = MAP_OBJECT_COORD_CENTER_TO_FX32(tileZ);
        MapObject_RecalculatePositionHeight(fieldSystem, &mapObjPos);
    } else {
        VecFx32 spritePosOffset = { MAP_OBJECT_BASE_POS_OFFSET_X, MAP_OBJECT_BASE_POS_OFFSET_Y, MAP_OBJECT_BASE_POS_OFFSET_Z };

        MapObject_GetPosPtr(playerMapObj, &mapObjPos);
        MapObject_SetSpritePosOffset(playerMapObj, &spritePosOffset);
    }

    int taskPriority = MapObject_CalculateTaskPriority(playerMapObj, 2);
    return FieldEffectManager_InitAnimManager(userData.fieldEffMan, &sSurfMountRendererAnimFuncs, &mapObjPos, syncPos, &userData, taskPriority);
}

BOOL SurfMountRenderer_AnimInit(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_AnimExit(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_AnimTick(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_AnimRender(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_SetSyncPos(OverworldAnimManager *animMan, BOOL syncPos);

extern const OverworldAnimManagerFuncs sSurfMountRendererAnimFuncs;
