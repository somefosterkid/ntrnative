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

BOOL ov5_021D433C(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1)
{
    MapObject *v0;

    switch (param1->unk_00) {
    case 0: {
        BOOL v1;
        MapProp *v2;
        TerrainCollisionHitbox v3;
        int v4;
        int v5[] = {
            door01_nsbmd,
            brown_wooden_door_nsbmd,
            green_wooden_door_nsbmd,
            iron_door_nsbmd,
            jubilife_city_building_door_nsbmd,
            pokecenter_door_nsbmd,
            pokecenter_inside_door_nsbmd,
            gts_inside_door_nsbmd,
            hearthome_gym_inside_door_nsbmd,
            blue_door_nsbmd,
            iron_door_2_nsbmd,
            yellow_wooden_door_nsbmd,
            blue_wooden_door_nsbmd,
            mansion_door_nsbmd,
            veilstone_dpt_store_door_nsbmd,
            gym_door_nsbmd,
            card_door_nsbmd,
            pokecenter_inside_counter_door_nsbmd,
            hotel_grand_lake_door_nsbmd,
            elevator_door_nsbmd
        };

        param1->unk_20 = 0;
        param1->unk_1D = 0;

        TerrainCollisionHitbox_Init(param1->unk_14, param1->unk_18, -1, -1, 3, 1, &v3);

        param1->unk_1C = 1;

        v1 = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, v5, NELEMS(v5), &v3, &v2, &v4);

        if (v1) {
            u8 v6;
            u8 v7;
            NNSG3dResTex *v8;

            v7 = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, v4);
            param1->unk_1E = v7;
            v8 = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 1, v4, MapProp_GetRenderObj(v2), MapProp_GetModel(v2), v8, v7, 1, 0);
        } else {
            GF_ASSERT(FALSE);
            return 1;
        }
        (param1->unk_00)++;
    } break;
    case 1: {
        int v9;
        int v10;
        int v11;

        v9 = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, 1);

        if (v9 != 75) {
            Camera_ReleaseTarget(fieldSystem->camera);
            param1->unk_20 = 1;
        }

        if (DoorAnimation_GetSoundEffectType(v9)) {
            v10 = SEQ_SE_DP_DOOR10_sseq;
        } else {
            v10 = SEQ_SE_DP_DOOR_OPEN_sseq;
        }

        if (param1->unk_1E == 2) {
            v11 = 0;
        } else if (param1->unk_1E == 4) {
            v11 = 0;
        } else {
            GF_ASSERT(FALSE);
            v11 = 0;
        }

        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, 1, v11, v10);
    }
        (param1->unk_00)++;
        break;
    case 2: {
        BOOL v12;

        v12 = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, 1);

        if (v12) {
            (param1->unk_00)++;
        }
    } break;
    case 3:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_WALK_NORMAL_NORTH);
        (param1->unk_00)++;
        break;
    case 4:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            sub_020656AC(v0);
            MapObject_SetHidden(v0, 1);
            {
                int v13;
                int v14;
                int v15;

                v13 = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, 1);

                if (DoorAnimation_GetSoundEffectType(v13)) {
                    v14 = 0;
                } else {
                    v14 = SEQ_SE_DP_DOOR_CLOSE2_sseq;
                }

                if (param1->unk_1E == 2) {
                    v15 = 1;
                } else if (param1->unk_1E == 4) {
                    v15 = 1;
                } else {
                    GF_ASSERT(FALSE);
                    v15 = 1;
                }

                MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, 1, v15, v14);
            }
            (param1->unk_00)++;
        }
        break;
    case 5: {
        BOOL v16;

        v16 = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, 1);

        if (v16) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 1);
            return 1;
        }
    } break;
    }

    if (param1->unk_20) {
        ov5_021D4798(fieldSystem->camera, &param1->unk_1D);
    }

    return 0;
}


BOOL ov5_021D453C(FieldSystem *fieldSystem, UnkStruct_ov5_021D432C *param1)
{
    MapObject *v0;

    switch (param1->unk_00) {
    case 0: {
        BOOL v1;
        MapProp *v2;
        TerrainCollisionHitbox v3;
        int v4;
        int v5[] = {
            door01_nsbmd,
            brown_wooden_door_nsbmd,
            green_wooden_door_nsbmd,
            iron_door_nsbmd,
            jubilife_city_building_door_nsbmd,
            pokecenter_door_nsbmd,
            pokecenter_inside_door_nsbmd,
            gts_inside_door_nsbmd,
            hearthome_gym_inside_door_nsbmd,
            blue_door_nsbmd,
            iron_door_2_nsbmd,
            yellow_wooden_door_nsbmd,
            blue_wooden_door_nsbmd,
            mansion_door_nsbmd,
            veilstone_dpt_store_door_nsbmd,
            gym_door_nsbmd,
            card_door_nsbmd,
            pokecenter_inside_counter_door_nsbmd,
            hotel_grand_lake_door_nsbmd,
            elevator_door_nsbmd
        };

        param1->unk_20 = 0;
        param1->unk_1D = 0;
        TerrainCollisionHitbox_Init(param1->unk_14, param1->unk_18, -1, 0, 3, 1, &v3);
        param1->unk_1C = 1;

        v1 = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, v5, NELEMS(v5), &v3, &v2, &v4);

        if (v1) {
            u8 v6;
            u8 v7;
            NNSG3dResTex *v8;

            v7 = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, v4);
            param1->unk_1E = v7;
            v8 = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 1, v4, MapProp_GetRenderObj(v2), MapProp_GetModel(v2), v8, v7, 1, 0);
        } else {
            GF_ASSERT(FALSE);

            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
            (param1->unk_00) = 6;
            return 0;
        }

        param1->unk_24 = Camera_GetFOV(fieldSystem->camera);

        if (v4 != 75) {
            Camera_AdjustFOV(-96, fieldSystem->camera);
        }

        (param1->unk_00)++;
    } break;
    case 1:
        sub_02056B30(fieldSystem->task, 0, 9, 1, 0x0, 6, 1, HEAP_ID_FIELD2);
        {
            int v9;
            int v10;
            int v11;

            v9 = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, 1);

            if (v9 != 75) {
                param1->unk_20 = 1;
            }

            if (DoorAnimation_GetSoundEffectType(v9)) {
                v10 = SEQ_SE_DP_DOOR10_sseq;
            } else {
                v10 = SEQ_SE_DP_DOOR_OPEN_sseq;
            }

            if (param1->unk_1E == 2) {
                v11 = 0;
            } else if (param1->unk_1E == 4) {
                v11 = 2;
            } else {
                GF_ASSERT(FALSE);
                v11 = 0;
            }

            MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, 1, v11, v10);
        }

        (param1->unk_00)++;
        break;
    case 2: {
        BOOL v12;

        v12 = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, 1);

        if (v12) {
            v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
            MapObject_SetHidden(v0, 0);
            (param1->unk_00)++;
        }
    } break;
    case 3:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        LocalMapObj_SetAnimationCode(v0, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (param1->unk_00)++;
        break;
    case 4:
        v0 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v0) == 1) {
            sub_020656AC(v0);

            {
                int v13;
                int v14;
                int v15;

                v13 = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, 1);

                if (DoorAnimation_GetSoundEffectType(v13)) {
                    v14 = 0;
                } else {
                    v14 = 1543;
                }

                if (param1->unk_1E == 2) {
                    v15 = 1;
                } else if (param1->unk_1E == 4) {
                    v15 = 3;
                } else {
                    GF_ASSERT(FALSE);
                    v15 = 1;
                }

                MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, 1, v15, v14);
            }
            (param1->unk_00)++;
        }
        break;
    case 5: {
        BOOL v16;

        v16 = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, 1);

        if (v16 && IsScreenFadeDone() && (param1->unk_24 == Camera_GetFOV(fieldSystem->camera))) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, 1);
            return 1;
        }
    } break;
    case 6:
        if (IsScreenFadeDone()) {
            return 1;
        }
        break;
    }

    if (param1->unk_20) {
        ov5_021D47DC(fieldSystem->camera, &param1->unk_1D);
    }

    return 0;
}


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

BOOL ov5_021D4E10(FieldTask *param0);

BOOL ov5_021D4F14(FieldTask *param0);

BOOL ov5_021D4FA0(FieldTask *param0);

BOOL ov5_021D5020(FieldTask *param0);

BOOL ov5_021D5150(FieldTask *param0);
