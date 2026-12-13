#include "unk_02056B30.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "functypes/funcptr_020EC560.h"
#include "functypes/funcptr_020EC57C.h"
#include "overlay005/fieldmap.h"
#include "overlay005/hblank_system.h"
#include "overlay005/map_name_popup.h"
#include "overlay005/ov5_021D431C.h"
#include "overlay005/struct_ov5_021D432C_decl.h"
#include "overlay005/struct_ov5_021D4E00_decl.h"

#include "camera.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "inlines.h"
#include "location.h"
#include "map_header.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_020655F4.h"

typedef struct {
    int unk_00;
    int unk_04;
    Location unk_08;
    void *unk_1C;
    int unk_20;
} UnkStruct_02056BDC;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    u16 unk_10;
    int unk_14;
    int unk_18;
    enum HeapID heapID;
} UnkStruct_02056B30;

BOOL sub_02056B70(FieldTask *taskMan);
BOOL sub_02056CFC(FieldTask *taskMan);
BOOL sub_02056DE4(FieldTask *taskMan);
BOOL sub_02056E20(FieldTask *taskMan);
BOOL sub_02056EA4(FieldTask *taskMan);
BOOL sub_02056F1C(FieldTask *taskMan);
BOOL sub_02056FC0(FieldTask *taskMan);
BOOL sub_02057008(FieldTask *taskMan);
BOOL sub_02057050(FieldTask *taskMan);
BOOL sub_0205711C(FieldTask *taskMan);
BOOL sub_020571A0(FieldTask *taskMan);
BOOL sub_02057218(FieldTask *taskMan);
BOOL sub_020572B8(FieldTask *taskMan);
void sub_02057300(FieldSystem *fieldSystem);
void sub_02057368(FieldSystem *fieldSystem);

extern const UnkFuncPtr_020EC560 Unk_020EC560[7];

extern const UnkFuncPtr_020EC560 Unk_020EC544[7];

extern const UnkFuncPtr_020EC57C Unk_020EC57C[7];

void sub_02056B30(FieldTask *taskMan, int param1, int param2, int param3, u16 param4, int param5, int param6, enum HeapID heapID);

BOOL sub_02056B70(FieldTask *taskMan);

void sub_02056BDC(FieldSystem *fieldSystem, const int param1, const int param2, const int param3, const int param4, const int param5, const int param6);

void sub_02056C18(FieldSystem *fieldSystem, const int param1, const int param2, const int param3, const int param4, const int param5);

BOOL sub_02056CFC(FieldTask *taskMan);

BOOL sub_02056DE4(FieldTask *taskMan);

BOOL sub_02056E20(FieldTask *taskMan);

BOOL sub_02056EA4(FieldTask *taskMan);

BOOL sub_02056F1C(FieldTask *taskMan);

BOOL sub_02056FC0(FieldTask *taskMan);

BOOL sub_02057008(FieldTask *taskMan);

BOOL sub_02057050(FieldTask *taskMan);

BOOL sub_0205711C(FieldTask *taskMan)
{
    MapObject *mapObj;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_02056BDC *v2 = FieldTask_GetEnv(taskMan);
    UnkStruct_ov5_021D432C *v3;

    switch (v2->unk_04) {
    case 0: {
        u8 v4;
        MapObject *v5 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        v4 = TerrainCollisionManager_GetTileBehavior(fieldSystem, PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar));

        if (TileBehavior_IsDoor(v4)) {
            MapObject_SetHidden(v5, 1);
            v2->unk_04 = 1;
            FieldTask_InitJump(taskMan, sub_02057050, v2);
        } else {
            UnkStruct_ov5_021D4E00 *v6;

            v6 = ov5_021D4E00();
            FieldTask_InitCall(taskMan, ov5_021D5150, v6);
            (v2->unk_04)++;
        }
    } break;
    case 1:
        return 1;
    }

    return 0;
}

BOOL sub_020571A0(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_02056BDC *v1 = FieldTask_GetEnv(taskMan);
    UnkStruct_ov5_021D432C *v2;

    switch (v1->unk_04) {
    case 0:
        v1->unk_1C = ov5_021D431C();
        v2 = (UnkStruct_ov5_021D432C *)v1->unk_1C;
        ov5_021D4334(PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar), v2);
        (v1->unk_04)++;
        break;
    case 1:
        v2 = (UnkStruct_ov5_021D432C *)v1->unk_1C;

        if (ov5_021D4858(fieldSystem, v2, PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar))) {
            ov5_021D432C(v1->unk_1C);
            (v1->unk_04)++;
        }
        break;
    case 2:
        return 1;
    }

    return 0;
}

BOOL sub_02057218(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_02056BDC *v1 = FieldTask_GetEnv(taskMan);
    MapObject *v2;

    switch (v1->unk_04) {
    case 0:

        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
        v2 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (1) {
            int v3;

            v3 = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

            if (v3 == 2) {
                LocalMapObj_SetAnimationCode(v2, MOVEMENT_ACTION_WALK_SLOW_WEST);
            } else if (v3 == 3) {
                LocalMapObj_SetAnimationCode(v2, MOVEMENT_ACTION_WALK_SLOW_EAST);
            } else {
                GF_ASSERT(FALSE);
            }
        } else {
            GF_ASSERT(FALSE);
        }

        (v1->unk_04)++;
        break;
    case 1:
        v2 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(v2) == 1) {
            MapObject_ClearHeldMovementIfActive(v2);
            (v1->unk_04)++;
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            (v1->unk_04)++;
        }
        break;
    case 3:
        return 1;
    }

    return 0;
}

BOOL sub_020572B8(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_02056BDC *v1 = FieldTask_GetEnv(taskMan);
    MapObject *v2 = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (v1->unk_04) {
    case 0: {
        UnkStruct_ov5_021D4E00 *v3;

        v3 = ov5_021D4E00();
        FieldTask_InitCall(taskMan, ov5_021D4E10, v3);
        v1->unk_04++;
    } break;
    case 1:
        return 1;
    }

    return 0;
}

void sub_02057300(FieldSystem *fieldSystem);

void sub_02057368(FieldSystem *fieldSystem);
