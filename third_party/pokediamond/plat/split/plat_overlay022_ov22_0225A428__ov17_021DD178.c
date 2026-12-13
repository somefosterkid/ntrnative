#include "overlay022/ov22_0225A428.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_02095C60.h"

#include "overlay022/ov22_022597BC.h"
#include "overlay022/struct_ov22_02256BAC.h"
#include "overlay022/struct_ov22_022597BC.h"
#include "overlay022/struct_ov22_022599A0.h"
#include "overlay022/struct_ov22_0225A428.h"
#include "overlay022/struct_ov22_0225A914.h"
#include "overlay022/struct_ov22_0225AB54.h"
#include "overlay022/struct_ov22_0225AD68.h"
#include "overlay022/struct_ov22_0225AE9C.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "message.h"
#include "narc.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task.h"
#include "text.h"
#include "unk_02095AF0.h"

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1);
void ov22_0225A718(BgConfig *param0, const Options *options);
void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7);
void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0);
void ov22_0225A7C0(Window *param0);
s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6);
s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7);
s32 ov22_0225A860(Window *param0, enum NarcID narcID, int param2, int param3, int param4, int param5, TextColor param6, u32 param7);
s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int param2, int param3, int param4, int param5, u32 param6, u32 param7, String **param8);
void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);
void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1);
void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1);
void ov22_0225AB54(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5);
void ov22_0225AC58(UnkStruct_ov22_0225AB54 *param0, SpriteResourceCollection **param1);
void ov22_0225AC8C(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225AD5C(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ACBC(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ACE4(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ADC0(UnkStruct_ov22_0225AB54 *param0, UnkStruct_ov22_0225AE9C *param1);
void ov22_0225AE9C(UnkStruct_ov22_0225AE9C *param0);
BOOL ov22_0225AF34(const UnkStruct_ov22_0225AE9C *param0);
void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9);
void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1);
void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);
void ov22_0225AD68(UnkStruct_ov22_0225AD68 *param0, fx32 param1, fx32 param2, int param3);
BOOL ov22_0225AD78(UnkStruct_ov22_0225AD68 *param0);

void ov22_0225A428(UnkStruct_ov22_0225A428 *param0, UnkStruct_ov22_02256BAC *param1, int param2);

void ov22_0225A560(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A610(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A628(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3);

s32 ov22_0225A660(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3);

void ov22_0225A6A0(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6B8(UnkStruct_ov22_0225A428 *param0, int param1);

int ov22_0225A6C4(const UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6CC(UnkStruct_ov22_0225A428 *param0, int param1);

BOOL ov22_0225A6D4(const UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1);

void ov22_0225A718(BgConfig *param0, const Options *options);

void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7);

void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0);

void ov22_0225A7C0(Window *param0);

s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6);

s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7);

s32 ov22_0225A860(Window *window, enum NarcID narcID, int bankID, int param3, int param4, int param5, TextColor param6, u32 param7);

s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int bankID, int param3, int param4, int param5, u32 param6, u32 param7, String **param8);

void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);

void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1);

void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1);

void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9);

void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1);

void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);

void ov22_0225AB54(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5);

void ov22_0225AC58(UnkStruct_ov22_0225AB54 *param0, SpriteResourceCollection **param1)
{
    if (param0->unk_24) {
        SysTask_Done(param0->unk_24);
    }

    if (param0->unk_28) {
        SysTask_Done(param0->unk_28);
    }

    ov22_0225AAC0(param0->unk_00, param1);
    ov22_0225A7C0(param0->unk_18);

    memset(param0, 0, sizeof(UnkStruct_ov22_0225AB54));
}

void ov22_0225AC8C(UnkStruct_ov22_0225AB54 *param0)
{
    u32 v0;

    ov22_0225AD5C(param0);
    v0 = param0->unk_20 / 30;
    sub_02095C60(param0->unk_2C, v0);

    ov22_0225ACBC(param0);
    ov22_0225ACE4(param0);
    ov22_0225AE9C(&param0->unk_30);
}

void ov22_0225ACBC(UnkStruct_ov22_0225AB54 *param0)
{
    if (param0->unk_1C != param0->unk_2C->unk_00.unk_00) {
        param0->unk_1C = param0->unk_2C->unk_00.unk_00;

        if (param0->unk_1C <= 10) {
            ov22_0225ADC0(param0, &param0->unk_30);
            Sound_PlayEffect(SEQ_SE_DP_HYUN2_sseq);
        }
    }
}

void ov22_0225ACE4(UnkStruct_ov22_0225AB54 *param0)
{
    int v0;
    int v1;
    int v2 = param0->unk_1C;
    int v3 = 1;

    for (v0 = 1; v0 < 2; v0++) {
        v3 *= 10;
    }

    for (v0 = 0; v0 < 2; v0++) {
        v1 = v2 / v3;

        GF_ASSERT(v1 <= 10);
        Sprite_SetAnim(param0->unk_10[v0], 0 + v1);

        v2 -= v1 * v3;
        v3 /= 10;

        if (param0->unk_90 == 0) {
            if (param0->unk_1C <= 10) {
                Sprite_SetExplicitPaletteWithOffset(param0->unk_10[v0], 1);

                if (v0 == 2 - 1) {
                    param0->unk_90 = 1;
                }
            }
        }
    }
}

void ov22_0225AD5C(UnkStruct_ov22_0225AB54 *param0)
{
    if ((param0->unk_20 - 1) >= 0) {
        param0->unk_20--;
    }
}

void ov22_0225AD68(UnkStruct_ov22_0225AD68 *param0, fx32 param1, fx32 param2, int param3)
{
    param0->unk_00 = param1;
    param0->unk_04 = param1;
    param0->unk_08 = param2 - param1;
    param0->unk_10 = param3;
    param0->unk_0C = 0;
}

BOOL ov22_0225AD78(UnkStruct_ov22_0225AD68 *param0)
{
    fx32 v0;

    v0 = FX_Mul(param0->unk_08, param0->unk_0C << FX32_SHIFT);
    v0 = FX_Div(v0, param0->unk_10 << FX32_SHIFT);

    param0->unk_00 = v0 + param0->unk_04;

    if ((param0->unk_0C + 1) <= param0->unk_10) {
        param0->unk_0C++;
        return 0;
    }

    param0->unk_0C = param0->unk_10;

    return 1;
}

void ov22_0225ADC0(UnkStruct_ov22_0225AB54 *param0, UnkStruct_ov22_0225AE9C *param1)
{
    int v0;
    fx32 v1;
    fx32 v2, v3;
    VecFx32 v4;
    int v5;

    v4.y = 58 * FX32_ONE;
    v4.y += (512 * FX32_ONE);

    for (v0 = 0; v0 < 2; v0++) {
        param1->unk_04[v0] = param0->unk_10[v0];
        Sprite_SetAffineOverwriteMode(param1->unk_04[v0], 2);
        v4.x = 103 + (v0 * 24);
        v4.x *= FX32_ONE;
        param1->unk_0C[v0] = v4;
    }

    v5 = 10 - param0->unk_1C;

    if (v5 > 0) {
        v1 = (FX32_CONST(1.0f)) + FX_Mul(v5 << FX32_SHIFT, (FX32_CONST(0.150f)));
    } else {
        v1 = (FX32_CONST(1.0f));
    }

    ov22_0225AD68(&param1->unk_24, v1, (FX32_CONST(1.0f)), 16);

    v2 = FX_Mul((FX32_CONST(24)), v1);
    v3 = FX_Mul((FX32_CONST(24)), v1);
    v2 = v2 - (FX32_CONST(24));
    v3 = v3 - (FX32_CONST(24));

    ov22_0225AD68(&param1->unk_38, v2, 0, 16);
    ov22_0225AD68(&param1->unk_4C, v3, 0, 16);

    param1->unk_00 = 1;
}

void ov22_0225AE9C(UnkStruct_ov22_0225AE9C *param0)
{
    VecFx32 v0;
    VecFx32 v1;
    BOOL v2;

    if (param0->unk_00 == 0) {
        return;
    }

    v2 = ov22_0225AD78(&param0->unk_24);

    ov22_0225AD78(&param0->unk_38);
    ov22_0225AD78(&param0->unk_4C);

    v0.x = param0->unk_24.unk_00;
    v0.y = param0->unk_24.unk_00;
    v0.z = param0->unk_24.unk_00;

    Sprite_SetAffineScale(param0->unk_04[0], &v0);
    Sprite_SetAffineScale(param0->unk_04[1], &v0);

    v1 = param0->unk_0C[0];
    v1.x -= param0->unk_38.unk_00;
    v1.y -= param0->unk_4C.unk_00;

    Sprite_SetPosition(param0->unk_04[0], &v1);

    v1 = param0->unk_0C[1];
    v1.y -= param0->unk_4C.unk_00;

    Sprite_SetPosition(param0->unk_04[1], &v1);

    if (v2) {
        param0->unk_00 = 0;
    }
}

BOOL ov22_0225AF34(const UnkStruct_ov22_0225AE9C *param0)
{
    if (param0->unk_00 == 1) {
        return 0;
    }

    return 1;
}
