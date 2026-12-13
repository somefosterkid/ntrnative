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

static BOOL sub_02056B70(FieldTask *taskMan);
static BOOL sub_02056CFC(FieldTask *taskMan);
static BOOL sub_02056DE4(FieldTask *taskMan);
static BOOL sub_02056E20(FieldTask *taskMan);
static BOOL sub_02056EA4(FieldTask *taskMan);
static BOOL sub_02056F1C(FieldTask *taskMan);
static BOOL sub_02056FC0(FieldTask *taskMan);
static BOOL sub_02057008(FieldTask *taskMan);
static BOOL sub_02057050(FieldTask *taskMan);
static BOOL sub_0205711C(FieldTask *taskMan);
static BOOL sub_020571A0(FieldTask *taskMan);
static BOOL sub_02057218(FieldTask *taskMan);
static BOOL sub_020572B8(FieldTask *taskMan);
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

BOOL sub_0205711C(FieldTask *taskMan);

BOOL sub_020571A0(FieldTask *taskMan);

BOOL sub_02057218(FieldTask *taskMan);

BOOL sub_020572B8(FieldTask *taskMan);

void sub_02057300(FieldSystem *fieldSystem)
{
    int v0;
    VecFx32 v1;

    v0 = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);
    PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &v1);

    if (v0 == 3) {
        v1.x -= (FX32_ONE * 16);
    } else {
        v1.x += (FX32_ONE * 16);
    }

    v1.y = sub_0204A708(fieldSystem, v1.y, v1.x, v1.z, NULL);

    PlayerAvatar_SetPosDirFromVec(fieldSystem->playerAvatar, &v1, v0);
    Camera_SetTargetAndUpdatePosition(PlayerAvatar_GetPositionVector(fieldSystem->playerAvatar), fieldSystem->camera);
    Camera_TrackTarget(PlayerAvatar_GetPositionVector(fieldSystem->playerAvatar), fieldSystem->camera);
}

void sub_02057368(FieldSystem *fieldSystem)
{
    int v0, v1, v2;
    VecFx32 v3;
    u8 v4;

    v2 = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);
    PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &v3);

    v0 = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    v1 = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
    v4 = TerrainCollisionManager_GetTileBehavior(fieldSystem, v0, v1);

    if (TileBehavior_IsWarpStairsEast(v4)) {
        v3.x += (FX32_ONE * 16);
        v2 = 2;
    } else if (TileBehavior_IsWarpStairsWest(v4)) {
        v3.x -= (FX32_ONE * 16);
        v2 = 3;
    } else {
        (void)0;
    }

    v3.y = sub_0204A708(fieldSystem, v3.y, v3.x, v3.z, NULL);

    PlayerAvatar_SetPosDirFromVec(fieldSystem->playerAvatar, &v3, v2);
    Camera_SetTargetAndUpdatePosition(PlayerAvatar_GetPositionVector(fieldSystem->playerAvatar), fieldSystem->camera);
    Camera_TrackTarget(PlayerAvatar_GetPositionVector(fieldSystem->playerAvatar), fieldSystem->camera);
}
