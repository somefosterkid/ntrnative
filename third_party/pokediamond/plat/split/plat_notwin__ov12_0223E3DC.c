#include "math.h"
#include "math_util.h"
#include "sprite.h"
#include "sprite_system.h"
#include "../notwin/ov12_0223E448.h"

void ov12_0223E3DC(UnkStruct_ov12_0223E448 *param0, u32 param1, u32 param2)
{
    u32 v0, v1, v2;
    int v3, v4, v5;

    v0 = param1 * 256 / param2;
    v1 = (256 * 10000) / 16;
    v2 = (v0 * 10000) % v1;
    v5 = 180 * v2 / v1;
    v3 = v0;
    v4 = (0x12 * 8);
    v4 -= CalcSineDegrees((u16)v5) * 10 / FX32_ONE;

    ManagedSprite_SetPositionXYWithSubscreenOffset(param0->unk_04, (s16)v3, (s16)v4, (256 * FX32_ONE));
    ManagedSprite_SetDrawFlag(param0->unk_04, 1);
}
