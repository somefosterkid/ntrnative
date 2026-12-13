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

void DoorAnimation_FindDoorAndLoad(FieldSystem *fieldSystem, const int x, const int z, const u8 tag)
{
    BOOL doorFound;
    MapProp *door;
    TerrainCollisionHitbox hitbox;
    int doorModelID;
    int doorModelIDs[] = {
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

    TerrainCollisionHitbox_Init(x, z, -1, 0, 3, 1, &hitbox);
    doorFound = sub_0204A94C(fieldSystem, doorModelIDs, NELEMS(doorModelIDs), &hitbox, &door, &doorModelID);

    if (doorFound) {
        u8 unused;
        u8 animationCount;
        NNSG3dResTex *texture;

        animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);
        texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, tag, doorModelID, MapProp_GetRenderObj(door), BattleSystem_GetPCBoxes(door), texture, animationCount, 1, FALSE);
    } else {
        GF_ASSERT(FALSE);
    }
}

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
