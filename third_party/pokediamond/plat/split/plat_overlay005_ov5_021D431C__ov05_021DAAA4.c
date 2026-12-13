#include "overlay005/ov5_021D431C.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/fieldmap.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "camera.h"
#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_02056B30.h"
#include "unk_020655F4.h"

#include "res/field/props/models/prop_models.naix"

typedef struct UnkStruct_ov5_021D432C_t {
    int unk_00;
    TerrainCollisionHitbox unk_04;
    int unk_14;
    int unk_18;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    BOOL unk_20;
    u16 unk_24;
} UnkStruct_ov5_021D432C;

typedef struct UnkStruct_ov5_021D4E00_t {
    int unk_00;
    u8 unk_04;
    BOOL unk_08;
    u16 unk_0C;
} UnkStruct_ov5_021D4E00;

static void ov5_021D4798(Camera *camera, u8 *param1);
static void ov5_021D47DC(Camera *camera, u8 *param1);
u8 DoorAnimation_GetSoundEffectType(const int doorModelID);

UnkStruct_ov5_021D432C *ov5_021D431C(void);

void ov5_021D432C(UnkStruct_ov5_021D432C *param0);

void ov5_021D4334(const int param0, const int param1, UnkStruct_ov5_021D432C *param2);

BOOL ov5_021D433C(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1);

BOOL ov5_021D453C(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1);

void ov5_021D4798(Camera *camera, u8 *param1);

void ov5_021D47DC(Camera *camera, u8 *param1);

u8 DoorAnimation_GetSoundEffectType(const int doorModelID);

BOOL ov5_021D4858(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1, const u8 param2)
{
    MapObject *v0;

    switch (param1->unk_00) {
    case 0: {
        BOOL v1;
        MapProp *v2;
        TerrainCollisionHitbox v3;
        int v4;
        int v5[] = {
            pokecenter_stair_up_left_nsbmd,
            pokecenter_stair_down_left_nsbmd,
            pokecenter_stair_up_right_nsbmd,
            pokecenter_stair_down_right_nsbmd
        };

        if (param2 == 2) {
            TerrainCollisionHitbox_Init(param1->unk_14, param1->unk_18, -1, 0, 2, 1, &v3);
        } else {
            TerrainCollisionHitbox_Init(param1->unk_14, param1->unk_18, 0, 0, 2, 1, &v3);
        }

        param1->unk_1C = 2;
        v1 = sub_0204A94C(fieldSystem, v5, NELEMS(v5), &v3, &v2, &v4);

        if (v1) {
            u8 v6;
            NNSG3dResTex *v7;

            v7 = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 2, v4, MapProp_GetRenderObj(v2), BattleSystem_GetPCBoxes(v2), v7, 1, 1, 1);
        } else {
            GF_ASSERT(FALSE);
            return 1;
        }

        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_PAUSE_ANIMATION);
        } else {
            GF_ASSERT(FALSE);
        }

        (param1->unk_00)++;
    } break;
    case 1:
        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, 2, 0, 1557);

        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            int v8;

            if (param2 == 3) {
                v8 = 0xb;
            } else {
                v8 = 0xa;
            }

            LocalMapObj_SetAnimationCode(v0, v8);
        } else {
            GF_ASSERT(FALSE);
        }

        (param1->unk_00)++;
        break;
    case 2:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_RESUME_ANIMATION);
            (param1->unk_00)++;
        }
        break;
    case 3:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            int v9;

            if (param2 == 3) {
                v9 = 0xb;
            } else {
                v9 = 0xa;
            }

            LocalMapObj_SetAnimationCode(v0, v9);
            (param1->unk_00)++;
        }
        break;
    case 4:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            MapObject_ClearHeldMovementIfActive(v0);
            (param1->unk_00)++;
        }
        break;
    case 5: {
        BOOL v10;

        v10 = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, 2);

        if (v10 && IsScreenFadeDone()) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 2);
            Sound_StopEffect(1557, 0);
            return 1;
        }
    } break;
    }

    return 0;
}

BOOL ov5_021D4A24(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1, const u8 param2)
{
    MapObject *v0;

    switch (param1->unk_00) {
    case 0: {
        BOOL v1;
        MapProp *v2;
        TerrainCollisionHitbox v3;
        int v4;
        int v5[] = {
            pokecenter_stair_up_left_nsbmd,
            pokecenter_stair_down_left_nsbmd,
            pokecenter_stair_up_right_nsbmd,
            pokecenter_stair_down_right_nsbmd
        };

        if (param2 == 2) {
            TerrainCollisionHitbox_Init(param1->unk_14, param1->unk_18, -1, 0, 2, 1, &v3);
        } else {
            TerrainCollisionHitbox_Init(param1->unk_14, param1->unk_18, 0, 0, 2, 1, &v3);
        }

        param1->unk_1C = 2;
        v1 = sub_0204A94C(fieldSystem, v5, NELEMS(v5), &v3, &v2, &v4);

        if (v1) {
            u8 v6;
            NNSG3dResTex *v7;

            v7 = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 2, v4, MapProp_GetRenderObj(v2), BattleSystem_GetPCBoxes(v2), v7, 1, 1, 0);
        } else {
            GF_ASSERT(FALSE);
            return 1;
        }

        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_PAUSE_ANIMATION);
        } else {
            GF_ASSERT(FALSE);
        }

        (param1->unk_00)++;
    } break;
    case 1:
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, 2, 0, 1557);
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            int v8;

            if (param2 == 2) {
                v8 = 0xa;
            } else {
                v8 = 0xb;
            }

            LocalMapObj_SetAnimationCode(v0, v8);
        } else {
            GF_ASSERT(FALSE);
        }

        (param1->unk_00)++;
        break;
    case 2:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(v0) == 1) {
            LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_RESUME_ANIMATION);

            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
            (param1->unk_00)++;
        }
        break;
    case 3:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            MapObject_ClearHeldMovementIfActive(v0);
            (param1->unk_00)++;
        }
        break;
    case 4: {
        BOOL v9;

        v9 = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, 2);

        if (v9 && IsScreenFadeDone()) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 2);

            Sound_StopEffect(1557, 0);
            return 1;
        }
    } break;
    }

    return 0;
}

BOOL FieldTask_WaitForAnimation(FieldTask *task);

void DoorAnimation_FindDoorAndLoad(FieldSystem *fieldSystem, const int x, const int z, const u8 tag);

void DoorAnimation_PlayOpenAnimation(FieldSystem *fieldSystem, const u8 tag);

void DoorAnimation_PlayCloseAnimation(FieldSystem *fieldSystem, const u8 tag);

void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, const u8 tag);

void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, const u8 tag);

void ov5_021D4D78(const int param0, const int param1, const int param2, FieldSystem *fieldSystem);

UnkStruct_ov5_021D4E00 *ov5_021D4E00(void);

BOOL ov5_021D4E10(FieldTask *param0);

BOOL ov5_021D4F14(FieldTask *param0);

BOOL ov5_021D4FA0(FieldTask *param0);

BOOL ov5_021D5020(FieldTask *param0);

BOOL ov5_021D5150(FieldTask *param0);
