#include "overlay005/ov5_021F5A10.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/ov5_021ECC20.h"

#include "billboard.h"
#include "map_object.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"

#include "res/graphics/field_effects/field_effects.naix"

void include_unk_ov5_02200B98(void);

typedef struct {
    s16 unk_00;
    s16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    FieldEffectManager *unk_08;
} UnkStruct_ov5_021F5A34;

typedef struct {
    int unk_00;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F5A34 *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F5D8C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    VecFx32 unk_18;
    VecFx32 unk_24;
    UnkStruct_ov5_021F5D8C unk_30;
    Billboard *unk_40;
} UnkStruct_ov5_021F5C4C;

void ov5_021F5A34(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5A40(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5A58(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5A64(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5A7C(UnkStruct_ov5_021F5A34 *param0, int param1);
void ov5_021F5A90(UnkStruct_ov5_021F5A34 *param0, int param1);
static void ov5_021F5AB4(UnkStruct_ov5_021F5A34 *param0);
static void ov5_021F5B00(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5B50(UnkStruct_ov5_021F5A34 *param0);
static void ov5_021F5B80(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5BB0(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5BC0(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5BD0(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5BE0(UnkStruct_ov5_021F5A34 *param0);
void ov5_021F5BF0(UnkStruct_ov5_021F5A34 *param0, int param1);
void ov5_021F5C04(UnkStruct_ov5_021F5A34 *param0, int param1);
Billboard *ov5_021F5C18(FieldEffectManager *param0, int param1, VecFx32 *param2, u32 param3);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B98;
extern const OverworldAnimManagerFuncs Unk_ov5_02200B84;
extern const OverworldAnimManagerFuncs Unk_ov5_02200BAC;
extern const BillboardAnim Unk_ov5_02200BC0[];

void *ov5_021F5A10(FieldEffectManager *param0);

void ov5_021F5A24(void *param0);

void ov5_021F5A34(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5A40(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5A58(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5A64(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5A7C(UnkStruct_ov5_021F5A34 *param0, int param1);

void ov5_021F5A90(UnkStruct_ov5_021F5A34 *param0, int param1);

void ov5_021F5AA4(FieldSystem *fieldSystem, BOOL param1);

void ov5_021F5AB4(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5B00(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5B50(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5B80(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5BB0(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5BC0(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5BD0(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5BE0(UnkStruct_ov5_021F5A34 *param0);

void ov5_021F5BF0(UnkStruct_ov5_021F5A34 *param0, int param1);

void ov5_021F5C04(UnkStruct_ov5_021F5A34 *param0, int param1);

Billboard *ov5_021F5C18(FieldEffectManager *param0, int param1, VecFx32 *param2, u32 param3);

int ov5_021F5C4C(OverworldAnimManager *param0);

void ov5_021F5C58(OverworldAnimManager *param0);

int ov5_021F5C70(OverworldAnimManager *param0, void *param1);

void ov5_021F5CD4(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov5_021F5C4C *v1 = param1;

    OverworldAnimManager_GetPosition(param0, &v0);

    switch (v1->unk_00) {
    case 0:
        v1->unk_18.y += v1->unk_24.y;

        if (v1->unk_18.y) {
            v1->unk_24.y -= FX32_ONE * 2;
        } else {
            v1->unk_24.y = 0;
            v1->unk_00++;
        }
        break;
    case 1:
        v1->unk_04++;

        if (v1->unk_04 >= 30) {
            v1->unk_00++;
            v1->unk_04 = 0;
            v1->unk_14 = 1;
        }
        break;
    case 2:
        break;
    }

    OverworldAnimManager_SetPosition(param0, &v0);
}

void ov5_021F5D38(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F5C4C *v0 = param1;

    Billboard_Delete(v0->unk_40);

    ov5_021F5A90(v0->unk_30.unk_08, v0->unk_30.unk_00);
    ov5_021F5C04(v0->unk_30.unk_08, v0->unk_30.unk_00);
}

void ov5_021F5D54(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov5_021F5C4C *v1 = param1;

    if (v1->unk_10 == 1) {
        return;
    }

    OverworldAnimManager_GetPosition(param0, &v0);

    v0.x += v1->unk_18.x;
    v0.y += v1->unk_18.y;
    v0.z += v1->unk_18.z;

    Billboard_SetPos(v1->unk_40, &v0);
}

OverworldAnimManager *ov5_021F5D8C(MapObject *param0, int param1, int param2, int param3);

int ov5_021F5DE4(OverworldAnimManager *param0, void *param1);

void ov5_021F5E58(OverworldAnimManager *param0, void *param1);

int ov5_021F5EE0(OverworldAnimManager *param0, void *param1);

void ov5_021F5F24(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B98;

extern const OverworldAnimManagerFuncs Unk_ov5_02200B84;

extern const OverworldAnimManagerFuncs Unk_ov5_02200BAC;

extern const BillboardAnim Unk_ov5_02200BC0[2];

void include_unk_ov5_02200B98(void);
