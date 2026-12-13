#include "overlay005/ov5_021F4E08.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "overworld_anim_manager.h"
#include "easy3d.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    NNSG3dRenderObj unk_04[33];
    void *unk_AD8[33];
    void *unk_B5C[33];
} UnkStruct_ov5_021F4E38;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_0C;
    UnkStruct_ov5_021F4E38 *unk_10;
} UnkStruct_ov5_021F4EAC;

typedef struct {
    NNSG3dRenderObj unk_00;
    int unk_54;
    float currentSize;
    float finalSize;
    int unk_60;
    int unk_64;
    int unk_68;
    UnkStruct_ov5_021F4EAC unk_6C;
} UnkStruct_ov5_021F4F18;

void ov05_021E51EC(FieldEffectManager *fieldEffMan, u32 memberIdx, BOOL allocAtEnd, NNSG3dRenderObj *renderObj, void **model, void **file);
void ov5_LoadFloorTextures(UnkStruct_ov5_021F4E38 *param0);
void ov5_021F4E94(UnkStruct_ov5_021F4E38 *param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200A0C __asm__("dp_overlay005_ov5_021F4E08_Unk_ov5_02200A0C");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200A0C;
#endif

void *ov5_021F4E08(FieldEffectManager *param0);

void ov5_021F4E28(void *param0);

void ov5_LoadFloorTextures(UnkStruct_ov5_021F4E38 *param0)
{
    int i;

    for (i = 0; i < FLOOR_TEXTURE_COUNT - 1; i++) {
        ov05_021E51EC(param0->unk_00, ug_trap_move_up_nsbmd + i, FALSE, &param0->unk_04[i], &param0->unk_AD8[i], &param0->unk_B5C[i]);
    }

    ov05_021E51EC(param0->unk_00, ug_black_circle_nsbmd, FALSE, &param0->unk_04[i], &param0->unk_AD8[i], &param0->unk_B5C[i]);
}

void ov5_021F4E94(UnkStruct_ov5_021F4E38 *param0);

OverworldAnimManager *ov5_DrawFloorTexture(FieldSystem *fieldSystem, int x, int z, int size, int textureIdx);

OverworldAnimManager *ov5_DrawGrowingFloorTexture(FieldSystem *fieldSystem, int x, int z, int finalSize, int textureIdx);

int ov5_021F4F44(OverworldAnimManager *param0, void *param1);

void ov5_021F4F88(OverworldAnimManager *param0, void *param1);

void ov5_021F4F8C(OverworldAnimManager *param0, void *param1);

void ov05_021E54C0(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A0C;
