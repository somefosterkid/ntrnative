#include "overlay005/ov5_021F61BC.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"
#include "easy3d.h"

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
    NNSG3dRenderObj unk_04;
    NNSG3dResMdl *unk_58;
    void *unk_5C;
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
int ov5_021F6414(u8 param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200C10 __asm__("dp_overlay005_ov5_021F61BC_Unk_ov5_02200C10");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200C10;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 Unk_ov5_02200C24[4][2] __asm__("dp_overlay005_ov5_021F61BC_Unk_ov5_02200C24");
#else
extern const VecFx32 Unk_ov5_02200C24[4][2];
#endif

void *ov5_021F61BC(FieldEffectManager *param0);

void ov5_021F61D8(void *param0);

void ov5_021F61E8(UnkStruct_021F61E8 *param0);

void ov5_021F620C(UnkStruct_021F61E8 *param0);

void ov5_021F6218(PlayerAvatar *playerAvatar);

int ov5_021F6264(OverworldAnimManager *param0, void *param1);

void ov5_021F629C(OverworldAnimManager *param0, void *param1);

void ov5_021F62A0(OverworldAnimManager *param0, void *param1);

void ov05_021EDCFC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_021F6264 *v0 = param1;

    if ((v0->unk_00 == 1) || (v0->unk_04 == -1)) {
        return;
    }

    v0->unk_1C++;

    if (v0->unk_1C > 15) {
        v0->unk_1C = 0;
        v0->unk_20 = (v0->unk_20 + 1) % 2;
    }

    {
        VecFx32 v3;
        VecFx32 v4 = { FX32_ONE, FX32_ONE, FX32_ONE };
        MtxFx33 v2 = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };
        const VecFx32 *v6 = &Unk_ov5_02200C24[v0->unk_04][v0->unk_20];

        switch (v0->unk_04) {
        case 0:
            MTX_Rot33Angles(&v2, 0, 180, 0);
            break;
        case 1:
            MTX_Rot33Angles(&v2, 0, 0, 0);
            break;
        case 2:
            MTX_Rot33Angles(&v2, 0, 270, 0);
            break;
        case 3:
            MTX_Rot33Angles(&v2, 0, 90, 0);
            break;
        }

        OverworldAnimManager_GetPosition(param0, &v3);

        v3.x += v6->x;
        v3.y += v6->y;
        v3.z += v6->z;

        Easy3D_DrawRenderObj(&v0->unk_24.unk_04->unk_04, &v3, &v2, &v4);
    }
}

int ov5_021F6414(u8 param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200C10;

extern const VecFx32 Unk_ov5_02200C24[4][2];
