#include "overlay005/ov5_021F1CC8.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04[10];
    Simple3DModel unk_CC[10];
    Simple3DRenderObj unk_194[10];
    Simple3DRenderObj unk_4DC[10];
} UnkStruct_021F1CF8;

typedef struct {
    int unk_00;
    Simple3DModel *unk_04;
    Simple3DRenderObj *unk_08;
} UnkStruct_021F1FB8;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    Simple3DModel *unk_14;
    Simple3DRenderObj *unk_18;
} UnkStruct_021F1FE4;

void ov5_021F1CF8(UnkStruct_021F1CF8 *param0);
void ov5_021F1D80(UnkStruct_021F1CF8 *param0);
Simple3DRenderObj *ov5_021F1DA4(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);
Simple3DModel *ov5_021F1E24(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);
OverworldAnimManager *ov5_021F1ECC(const MapObject *param0, int param1);

extern const u32 Unk_ov5_0220039C[10];
extern const u32 Unk_ov5_02200374[10];
extern const int Unk_ov5_022003C4[4][4];
extern const OverworldAnimManagerFuncs Unk_ov5_02200360;

void *ov5_021F1CC8(FieldEffectManager *param0);

void ov5_021F1CE8(void *param0);

void ov5_021F1CF8(UnkStruct_021F1CF8 *param0);

void ov5_021F1D80(UnkStruct_021F1CF8 *param0);

Simple3DRenderObj *ov5_021F1DA4(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);

Simple3DModel *ov5_021F1E24(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);

OverworldAnimManager *ov5_021F1E8C(const MapObject *param0);

OverworldAnimManager *ov5_021F1E98(const MapObject *param0);

OverworldAnimManager *ov5_021F1EA4(const MapObject *param0);

OverworldAnimManager *ov5_021F1EB0(const MapObject *param0);

OverworldAnimManager *ov5_021F1EBC(const MapObject *param0);

OverworldAnimManager *ov5_021F1EC8(const MapObject *param0);

OverworldAnimManager *ov5_021F1ECC(const MapObject *param0, int param1);

int ov5_021F1FB8(OverworldAnimManager *param0, void *param1);

void ov5_021F1FE0(OverworldAnimManager *param0, void *param1)
{
    return;
}

void ov5_021F1FE4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_021F1FE4 *v0 = param1;

    switch (v0->unk_00) {
    case 0:
        v0->unk_04++;

        if (v0->unk_04 >= 16) {
            v0->unk_00++;
        }
        break;
    case 1:
        v0->unk_0C -= 2;

        if (v0->unk_0C < 0) {
            FieldEffectManager_FinishAnimManager(param0);
            return;
        }
    }
}

void ov5_021F2014(OverworldAnimManager *param0, void *param1);

extern const u32 Unk_ov5_0220039C[10];

extern const u32 Unk_ov5_02200374[10];

extern const int Unk_ov5_022003C4[4][4];

extern const OverworldAnimManagerFuncs Unk_ov5_02200360;
