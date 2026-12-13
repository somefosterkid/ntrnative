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

void ov5_021D4798(Camera *camera, u8 *param1);
void ov5_021D47DC(Camera *camera, u8 *param1);
static u8 DoorAnimation_GetSoundEffectType(const int doorModelID);

UnkStruct_ov5_021D432C *ov5_021D431C(void);

void ov5_021D432C(UnkStruct_ov5_021D432C *param0);

void ov5_021D4334(const int param0, const int param1, UnkStruct_ov5_021D432C *param2);

BOOL ov5_021D433C(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1);

BOOL ov5_021D453C(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1);

void ov5_021D4798(Camera *camera, u8 *param1);

void ov5_021D47DC(Camera *camera, u8 *param1);

u8 DoorAnimation_GetSoundEffectType(const int doorModelID);

BOOL ov5_021D4858(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1, const u8 param2);

BOOL ov5_021D4A24(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1, const u8 param2);

BOOL FieldTask_WaitForAnimation(FieldTask *task);

void DoorAnimation_FindDoorAndLoad(FieldSystem *fieldSystem, const int x, const int z, const u8 tag);

void DoorAnimation_PlayOpenAnimation(FieldSystem *fieldSystem, const u8 tag);

void DoorAnimation_PlayCloseAnimation(FieldSystem *fieldSystem, const u8 tag);

void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, const u8 tag);

void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, const u8 tag);

void ov5_021D4D78(const int param0, const int param1, const int param2, FieldSystem *fieldSystem);

UnkStruct_ov5_021D4E00 *ov5_021D4E00(void);

BOOL ov5_021D4E10(FieldTask *param0)
{
    MapObject *v0;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_ov5_021D4E00 *v2 = FieldTask_GetEnv(param0);

    switch (v2->unk_00) {
    case 0:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar) == 1) {
            MapObject_SetHidden(v0, 1);
            (v2->unk_00) = 1;
        } else {
            MapObject_SetHidden(v0, 0);
            (v2->unk_00) = 3;
        }

        v2->unk_08 = 0;
        v2->unk_04 = 0;

        {
            v2->unk_0C = Camera_GetFOV(fieldSystem->camera);
            Camera_AdjustFOV(-96, fieldSystem->camera);
        }

        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 6, 1, HEAP_ID_FIELD2);
        v2->unk_08 = 1;
        break;
    case 1:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHidden(v0, 0);
        LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (v2->unk_00)++;
        break;
    case 2:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            MapObject_ClearHeldMovementIfActive(v0);
            (v2->unk_00)++;
        }
        break;
    case 3:
        if (IsScreenFadeDone() && (v2->unk_0C == Camera_GetFOV(fieldSystem->camera))) {
            Heap_Free(v2);
            return 1;
        }
        break;
    }

    if (v2->unk_08) {
        ov5_021D47DC(fieldSystem->camera, &v2->unk_04);
    }

    return 0;
}

BOOL ov5_021D4F14(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_ov5_021D4E00 *v1 = FieldTask_GetEnv(param0);

    switch (v1->unk_00) {
    case 0: {
        MapObject *v2;

        v2 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        MapObject_SetHidden(v2, 1);

        v1->unk_08 = 0;
        v1->unk_04 = 0;

        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2_sseq);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 6, 1, HEAP_ID_FIELD2);

        v1->unk_08 = 1;
        (v1->unk_00)++;
    } break;
    case 1:
        if (IsScreenFadeDone()) {
            Heap_Free(v1);
            return 1;
        }
        break;
    }

    if (v1->unk_08) {
        ov5_021D4798(fieldSystem->camera, &v1->unk_04);
    }

    return 0;
}

BOOL ov5_021D4FA0(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_ov5_021D4E00 *v1 = FieldTask_GetEnv(param0);

    switch (v1->unk_00) {
    case 0: {
        v1->unk_08 = 0;
        v1->unk_04 = 0;

        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2_sseq);
        NewFieldFadeEnvironment(param0, 0, 16, 0, 0x0, 6, 1, HEAP_ID_FIELD2);

        v1->unk_08 = 1;
        (v1->unk_00)++;
    } break;
    case 1:
        if (IsScreenFadeDone()) {
            Heap_Free(v1);
            return 1;
        }
        break;
    }

    if (v1->unk_08) {
        ov5_021D4798(fieldSystem->camera, &v1->unk_04);
    }

    return 0;
}

BOOL ov5_021D5020(FieldTask *param0)
{
    MapObject *v0;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_ov5_021D4E00 *v2 = FieldTask_GetEnv(param0);

    switch (v2->unk_00) {
    case 0: {
        u8 v3;
        u8 v4;

        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        v3 = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        if (v3 == 1) {
            MapObject_SetHidden(v0, 1);
            (v2->unk_00) = 1;
        } else {
            MapObject_SetHidden(v0, 0);
            (v2->unk_00) = 3;
        }

        v2->unk_08 = 0;
        v2->unk_04 = 0;

        {
            v2->unk_0C = Camera_GetFOV(fieldSystem->camera);
            Camera_AdjustFOV(-96, fieldSystem->camera);
        }

        switch (v3) {
        case 0:
            v4 = 3;
            break;
        case 1:
            v4 = 5;
            break;
        case 2:
            v4 = 7;
            break;
        case 3:
            v4 = 39;
            break;
        default:
            GF_ASSERT(FALSE);
        }

        NewFieldFadeEnvironment(param0, 0, v4, 1, 0x0, 6, 1, HEAP_ID_FIELD2);
        v2->unk_08 = 1;
    } break;
    case 1:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHidden(v0, 0);
        LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (v2->unk_00)++;
        break;
    case 2:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            MapObject_ClearHeldMovementIfActive(v0);
            (v2->unk_00)++;
        }
        break;
    case 3:
        if (IsScreenFadeDone() && (v2->unk_0C == Camera_GetFOV(fieldSystem->camera))) {
            Heap_Free(v2);
            return 1;
        }
        break;
    }

    if (v2->unk_08) {
        ov5_021D47DC(fieldSystem->camera, &v2->unk_04);
    }

    return 0;
}

BOOL ov5_021D5150(FieldTask *param0)
{
    MapObject *v0;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_ov5_021D4E00 *v2 = FieldTask_GetEnv(param0);

    switch (v2->unk_00) {
    case 0: {
        u8 v3;
        u8 v4;

        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        v3 = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        if (v3 == 1) {
            MapObject_SetHidden(v0, 1);
            (v2->unk_00) = 1;
        } else {
            MapObject_SetHidden(v0, 0);
            (v2->unk_00) = 3;
        }

        NewFieldFadeEnvironment(param0, 0, 1, 1, 0x0, 6, 1, HEAP_ID_FIELD2);
    } break;
    case 1:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHidden(v0, 0);
        LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (v2->unk_00)++;
        break;
    case 2:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            MapObject_ClearHeldMovementIfActive(v0);
            (v2->unk_00)++;
        }
        break;
    case 3:
        if (IsScreenFadeDone()) {
            Heap_Free(v2);
            return 1;
        }
        break;
    }

    return 0;
}
