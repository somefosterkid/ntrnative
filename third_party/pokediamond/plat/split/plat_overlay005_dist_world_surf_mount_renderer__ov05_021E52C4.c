#include "overlay005/dist_world_surf_mount_renderer.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/field_effect_renderer.h"
#include "constants/map_object.h"
#include "constants/player_avatar.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

#define RENDERER_MIN_Y_OFFSET     FX32_ONE
#define RENDERER_MAX_Y_OFFSET     (FX32_ONE * 4)
#define RENDERER_INITIAL_Y_OFFSET FX32_ONE
#define RENDERER_INITIAL_Y_DELTA  1024

#define MOUNT_ORBIT_DISTANCE 20

#define MOUNT_BASE_POS_FIX_X (FX32_ONE * 0)
#define MOUNT_BASE_POS_FIX_Y (FX32_ONE * 8)
#define MOUNT_BASE_POS_FIX_Z (FX32_ONE * 0)

typedef struct DistWorldSurfMountResources {
    FieldEffectManager *fieldEffMan;
    Simple3DModel surfMountModel;
    Simple3DRenderObj surfMountRenderObj;
} DistWorldSurfMountResources;

typedef struct DistWorldSurfMountUserData {
    enum FaceDirection dir;
    enum AvatarDistortionState avatarDistortionState;
    FieldEffectManager *fieldEffMan;
    DistWorldSurfMountResources *resources;
    MapObject *playerMapObj;
    PlayerAvatar *playerAvatar;
} DistWorldSurfMountUserData;

typedef struct DistWorldSurfMountRenderer {
    u32 flags;
    s16 dir;
    u16 counter;
    u16 orbitAngle;
    u16 orbitDistance;
    Simple3DRotationAngles rotAngles;
    VecFx32 extSpritePosOffset;
    VecFx32 extPosFix;
    fx32 yOffset;
    fx32 yDelta;
    enum AvatarDistortionState avatarDistortionState;
    DistWorldSurfMountUserData userData;
} DistWorldSurfMountRenderer;

void DistWorldSurfMountResources_Init(DistWorldSurfMountResources *resources);
void DistWorldSurfMountResources_Free(DistWorldSurfMountResources *resources);
static void GetFixedRotationAngles(enum AvatarDistortionState avatarDistortionState, enum FaceDirection dir, Simple3DRotationAngles *outRotAngles);

extern const OverworldAnimManagerFuncs sDistWorldSurfMountRendererAnimFuncs;
extern const VecFx32 sInitialMountPosFixes[AVATAR_DISTORTION_STATE_MAX];
extern const VecFx32 sSpriteBasePosOffsets[AVATAR_DISTORTION_STATE_MAX];
extern const VecFx32 sMountPosFixes[AVATAR_DISTORTION_STATE_MAX];
extern const u32 sOrbitAngles[AVATAR_DISTORTION_STATE_MAX];
extern const Simple3DRotationAngles sFixedRotAngles[AVATAR_DISTORTION_STATE_MAX][MAX_DIR];

void *DistWorldSurfMountRenderer_New(FieldEffectManager *fieldEffMan);

void DistWorldSurfMountRenderer_Free(void *context)
{
    DistWorldSurfMountResources *resources = context;

    DistWorldSurfMountResources_Free(resources);
    FieldEffectManager_HeapFree(resources);
}

void DistWorldSurfMountResources_Init(DistWorldSurfMountResources *resources);

void DistWorldSurfMountResources_Free(DistWorldSurfMountResources *resources);

OverworldAnimManager *DistWorldSurfMountRenderer_HandleSurfBegin(PlayerAvatar *playerAvatar, int mountTileX, int mountTileY, int mountTileZ, enum FaceDirection dir, BOOL syncPos, enum AvatarDistortionState avatarDistortionState);

BOOL DistWorldSurfMountRenderer_AnimInit(OverworldAnimManager *animMan, void *context);

void DistWorldSurfMountRenderer_AnimExit(OverworldAnimManager *animMan, void *context);

void DistWorldSurfMountRenderer_AnimTick(OverworldAnimManager *animMan, void *context);

void DistWorldSurfMountRenderer_AnimRender(OverworldAnimManager *animMan, void *context);

void GetFixedRotationAngles(enum AvatarDistortionState avatarDistortionState, enum FaceDirection dir, Simple3DRotationAngles *outRotAngles);

Simple3DRotationAngles *DistWorldSurfMountRenderer_GetSurfMountRotationAngles(OverworldAnimManager *animMan);

void DistWorldSurfMountRenderer_SetFixedRotationAngles(OverworldAnimManager *animMan, enum FaceDirection dir, enum AvatarDistortionState avatarDistortionState);

void DistWorldSurfMountRenderer_SetFlags(OverworldAnimManager *animMan, int mask);

void DistWorldSurfMountRenderer_ClearFlags(OverworldAnimManager *animMan, int mask);

VecFx32 *DistWorldSurfMountRenderer_GetExternalSpritePosOffsetPtr(OverworldAnimManager *animMan);

VecFx32 *DistWorldSurfMountRenderer_GetExternalPosFixPtr(OverworldAnimManager *animMan);

void DistWorldSurfMountRenderer_SetOrbitAngle(OverworldAnimManager *animMan, u16 orbitAngle);

extern const OverworldAnimManagerFuncs sDistWorldSurfMountRendererAnimFuncs;

extern const VecFx32 sInitialMountPosFixes[AVATAR_DISTORTION_STATE_MAX];

extern const VecFx32 sSpriteBasePosOffsets[AVATAR_DISTORTION_STATE_MAX];

extern const VecFx32 sMountPosFixes[AVATAR_DISTORTION_STATE_MAX];

extern const u32 sOrbitAngles[AVATAR_DISTORTION_STATE_MAX];

extern const Simple3DRotationAngles sFixedRotAngles[AVATAR_DISTORTION_STATE_MAX][MAX_DIR];
