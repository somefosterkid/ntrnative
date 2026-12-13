#include "overlay005/ov5_021F61BC.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04;
    Simple3DRenderObj unk_18;
} UnkStruct_021F61E8;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F61E8 *unk_04;
    PlayerAvatar *playerAvatar;
} UnkStruct_021F6218;

typedef struct {
    int unk_00;
    int unk_04;
    u8 unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    UnkStruct_021F6218 unk_24;
} UnkStruct_021F6264;

void ov5_021F61E8(UnkStruct_021F61E8 *param0);
void ov5_021F620C(UnkStruct_021F61E8 *param0);
static int ov5_021F6414(u8 param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200C10;
extern const VecFx32 Unk_ov5_02200C24[4][2];

void *ov5_021F61BC(FieldEffectManager *param0);

void ov5_021F61D8(void *param0);

void ov5_021F61E8(UnkStruct_021F61E8 *param0);

void ov5_021F620C(UnkStruct_021F61E8 *param0);

void ov5_021F6218(PlayerAvatar *playerAvatar)
{
    int v0 = 0, v1;
    UnkStruct_021F6218 v2;
    FieldEffectManager *v3;
    MapObject *v4;
    VecFx32 v5 = { 0, 0, 0 };

    v4 = PlayerAvatar_GetMapObject(playerAvatar);
    v3 = MapObject_GetFieldEffectManager(v4);

    v2.unk_00 = v3;
    v2.unk_04 = FieldEffectManager_GetRendererContext(v3, 16);
    v2.playerAvatar = playerAvatar;

    v1 = MapObject_CalculateTaskPriority(v4, 2);
    FieldEffectManager_InitAnimManager(v3, &Unk_ov5_02200C10, &v5, v0, &v2, v1);
}

int ov5_021F6264(OverworldAnimManager *param0, void *param1);

void ov5_021F629C(OverworldAnimManager *param0, void *param1);

void ov5_021F62A0(OverworldAnimManager *param0, void *param1);

void ov5_021F636C(OverworldAnimManager *param0, void *param1);

int ov5_021F6414(u8 param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200C10;

extern const VecFx32 Unk_ov5_02200C24[4][2];
