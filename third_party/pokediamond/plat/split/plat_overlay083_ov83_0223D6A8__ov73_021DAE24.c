#include "overlay083/ov83_0223D6A8.h"

#include <nitro.h>
#include <string.h>

#include "overlay083/ov83_0223D4CC.h"
#include "overlay083/struct_ov83_0223D4CC_decl.h"
#include "overlay083/struct_ov83_0223D784.h"
#include "overlay083/struct_ov83_0223D95C.h"
#include "overlay083/struct_ov83_0223D9EC.h"
#include "overlay083/struct_ov83_0223DA94.h"
#include "overlay083/struct_ov83_0223DB30.h"
#include "overlay083/struct_ov83_0223DB4C.h"
#include "overlay083/struct_ov83_0223DEA0.h"
#include "overlay083/struct_ov83_0223E138.h"
#include "overlay083/struct_ov83_0223E244.h"
#include "overlay083/struct_ov83_0223E340.h"
#include "overlay083/struct_ov83_0223E5C0.h"
#include "overlay083/struct_ov83_0223E824.h"
#include "overlay083/struct_ov83_0223ED3C.h"
#include "overlay083/struct_ov83_0223F054.h"
#include "overlay083/struct_ov83_0223F29C.h"
#include "overlay083/struct_ov83_0223F410.h"
#include "overlay083/struct_ov83_0223F4AC.h"
#include "overlay083/struct_ov83_0223F670.h"
#include "overlay083/struct_ov83_0223F770.h"
#include "overlay083/struct_ov83_0223F7A4.h"
#include "overlay083/struct_ov83_0223FCE8.h"
#include "overlay083/struct_ov83_0223FE50.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "int_distance.h"
#include "math_util.h"
#include "narc.h"
#include "poffin_sprite.h"
#include "render_window.h"
#include "software_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "yes_no_touch_menu.h"

typedef struct {
    fx32 unk_00;
    fx32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    u8 unk_10;
    u8 unk_11;
} UnkStruct_ov83_02240460;

typedef struct {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
} UnkStruct_ov83_022404B0;

void ov83_0223E09C(UnkStruct_ov83_0223E138 *param0, u32 heapID);
void ov83_0223E138(UnkStruct_ov83_0223E138 *param0);
void ov83_0223E15C(UnkStruct_ov83_0223E138 *param0, u32 param1, NARC *param2);
void ov83_0223E208(UnkStruct_ov83_0223E138 *param0);
void ov83_0223E21C(Window *param0, String *param1, int param2, int param3);
void ov83_0223E77C(UnkStruct_ov83_0223E824 *param0, u32 heapID);
void ov83_0223E824(UnkStruct_ov83_0223E824 *param0);
void ov83_0223E844(UnkStruct_ov83_0223E824 *param0, u32 heapID, NARC *param2);
UnkStruct_ov83_0223F054 *ov83_0223EFF4(UnkStruct_ov83_0223ED3C *param0);
UnkStruct_ov83_0223F054 *ov83_0223F018(UnkStruct_ov83_0223ED3C *param0);
void ov83_0223F054(UnkStruct_ov83_0223F054 *param0);
void ov83_0223F074(UnkStruct_ov83_0223F054 *param0);
void ov83_0223F0F4(UnkStruct_ov83_0223F054 *param0, UnkStruct_ov83_0223FE50 *param1);
void ov83_0223F1C0(UnkStruct_ov83_0223F054 *param0, int param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, fx32 param7, fx32 param8, fx32 param9, fx32 param10, BOOL param11, int param12, UnkStruct_ov83_0223D95C *param13, int param14, UnkStruct_ov83_0223D784 *param15, u32 param16, BOOL param17, u8 param18);
void ov83_0223F268(UnkStruct_ov83_0223F054 *param0);
void ov83_0223F410(UnkStruct_ov83_0223F410 *param0);
void ov83_0223F420(UnkStruct_ov83_0223F410 *param0);
void ov83_0223F44C(UnkStruct_ov83_0223F410 *param0);
void ov83_0223F458(UnkStruct_ov83_0223F410 *param0);
UnkStruct_ov83_0223F670 *ov83_0223F650(UnkStruct_ov83_0223F4AC *param0);
void ov83_0223F670(UnkStruct_ov83_0223F670 *param0);
void ov83_0223F6B4(UnkStruct_ov83_0223F670 *param0);
void ov83_0223F6CC(UnkStruct_ov83_0223F670 *param0, int param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, fx32 param7);

int ov83_0223D6A8(int param0, const String *param1, int param2);

SoftwareSpriteChars *ov83_0223D6BC(SoftwareSpriteManager *param0, u32 param1, u32 param2, NARC *param3);

SoftwareSpritePalette *ov83_0223D6EC(SoftwareSpriteManager *param0, u32 param1, u32 param2, NARC *param3);

SoftwareSprite *ov83_0223D720(SoftwareSpriteManager *param0, SoftwareSpriteChars *param1, SoftwareSpritePalette *param2, int param3, int param4, int param5);

void ov83_0223D754(UnkStruct_ov83_0223D784 *param0, int param1, int param2, enum HeapID heapID);

void ov83_0223D784(UnkStruct_ov83_0223D784 *param0);

void ov83_0223D7A8(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1, enum NarcID param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8, u32 param9);

void ov83_0223D894(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1, enum NarcID param2, SpriteResource *param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8);

void ov83_0223D95C(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1);

Sprite *ov83_0223D9A8(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1, fx32 param2, fx32 param3, fx32 param4, int param5, int param6);

void ov83_0223D9DC(UnkStruct_ov83_0223D9EC *param0, fx32 param1, fx32 param2, int param3);

BOOL ov83_0223D9EC(UnkStruct_ov83_0223D9EC *param0);

void ov83_0223DA34(UnkStruct_ov83_0223DA94 *param0, fx32 param1, fx32 param2, fx32 param3, int param4);

BOOL ov83_0223DA94(UnkStruct_ov83_0223DA94 *param0);

VecFx32 ov83_0223DAFC(fx32 param0, fx32 param1, fx32 param2);

extern const UnkStruct_ov83_02240460 Unk_ov83_02240460[4];

void ov83_0223DB18(UnkStruct_ov83_0223DB30 *param0, int param1);

void ov83_0223DB30(UnkStruct_ov83_0223DB30 *param0);

void ov83_0223DB4C(UnkStruct_ov83_0223DB30 *param0, UnkStruct_ov83_0223DB4C *param1, UnkStruct_ov83_0223D784 *param2, UnkStruct_ov83_0223D95C *param3, u32 heapID);

void ov83_0223DC1C(UnkStruct_ov83_0223DB30 *param0, UnkStruct_ov83_0223D784 *param1);

void ov83_0223DC68(UnkStruct_ov83_0223DB30 *param0);

u32 ov83_0223DD30(UnkStruct_ov83_0223DB30 *param0);

void ov83_0223DEA0(UnkStruct_ov83_0223E138 *param0, int param1, UnkStruct_ov83_0223DEA0 *param2, UnkStruct_ov83_0223FE50 *param3, int param4, u32 param5);

void ov83_0223DEC4(UnkStruct_ov83_0223E138 *param0);

void ov83_0223DEE0(UnkStruct_ov83_0223E138 *param0, BgConfig *param1, u32 heapID, NARC *param3);

void ov83_0223DF10(UnkStruct_ov83_0223E138 *param0);

void ov83_0223DF30(UnkStruct_ov83_0223E138 *param0, int param1);

void ov83_0223DF70(UnkStruct_ov83_0223E138 *param0);

void ov83_0223DF84(UnkStruct_ov83_0223E138 *param0);

void ov83_0223DFAC(UnkStruct_ov83_0223E138 *param0);

void ov83_0223E09C(UnkStruct_ov83_0223E138 *param0, u32 heapID);

void ov83_0223E138(UnkStruct_ov83_0223E138 *param0);

void ov83_0223E15C(UnkStruct_ov83_0223E138 *param0, u32 heapID, NARC *param2);

void ov83_0223E208(UnkStruct_ov83_0223E138 *param0);

void ov83_0223E21C(Window *param0, String *param1, int param2, int param3);

void ov83_0223E244(UnkStruct_ov83_0223E244 *param0);

void ov83_0223E260(UnkStruct_ov83_0223E244 *param0);

void ov83_0223E28C(UnkStruct_ov83_0223E244 *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, u32 param3, u32 param4, u32 param5);

void ov83_0223E2C8(UnkStruct_ov83_0223E244 *param0);

void ov83_0223E2E4(UnkStruct_ov83_0223E244 *param0);

void ov83_0223E2FC(UnkStruct_ov83_0223E244 *param0);

BOOL ov83_0223E32C(UnkStruct_ov83_0223E244 *param0);

extern const u8 Unk_ov83_02240414[3];

extern const fx32 Unk_ov83_02240448[3];

extern const fx32 Unk_ov83_02240454[3];

void ov83_0223E340(UnkStruct_ov83_0223E340 *param0);

void ov83_0223E34C(UnkStruct_ov83_0223E340 *param0);

void ov83_0223E368(UnkStruct_ov83_0223E340 *param0, SoftwareSpriteManager *param1, u32 param2, NARC *param3);

void ov83_0223E438(UnkStruct_ov83_0223E340 *param0);

void ov83_0223E484(UnkStruct_ov83_0223E340 *param0, u32 param1, BOOL param2);

void ov83_0223E4A4(UnkStruct_ov83_0223E340 *param0, u16 param1);

void ov83_0223E4C0(UnkStruct_ov83_0223E340 *param0, fx32 param1);

void ov83_0223E4E0(UnkStruct_ov83_0223E340 *param0, u32 param1, u32 param2);

void ov83_0223E500(UnkStruct_ov83_0223E340 *param0);

void ov83_0223E51C(UnkStruct_ov83_0223E340 *param0, int param1);

void ov83_0223E5A4(UnkStruct_ov83_0223E5C0 *param0, const UnkStruct_ov83_0223FE50 *param1, u32 param2, UnkStruct_ov83_0223D4CC *param3);

void ov83_0223E5C0(UnkStruct_ov83_0223E5C0 *param0);

void ov83_0223E5DC(UnkStruct_ov83_0223E5C0 *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, u32 param3);

void ov83_0223E63C(UnkStruct_ov83_0223E5C0 *param0);

void ov83_0223E658(UnkStruct_ov83_0223E5C0 *param0);

void ov83_0223E69C(UnkStruct_ov83_0223E5C0 *param0, BOOL param1);

void ov83_0223E6D4(UnkStruct_ov83_0223E824 *param0, int param1, UnkStruct_ov83_0223DEA0 *param2, UnkStruct_ov83_0223FE50 *param3, int param4, u32 param5);

void ov83_0223E6F8(UnkStruct_ov83_0223E824 *param0);

void ov83_0223E720(UnkStruct_ov83_0223E824 *param0, BgConfig *param1, u32 heapID, NARC *param3);

void ov83_0223E760(UnkStruct_ov83_0223E824 *param0);

void ov83_0223E77C(UnkStruct_ov83_0223E824 *param0, u32 heapID);

void ov83_0223E824(UnkStruct_ov83_0223E824 *param0);

void ov83_0223E844(UnkStruct_ov83_0223E824 *param0, u32 heapID, NARC *param2);

void ov83_0223E8DC(SysTask *param0, void *param1);

void ov83_0223E908(UnkStruct_ov83_0223E824 *param0, u32 param1);

BOOL ov83_0223E984(const UnkStruct_ov83_0223E824 *param0);

void ov83_0223E994(UnkStruct_ov83_0223E824 *param0);

void ov83_0223E9BC(UnkStruct_ov83_0223E824 *param0);

void ov83_0223E9D0(UnkStruct_ov83_0223E824 *param0);

void ov83_0223E9E4(UnkStruct_ov83_0223E824 *param0);

void ov83_0223EA6C(UnkStruct_ov83_0223E824 *param0);

void ov83_0223EBD8(UnkStruct_ov83_0223E824 *param0);

void ov83_0223EC4C(UnkStruct_ov83_0223E824 *param0, u32 param1);

void ov83_0223EC70(UnkStruct_ov83_0223E824 *param0);

void ov83_0223EC8C(UnkStruct_ov83_0223E824 *param0, u32 param1);

extern const UnkStruct_ov83_022404B0 Unk_ov83_022404B0[8];

void ov83_0223ED3C(UnkStruct_ov83_0223ED3C *param0);

void ov83_0223ED4C(UnkStruct_ov83_0223ED3C *param0);

void ov83_0223ED6C(UnkStruct_ov83_0223ED3C *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, u32 param3);

void ov83_0223ED78(UnkStruct_ov83_0223ED3C *param0);

void ov83_0223EDA4(UnkStruct_ov83_0223ED3C *param0, UnkStruct_ov83_0223FE50 *param1);

void ov83_0223EDDC(UnkStruct_ov83_0223ED3C *param0, int param1, int param2);

void ov83_0223EFCC(UnkStruct_ov83_0223ED3C *param0);

UnkStruct_ov83_0223F054 *ov83_0223EFF4(UnkStruct_ov83_0223ED3C *param0);

UnkStruct_ov83_0223F054 *ov83_0223F018(UnkStruct_ov83_0223ED3C *param0);

void ov83_0223F054(UnkStruct_ov83_0223F054 *param0);

void ov83_0223F074(UnkStruct_ov83_0223F054 *param0);

void ov83_0223F0F4(UnkStruct_ov83_0223F054 *param0, UnkStruct_ov83_0223FE50 *param1);

void ov83_0223F1C0(UnkStruct_ov83_0223F054 *param0, int param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, fx32 param7, fx32 param8, fx32 param9, fx32 param10, BOOL param11, int param12, UnkStruct_ov83_0223D95C *param13, int param14, UnkStruct_ov83_0223D784 *param15, u32 param16, BOOL param17, u8 param18);

void ov83_0223F268(UnkStruct_ov83_0223F054 *param0);

void ov83_0223F29C(UnkStruct_ov83_0223F29C *param0);

void ov83_0223F2A8(UnkStruct_ov83_0223F29C *param0);

void ov83_0223F2C4(UnkStruct_ov83_0223F29C *param0, UnkStruct_ov83_0223D784 *param1, u32 param2, NARC *param3);

void ov83_0223F348(UnkStruct_ov83_0223F29C *param0)
{
    int v0;

    GF_ASSERT(param0->unk_7C == 1);

    for (v0 = 0; v0 < 4; v0++) {
        Sprite_Delete(param0->unk_3C[v0].unk_00);
    }

    ov83_0223D95C(param0->unk_00, &param0->unk_04);

    param0->unk_7C = 0;
}

void ov83_0223F378(UnkStruct_ov83_0223F29C *param0)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if ((v0 == 2) || (v0 == 0)) {
            ov83_0223F420(&param0->unk_3C[v0]);
        } else {
            ov83_0223F458(&param0->unk_3C[v0]);
        }
    }
}

void ov83_0223F3A0(UnkStruct_ov83_0223F29C *param0, int param1)
{
    GF_ASSERT(param1 < 4);

    if ((param1 == 2) || (param1 == 0)) {
        ov83_0223F410(&param0->unk_3C[param1]);
    } else {
        ov83_0223F44C(&param0->unk_3C[param1]);
    }
}

void ov83_0223F3D0(UnkStruct_ov83_0223F29C *param0, int param1)
{
    GF_ASSERT(param1 < 4);

    param0->unk_3C[param1].unk_0C = 0;

    Sprite_SetDrawFlag(param0->unk_3C[param1].unk_00, FALSE);
}

BOOL ov83_0223F3F0(const UnkStruct_ov83_0223F29C *param0, int param1)
{
    GF_ASSERT(param1 < 4);

    if (param0->unk_3C[param1].unk_0C == 0) {
        return 1;
    }

    return 0;
}

void ov83_0223F410(UnkStruct_ov83_0223F410 *param0)
{
    param0->unk_04 = 0;
    param0->unk_08 = 3;
    param0->unk_0C = 1;
}

void ov83_0223F420(UnkStruct_ov83_0223F410 *param0)
{
    if (param0->unk_0C == 0) {
        return;
    }

    ov83_0223F458(param0);

    if (param0->unk_04 == 0) {
        param0->unk_08--;

        if (param0->unk_08 <= 0) {
            param0->unk_0C = 0;

            Sprite_SetDrawFlag(param0->unk_00, FALSE);
        }
    }
}

void ov83_0223F44C(UnkStruct_ov83_0223F410 *param0)
{
    param0->unk_04 = 0;
    param0->unk_0C = 1;
}

void ov83_0223F458(UnkStruct_ov83_0223F410 *param0)
{
    if (param0->unk_0C == 0) {
        return;
    }

    if (param0->unk_04 == 0) {
        Sprite_SetDrawFlag(param0->unk_00, TRUE);
    } else if (param0->unk_04 == 8) {
        Sprite_SetDrawFlag(param0->unk_00, FALSE);
    } else if (param0->unk_04 == (8 * 2)) {
        param0->unk_04 = 0;
        return;
    }

    param0->unk_04++;
}

void ov83_0223F494(UnkStruct_ov83_0223F4AC *param0, int param1)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223F4AC));
    param0->unk_04 = param1;
}

void ov83_0223F4AC(UnkStruct_ov83_0223F4AC *param0)
{
    GF_ASSERT(param0->unk_00 == 0);
    memset(param0, 0, sizeof(UnkStruct_ov83_0223F4AC));
}

void ov83_0223F4CC(UnkStruct_ov83_0223F4AC *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, u32 param3)
{
    int v0;

    for (v0 = 0; v0 < 32; v0++) {
        param0->unk_0C[v0].unk_44 = ov83_0223D9A8(param1, &param2[1], 0, 0, 0, 5, param3);
        Sprite_SetDrawFlag(param0->unk_0C[v0].unk_44, FALSE);
    }

    param0->unk_00 = 1;
}

void ov83_0223F510(UnkStruct_ov83_0223F4AC *param0)
{
    int v0;

    for (v0 = 0; v0 < 32; v0++) {
        Sprite_Delete(param0->unk_0C[v0].unk_44);
    }

    param0->unk_00 = 0;
}

void ov83_0223F52C(UnkStruct_ov83_0223F4AC *param0)
{
    int v0;

    for (v0 = 0; v0 < 32; v0++) {
        ov83_0223F670(&param0->unk_0C[v0]);
    }
}

void ov83_0223F544(UnkStruct_ov83_0223F4AC *param0, int param1, int param2)
{
    UnkStruct_ov83_0223F670 *v0;
    u32 v1;
    fx32 v2, v3;
    fx32 v4, v5;
    int v6;

    v1 = FX_Atan2Idx(param1 - 128, param2 - 96);
    v2 = FX_Mul(FX_CosIdx(v1), FX32_CONST(16));
    v3 = FX_Mul(FX_SinIdx(v1), FX32_CONST(16));
    v4 = FX_Mul(FX_CosIdx(v1), FX32_CONST(1));
    v5 = FX_Mul(FX_SinIdx(v1), FX32_CONST(1));
    v0 = ov83_0223F650(param0);

    if (v0) {
        ov83_0223F6CC(v0, param0->unk_08, param1 * FX32_ONE, param2 * FX32_ONE, (128 * FX32_ONE) + v2, (96 * FX32_ONE) + v3, v4, v5);
    }

    v0 = ov83_0223F650(param0);

    if (v0) {
        ov83_0223F6CC(v0, param0->unk_08, param1 * FX32_ONE, param2 * FX32_ONE, (128 * FX32_ONE) - v2, (96 * FX32_ONE) - v3, -v4, -v5);
    }

    param0->unk_08 = (param0->unk_08 + 1) % param0->unk_04;
}

UnkStruct_ov83_0223F670 *ov83_0223F650(UnkStruct_ov83_0223F4AC *param0)
{
    int v0;

    for (v0 = 0; v0 < 32; v0++) {
        if (param0->unk_0C[v0].unk_00 == 0) {
            return &param0->unk_0C[v0];
        }
    }

    return NULL;
}

void ov83_0223F670(UnkStruct_ov83_0223F670 *param0)
{
    BOOL v0;

    if (param0->unk_00 == 0) {
        return;
    }

    if (param0->unk_04 == 0) {
        param0->unk_04 = ov83_0223DA94(&param0->unk_14);
        ov83_0223DA94(&param0->unk_2C);
        param0->unk_08.x = param0->unk_14.unk_00;
        param0->unk_08.y = param0->unk_2C.unk_00;
        Sprite_SetPosition(param0->unk_44, &param0->unk_08);
    }

    if (param0->unk_04 == 1) {
        ov83_0223F6B4(param0);
    }
}

void ov83_0223F6B4(UnkStruct_ov83_0223F670 *param0)
{
    if (param0->unk_00 == 0) {
        return;
    }

    Sprite_SetDrawFlag(param0->unk_44, FALSE);
    param0->unk_00 = 0;
}

void ov83_0223F6CC(UnkStruct_ov83_0223F670 *param0, int param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, fx32 param7)
{
    ov83_0223DA34(&param0->unk_14, param2, param4, param6, 16);
    ov83_0223DA34(&param0->unk_2C, param3, param5, param7, 16);

    param0->unk_08.x = param2;
    param0->unk_08.y = param3;

    Sprite_SetDrawFlag(param0->unk_44, TRUE);
    Sprite_SetAnim(param0->unk_44, param1);
    Sprite_RestartAnim(param0->unk_44);
    Sprite_SetAnimateFlag(param0->unk_44, 1);
    Sprite_SetExplicitPriority(param0->unk_44, 2);

    param0->unk_00 = 1;
    param0->unk_04 = 0;
}

void ov83_0223F730(UnkStruct_ov83_0223F770 *param0, int param1, int param2, int param3, int param4)
{
    param0->unk_00 = PoffinSpriteManager_New(param4, 1, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 2);
    param0->unk_04 = PoffinSprite_New(param0->unk_00, param3, param1, param2, 0, 0, 0, 0);
}

void ov83_0223F770(UnkStruct_ov83_0223F770 *param0)
{
    PoffinSprite_Free(param0->unk_00, param0->unk_04);
    PoffinSpriteManager_Free(param0->unk_00);
}

void ov83_0223F784(UnkStruct_ov83_0223F770 *param0)
{
    PoffinSpriteManager_DrawSprites(param0->unk_00);
}

void ov83_0223F790(UnkStruct_ov83_0223F7A4 *param0, enum HeapID heapID, BgConfig *param2)
{
    param0->unk_00 = YesNoTouchMenu_New(heapID);
    param0->unk_04 = param2;
}

void ov83_0223F7A4(UnkStruct_ov83_0223F7A4 *param0)
{
    YesNoTouchMenu_Free(param0->unk_00);
}

void ov83_0223F7B0(UnkStruct_ov83_0223F7A4 *param0)
{
    YesNoTouchMenuParams v0;

    v0.bgConfig = param0->unk_04;
    v0.bgLayer = BG_LAYER_MAIN_2;
    v0.baseTile = (((1 + (18 + 12)) + 9) + (27 * 5));
    v0.palette = 5;
    v0.tilemapLeft = 24;
    v0.tilemapTop = 8;

    YesNoTouchMenu_InitWithParams(param0->unk_00, &v0);
}

u32 ov83_0223F7DC(UnkStruct_ov83_0223F7A4 *param0)
{
    u32 v0 = YesNoTouchMenu_ProcessInput(param0->unk_00);

    if (v0 != YES_NO_TOUCH_MENU_NOTHING_CHOSEN) {
        YesNoTouchMenu_Reset(param0->unk_00);
    }

    return v0;
}
