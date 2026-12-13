#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "gx_layers.h"
#include "math_util.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    Sprite *unk_04;
    SysTask *unk_08;
} UnkStruct_ov77_021D6ADC;

struct UnkStruct_ov77_021D6734_t {
    int unk_00;
    UnkStruct_ov77_021D6ADC *unk_04;
};

extern const u8 ov63_021DBE28[4];
extern const int ov63_021DBF64[];
extern const u16 ov63_021DBFA0[16];

UnkStruct_ov77_021D6ADC *ov63_021DB2C8(UnkStruct_ov77_021D6ADC *param0, const int param1);
void ov63_021DB424(SysTask *param0, void *param1);
void ov63_021DAD18(UnkStruct_ov63_021DA6E8 *param0, int param1, int param2);
void ov63_021DB398(UnkStruct_ov77_021D6734 *param0, const u8 param1);

void ov63_021DA640(void);
void ov63_021DA6E8(UnkStruct_ov63_021DA6E8 *param0);
void ov63_021DAC24(UnkStruct_ov63_021DA6E8 *param0, int param1, BOOL param2);
void ov63_021DAC38(UnkStruct_ov63_021DA6E8 *param0, int param1, fx32 param2, fx32 param3);
BOOL ov63_021DACC0(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DA6E8(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DAC24(UnkStruct_ov63_021DA6E8 *param0, int param1, BOOL param2);

void ov63_021DAC38(UnkStruct_ov63_021DA6E8 *param0, int param1, fx32 param2, fx32 param3);

BOOL ov63_021DACC0(UnkStruct_ov63_021DA6E8 *param0)
{
    VecFx32 v0 = *Sprite_GetPosition(param0->unk_18C[2]);

    v0.x -= FX32_CONST(14);

    if (v0.x <= FX32_CONST(176)) {
        v0.x = FX32_CONST(176);
        Sprite_SetPosition(param0->unk_18C[2], &v0);
        return TRUE;
    }

    Sprite_SetPosition(param0->unk_18C[2], &v0);
    return FALSE;
}

void ov63_021DAD18(UnkStruct_ov63_021DA6E8 *param0, int param1, int param2)
{
    u32 v0 = NNS_G2dGetImagePaletteLocation(Sprite_GetPaletteProxy(param0->unk_18C[param1]), NNS_G2D_VRAM_TYPE_2DMAIN);

    if (param2 == 0) {
        GX_LoadOBJPltt(ov63_021DBFA0, v0, 32);
    } else {
        GX_LoadOBJPltt(SpriteResource_GetPaletteFade(param0->unk_00.resources[ov63_021DBF64[param1]][1])->pRawData, v0, 32);
    }
}

void ov63_021DB398(UnkStruct_ov77_021D6734 *param0, const u8 param1);
