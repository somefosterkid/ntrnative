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

BOOL SurfMountRenderer_AnimInit(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_AnimExit(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_AnimTick(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_AnimRender(OverworldAnimManager *animMan, void *context);

void SurfMountRenderer_SetSyncPos(OverworldAnimManager *animMan, BOOL syncPos)
{
    SurfMountRenderer *renderer = OverworldAnimManager_GetFuncsContext(animMan);

    renderer->syncPos = syncPos;
    renderer->yOffset = RENDERER_INITIAL_Y_OFFSET;
    renderer->yDelta = RENDERER_INITIAL_Y_DELTA;
}

extern const OverworldAnimManagerFuncs sSurfMountRendererAnimFuncs;
