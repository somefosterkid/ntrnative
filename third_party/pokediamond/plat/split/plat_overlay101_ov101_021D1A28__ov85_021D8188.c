#include "overlay101/ov101_021D1A28.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "overlay101/const_ov101_021D94D8.h"
#include "overlay101/const_ov101_021D94F0.h"
#include "overlay101/const_ov101_021D9508.h"
#include "overlay101/const_ov101_021D9520.h"
#include "overlay101/const_ov101_021D9538.h"
#include "overlay101/const_ov101_021D9550.h"
#include "overlay101/const_ov101_021D9568.h"
#include "overlay101/const_ov101_021D9580.h"
#include "overlay101/const_ov101_021D9598.h"
#include "overlay101/const_ov101_021D95C8.h"
#include "overlay101/const_ov101_021D9628.h"
#include "overlay101/const_ov101_021D9688.h"
#include "overlay101/const_ov101_021D9784.h"
#include "overlay101/const_ov101_021D9934.h"
#include "overlay101/const_ov101_021D9AE4.h"
#include "overlay101/ov101_021D0D80.h"
#include "overlay101/ov101_021D59AC.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D2D88.h"
#include "overlay101/struct_ov101_021D4714.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D4F58.h"
#include "overlay101/struct_ov101_021D95C8.h"
#include "overlay101/struct_ov101_021D9784.h"
#include "overlay101/struct_ov101_021D9934.h"
#include "overlay101/struct_ov101_021D9AE4.h"

#include "bg_window.h"
#include "enums.h"
#include "heap.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct {
    u16 unk_00_0 : 5;
    u16 unk_00_5 : 5;
    u16 unk_00_10 : 5;
    u16 unk_00_15 : 1;
} UnkStruct_ov101_021D4EC0;

typedef struct {
    u32 unk_00[3];
    UnkEnum_ov101_021D679C unk_0C[3];
} UnkStruct_ov101_021D87A8;

typedef struct {
    UnkEnum_ov101_021D4F58 unk_00;
    u32 unk_04;
    UnkStruct_ov101_021D13C8 *unk_08;
} UnkStruct_ov101_021D5068;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkEnum_ov101_021D4F58 unk_10;
    u32 unk_14;
    fx32 unk_18;
    UnkStruct_ov101_021D13C8 *unk_1C;
    UnkStruct_ov101_021D4F58 *unk_20;
} UnkStruct_ov101_021D505C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    fx32 unk_0C;
    UnkEnum_ov101_021D4F58 unk_10;
    fx32 unk_14[5];
    UnkStruct_ov101_021D13C8 *unk_28;
    UnkStruct_ov101_021D4F58 *unk_2C;
} UnkStruct_ov101_021D5388;

typedef struct {
    u32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;
} UnkStruct_ov101_021D8938;

typedef struct {
    int unk_00;
    fx32 unk_04;
    int unk_08;
    UnkStruct_ov101_021D13C8 *unk_0C;
} UnkStruct_ov101_021D53B0;

void ov101_021D1A68(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D2B8C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D2BC0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D2BDC(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);
void ov101_021D2BF4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);
int ov101_021D2C04(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);
void ov101_021D2C10(SysTask *param0, void *param1);
int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D2DC0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D2E1C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D2E58(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);
int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);
int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);
int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);
int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);
void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
void ov101_021D3830(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D3AF0(UnkStruct_ov101_021D13C8 *param0, int param1);
int ov101_021D3B34(UnkStruct_ov101_021D13C8 *param0, int param1, UnkEnum_ov101_021D9688 param2);
int ov101_021D3B50(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);
int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);
int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);
int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);
int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);
int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);
int ov101_021D38E4(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);
int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int *param2, int *param3, int *param4);
void ov101_021D3FE8(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2);
fx32 ov101_021D4024(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2);
u32 ov101_021D405C(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D406C(u32 param0, u32 *param1);
int ov101_021D4084(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D40A8(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D41EC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4210(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D42D0(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D4370(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4394(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D44C4(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D44A0(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D44E8(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D44FC(UnkStruct_ov101_021D13C8 *param0);
UnkEnum_ov101_021D4550 ov101_021D4550(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D45B0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D45C4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D45E8(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D45F8(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D460C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4614(SysTask *param0, void *param1);
void ov101_021D4714(UnkStruct_ov101_021D4714 *param0);
void ov101_021D4764(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4788(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4798(UnkStruct_ov101_021D13C8 *param0, u32 param1);
int ov101_021D47AC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D47B4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D47F0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4D38(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4EA4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2);
void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3);
void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3);
void ov101_021D4F40(UnkStruct_ov101_021D13C8 *param0, u32 param1, int param2, u16 *param3);
void ov101_021D4F58(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1);
void ov101_021D4F78(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1);
void ov101_021D4FB8(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1);
void ov101_021D4FF8(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D5010(UnkStruct_ov101_021D13C8 *param0);
OverworldAnimManager *ov101_021D5028(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1, u32 param2);
int ov101_021D505C(OverworldAnimManager *param0);
void ov101_021D5200(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D5244(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D53B0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D53D4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D53F8(UnkStruct_ov101_021D13C8 *param0, int param1);
int ov101_021D55F8(u32 param0);
UnkEnum_ov101_021D9688 ov101_021D5618(u32 param0);
UnkEnum_ov101_021D9688 ov101_021D5660(UnkStruct_ov101_021D13C8 *param0);
UnkEnum_ov101_021D9688 ov101_021D5698(UnkStruct_ov101_021D13C8 *param0);
UnkEnum_ov101_021D9688 ov101_021D56D0(UnkStruct_ov101_021D13C8 *param0);
UnkEnum_ov101_021D9688 ov101_021D5708(UnkStruct_ov101_021D13C8 *param0);
UnkEnum_ov101_021D9688 ov101_021D5740(UnkStruct_ov101_021D13C8 *param0);
UnkEnum_ov101_021D9688 ov101_021D5778(UnkStruct_ov101_021D13C8 *param0, u32 param1, u32 *param2);
UnkEnum_ov101_021D9688 ov101_021D57EC(UnkStruct_ov101_021D13C8 *param0, u32 param1, u32 *param2);
UnkEnum_ov101_021D5814 ov101_021D5814(u32 param0);
void ov101_021D5848(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D5858(UnkStruct_ov101_021D13C8 *param0, u32 param1);
int ov101_021D5880(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D58C0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D58F4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);
void ov101_021D5938(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);
u32 ov101_021D597C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D4824(SysTask *param0, void *param1);
void ov101_021D542C(SysTask *param0, void *param1);
void ov101_021D548C(SysTask *param0, void *param1);
void ov101_021D54EC(SysTask *param0, void *param1);

extern const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6];
extern const int Unk_ov101_021D8740[3][2];
extern int (*const Unk_ov101_021D8838[64])(UnkStruct_ov101_021D13C8 *);
extern int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, UnkStruct_ov101_021D13C8 *);
extern int (*const *const Unk_ov101_021D8774[13])(UnkStruct_ov101_021D4764 *);

void ov101_021D1A28(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D1A68(param0);
    ov101_021D2B8C(param0);
    ov101_021D45C4(param0);
    ov101_021D4764(param0);
    ov101_021D4D38(param0);
}

void ov101_021D1A4C(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D2BC0(param0);
    ov101_021D45E8(param0);
    ov101_021D4788(param0);
    ov101_021D4EA4(param0);
}

void ov101_021D1A68(UnkStruct_ov101_021D13C8 *param0)
{
    int v0, v1;
    fx32 v2;

    for (v0 = 0; v0 < 3; v0++) {
        v1 = (int)LCRNG_Next() % 21;
        param0->unk_A8[v0] = v1;
        param0->unk_90[v0] = (FX32_ONE * (21 * 32)) - (FX32_ONE * ((v1) * 32));
        param0->unk_90[v0] %= (FX32_ONE * (21 * 32));
    }
}

int ov101_021D1AAC(UnkStruct_ov101_021D13C8 *param0)
{
    int v0;

    do {
        v0 = Unk_ov101_021D8838[param0->unk_00](param0);
    } while (v0 == 1);

    if (v0 == 2) {
        return 1;
    }

    return 0;
}

int ov101_021D1AD0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = 0;
    param0->unk_68 = 0;
    param0->unk_8C = (FX32_ONE * 16);
    param0->unk_74 = 0;
    param0->unk_08 = 0;
    param0->unk_00 = 1;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);

    if (param0->unk_60 == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->unk_60 < 3) {
        param0->unk_00 = 59;
        param0->unk_04 = 63;
    } else if (param0->unk_60 >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 1;
    }

    return 1;
}

int ov101_021D1B40(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        ov101_021D5244(param0);
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->unk_60 -= 3;
        param0->unk_45C += 3;
        param0->unk_00 = 2;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

int ov101_021D1B9C(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_60 += 3;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 3;
        return 1;
    }

    return 0;
}

int ov101_021D1BD0(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D40A8(param0);

    param0->unk_460++;
    param0->unk_464++;
    param0->unk_70 = 0;

    if (param0->unk_74 & ((1 << 0) | (1 << 1) | (1 << 4) | (1 << 5))) {
        param0->unk_70 = 1;
    }

    param0->unk_30 = 0;

    if (param0->unk_74 != 0) {
        if (ov101_021D41EC(param0) == 0) {
            param0->unk_13C.unk_18 = UnkEnum_ov101_021D5814_04;
        } else {
            param0->unk_13C.unk_18 = ov101_021D5814(param0->unk_74);
            param0->unk_490++;
        }

        param0->unk_30 = 1;
        ov101_021D4798(param0, 1);
    }

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D5010(param0);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    ov101_021D5848(param0);

    param0->unk_7C[0] = 1;
    param0->unk_7C[1] = 1;
    param0->unk_7C[2] = 1;
    param0->unk_6C = 0;
    param0->unk_00 = 4;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

int ov101_021D1C9C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 5;
        return 1;
    }

    return 0;
}

int ov101_021D1CBC(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->unk_7C[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->unk_7C[0] = 2;
        ov101_021D5858(param0, PAD_BUTTON_Y);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->unk_7C[1] = 2;

        ov101_021D5858(param0, PAD_BUTTON_B);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->unk_7C[2] = 2;
        ov101_021D5858(param0, PAD_BUTTON_A);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((param0->unk_7C[0] == 2) && (param0->unk_7C[1] == 2) && (param0->unk_7C[2] == 2)) {
        param0->unk_00 = 6;
    }

    return 0;
}

int ov101_021D1DB4(UnkStruct_ov101_021D13C8 *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 7;
    return 1;
}

int ov101_021D1DEC(UnkStruct_ov101_021D13C8 *param0)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5778(param0, param0->unk_74, &param0->unk_48);

    param0->unk_44 = v0;

    if (v0 == 6) {
        if (param0->unk_74 & ((1 << 1) | (1 << 3) | (1 << 5) | (1 << 7))) {
            param0->unk_00 = 16;
            return 1;
        }

        if (param0->unk_74 != 0) {
            param0->unk_00 = 10;
            return 1;
        }

        param0->unk_00 = 8;
        return 1;
    }

    if (param0->unk_74 & ((1 << 1) | (1 << 3) | (1 << 5) | (1 << 7))) {
        if (param0->unk_74 & (1 << 1)) {
            param0->unk_00 = 21;
        } else {
            param0->unk_00 = 19;
        }

        return 1;
    }

    if (v0 == 2) {
        param0->unk_00 = 14;
        return 1;
    }

    param0->unk_00 = 12;
    return 1;
}

int ov101_021D1E54(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D4FF8(param0);

    param0->unk_6C = 0;
    param0->unk_00 = 9;

    return 1;
}

int ov101_021D1E68(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 0;
    }

    return 0;
}

int ov101_021D1E84(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 2);
    param0->unk_00 = 11;

    return 0;
}

int ov101_021D1E9C(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D47AC(param0) == 1) {
        ov101_021D4798(param0, 0);
        param0->unk_00 = 0;
        return 1;
    }

    return 0;
}

int ov101_021D1EBC(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_458 += param0->unk_64;
    param0->unk_6C = 0;
    param0->unk_00 = 13;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

int ov101_021D1EEC(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 30)) {
        ov101_021D4798(param0, 2);
    } else if (param0->unk_6C > (FX32_ONE * 30)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            ov101_021D4798(param0, 0);
            param0->unk_6C = 0;
            param0->unk_00 = 0;
            return 1;
        }
    }

    return 0;
}

int ov101_021D1F34(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = 0;
    param0->unk_6C = 0;
    param0->unk_00 = 15;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

int ov101_021D1F54(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 15)) {
        ov101_021D4798(param0, 2);
    } else if (param0->unk_6C > (FX32_ONE * 15)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            ov101_021D4798(param0, 0);
            param0->unk_6C = 0;
            param0->unk_00 = 3;
            return 1;
        }
    }

    return 0;
}

int ov101_021D1FA0(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4210(param0);
    ov101_021D42D0(param0);
    ov101_021D4798(param0, 11);

    param0->unk_6C = 0;
    param0->unk_00 = 17;

    return 0;
}

int ov101_021D1FC8(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        ov101_021D4798(param0, 3);
        ov101_021D1894(param0, UnkEnum_ov101_021D1894_01);
        param0->unk_00 = 18;
    }

    return 0;
}

int ov101_021D1FF4(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D47AC(param0) == 1) {
        param0->unk_00 = 23;
        return 1;
    }

    return 0;
}

int ov101_021D200C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_6C = 0;
    param0->unk_00 = 20;

    ov101_021D45F8(param0);
    ov101_021D4210(param0);
    ov101_021D42D0(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

int ov101_021D203C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 30)) {
        ov101_021D1894(param0, UnkEnum_ov101_021D1894_01);
        ov101_021D4798(param0, 3);
    } else if (param0->unk_6C >= (FX32_ONE * 30)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            param0->unk_6C = 0;
            param0->unk_00 = 23;
            return 1;
        }
    }

    return 0;
}

int ov101_021D2088(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C = 0;
    param0->unk_00 = 22;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);
    ov101_021D4210(param0);
    ov101_021D42D0(param0);

    return 0;
}

int ov101_021D20B0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 8)) {
        ov101_021D4798(param0, 3);
        ov101_021D1894(param0, UnkEnum_ov101_021D1894_01);
    } else if (param0->unk_6C >= (FX32_ONE * 8)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            param0->unk_6C = 0;
            param0->unk_00 = 24;
            return 1;
        }
    }

    return 0;
}

int ov101_021D20FC(UnkStruct_ov101_021D13C8 *param0)
{
    GF_ASSERT(param0->unk_50 < UnkEnum_ov101_021D9934_06);
    param0->unk_00 = 25;
    return 1;
}

int ov101_021D2114(UnkStruct_ov101_021D13C8 *param0)
{
    GF_ASSERT(param0->unk_50 < UnkEnum_ov101_021D9934_06);
    param0->unk_00 = 28;

    return 1;
}

int ov101_021D212C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = 0;
    param0->unk_68 = 0;
    param0->unk_00 = 26;
    param0->unk_74 = 0;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    ov101_021D4798(param0, 7);

    if (param0->unk_60 == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->unk_60 < 3) {
        param0->unk_00 = 59;
        param0->unk_04 = 63;
    } else if (param0->unk_60 >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 26;
    }

    return 1;
}

int ov101_021D2198(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_00 = 63;
        ov101_021D5244(param0);
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->unk_60 -= 3;
        param0->unk_45C += 3;
        param0->unk_00 = 27;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

int ov101_021D21F4(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_60 += 3;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 28;
        return 1;
    }

    return 0;
}

int ov101_021D2228(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D4394(param0);

    param0->unk_460++;
    param0->unk_468++;
    param0->unk_70 = 0;

    if (param0->unk_74 & ((1 << 0) | (1 << 1) | (1 << 4) | (1 << 5))) {
        param0->unk_70 = 1;
    }

    param0->unk_30 = 0;

    if (param0->unk_74 != 0) {
        param0->unk_30 = 1;
    }

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D5010(param0);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    ov101_021D5848(param0);

    ov101_021D4798(param0, 9);

    param0->unk_7C[0] = 1;
    param0->unk_7C[1] = 1;
    param0->unk_7C[2] = 1;
    param0->unk_6C = 0;
    param0->unk_00 = 29;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

int ov101_021D22D0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 30;

        return 1;
    }

    return 0;
}

int ov101_021D22F0(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->unk_7C[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->unk_7C[0] = 2;

        ov101_021D5858(param0, PAD_BUTTON_Y);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->unk_7C[1] = 2;
        ov101_021D5858(param0, PAD_BUTTON_B);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->unk_7C[2] = 2;
        ov101_021D5858(param0, PAD_BUTTON_A);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((param0->unk_7C[0] == 2) && (param0->unk_7C[1] == 2) && (param0->unk_7C[2] == 2)) {
        param0->unk_00 = 31;
    }

    return 0;
}

int ov101_021D23E8(UnkStruct_ov101_021D13C8 *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 32;
    return 1;
}

int ov101_021D2420(UnkStruct_ov101_021D13C8 *param0)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5778(param0, param0->unk_74, &param0->unk_48);

    param0->unk_44 = v0;

    if (v0 == 6) {
        param0->unk_00 = 33;
        return 1;
    }

    if (param0->unk_74 & ((1 << 8) | (1 << 9))) {
        param0->unk_00 = 39;
        return 1;
    }

    if (v0 == 2) {
        param0->unk_00 = 37;
        return 1;
    }

    param0->unk_00 = 35;
    return 1;
}

int ov101_021D2464(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 7);

    param0->unk_6C = 0;
    param0->unk_00 = 34;

    return 1;
}

int ov101_021D2480(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 25;

        return 1;
    }

    return 0;
}

int ov101_021D24A0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_458 += param0->unk_64;
    param0->unk_6C = 0;
    param0->unk_00 = 36;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    return 0;
}

int ov101_021D24D0(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D460C(param0) == 1) {
        ov101_021D4798(param0, 7);
        param0->unk_00 = 25;
        return 1;
    }

    return 0;
}

int ov101_021D24F0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = 0;
    param0->unk_6C = 0;
    param0->unk_00 = 38;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    return 0;
}

int ov101_021D2510(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C > (FX32_ONE * 15)) {
        if (ov101_021D460C(param0) == 1) {
            ov101_021D4798(param0, 7);
            ov101_021D4FF8(param0);

            param0->unk_6C = 0;
            param0->unk_00 = 28;

            return 1;
        }
    }

    return 0;
}

int ov101_021D254C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_458 += param0->unk_64;
    param0->unk_6C = 0;
    param0->unk_00 = 40;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);
    ov101_021D53B0(param0);
    ov101_021D1894(param0, UnkEnum_ov101_021D1894_02);

    param0->unk_454 = ov101_021D7B08(param0);

    return 0;
}

int ov101_021D2598(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D460C(param0) == 1) {
        OverworldAnimManager_Finish(param0->unk_454);
        ov101_021D4798(param0, 7);
        param0->unk_00 = 41;
        return 1;
    }

    return 0;
}

int ov101_021D25C4(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D47B4(param0);

    param0->unk_1C = 0;
    param0->unk_14 = 0;
    param0->unk_08 = 1;
    param0->unk_00 = 42;

    return 1;
}

int ov101_021D25DC(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_0C++;
    param0->unk_1C++;

    if (param0->unk_1C > 999) {
        param0->unk_1C = 999;
    }

    ov101_021D79BC(param0, param0->unk_1C);

    param0->unk_10 = 15 + 1;
    param0->unk_08 = 1;
    param0->unk_24 = 0;
    param0->unk_28 = 0;
    param0->unk_2C = 0;

    if (ov101_021D44E8(param0) == 0) {
        param0->unk_2C = 1;
    }

    param0->unk_00 = 43;
    return 1;
}

int ov101_021D2628(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_10--;
    GF_ASSERT((int)param0->unk_10 >= 1);

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    ov101_021D4798(param0, 7);

    param0->unk_00 = 44;

    if (param0->unk_60 == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->unk_60 < 1) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->unk_60 >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 44;
    }

    return 1;
}

int ov101_021D269C(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->unk_60 -= 1;
        param0->unk_14 -= 1;
        param0->unk_45C += 1;

        if ((int)param0->unk_14 < 0) {
            param0->unk_14 = 0;
        }

        param0->unk_00 = 45;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D4FB8(param0, UnkEnum_ov101_021D4F58_00);

        return 0;
    }

    return 0;
}

int ov101_021D2704(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_60 += 1;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 46;
        return 1;
    }

    return 0;
}

int ov101_021D2738(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_460++;
    param0->unk_46C++;
    param0->unk_74 = (1 << 0);
    param0->unk_30 = 1;
    param0->unk_70 = 1;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FB8(param0, UnkEnum_ov101_021D4F58_00);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    ov101_021D5848(param0);
    ov101_021D45B0(param0);

    param0->unk_7C[0] = 1;
    param0->unk_7C[1] = 1;
    param0->unk_7C[2] = 1;
    param0->unk_6C = 0;
    param0->unk_00 = 47;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    if ((param0->unk_24 == 0) && (param0->unk_28 == 0)) {
        if (ov101_021D44C4(param0) == 1) {
            param0->unk_28 = 1;
            param0->unk_4C0++;
        }

        if (param0->unk_28 == 1) {
            ov101_021D53F8(param0, 1);
        }
    }

    if ((param0->unk_24 == 0) && (param0->unk_28 == 0)) {
        if (ov101_021D44A0(param0) == 1) {
            param0->unk_24 = 1;
            param0->unk_4BC++;
        }

        if (param0->unk_24 == 1) {
            ov101_021D53F8(param0, 0);
        }
    }

    return 1;
}

int ov101_021D2828(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 48;
        ov101_021D4798(param0, 6);
        return 1;
    }

    return 0;
}

int ov101_021D2850(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->unk_7C[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->unk_7C[0] = 2;
        ov101_021D5858(param0, PAD_BUTTON_Y);

        if (ov101_021D58C0(param0) == 0) {
            param0->unk_70 = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((param0->unk_7C[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->unk_7C[1] = 2;
        ov101_021D5858(param0, PAD_BUTTON_B);

        if (ov101_021D58C0(param0) == 0) {
            param0->unk_70 = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((param0->unk_7C[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->unk_7C[2] = 2;
        ov101_021D5858(param0, PAD_BUTTON_A);

        if (ov101_021D58C0(param0) == 0) {
            param0->unk_70 = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    }

    if ((param0->unk_7C[0] == 2) && (param0->unk_7C[1] == 2) && (param0->unk_7C[2] == 2)) {
        param0->unk_00 = 49;
    }

    return 0;
}

int ov101_021D2950(UnkStruct_ov101_021D13C8 *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 50;
    return 1;
}

int ov101_021D2988(UnkStruct_ov101_021D13C8 *param0)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D57EC(param0, param0->unk_74, &param0->unk_48);

    param0->unk_44 = v0;

    if (v0 == 6) {
        if (param0->unk_28 == 1) {
            param0->unk_28 = 3;
        }

        param0->unk_00 = 51;
        return 1;
    }

    if (param0->unk_28 == 1) {
        param0->unk_28 = 2;
    }

    param0->unk_00 = 52;

    return 1;
}

int ov101_021D29C0(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 7);

    if ((int)param0->unk_10 <= 1) {
        param0->unk_00 = 54;
    } else {
        param0->unk_00 = 43;
    }

    return 0;
}

int ov101_021D29E4(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_64 = Unk_ov101_021D94F0[param0->unk_44];
    param0->unk_458 += param0->unk_64;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    param0->unk_6C = 0;
    param0->unk_00 = 53;

    return 0;
}

int ov101_021D2A18(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D460C(param0) == 0) {
        return 0;
    }

    ov101_021D4798(param0, 7);

    if ((int)param0->unk_10 <= 1) {
        param0->unk_00 = 54;
    } else {
        param0->unk_00 = 43;
    }

    return 1;
}

int ov101_021D2A44(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_10--;
    GF_ASSERT(param0->unk_10 == 0);

    if ((param0->unk_2C == 1) && (param0->unk_24 == 0)) {
        ov101_021D4798(param0, 8);
        param0->unk_00 = 58;
        return 0;
    }

    param0->unk_00 = 55;
    return 1;
}

int ov101_021D2A78(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2AC8(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2AE0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2AF8(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2B28(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2B3C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2B50(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2B64(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2B80(UnkStruct_ov101_021D13C8 *param0);

extern int (*const Unk_ov101_021D8838[64])(UnkStruct_ov101_021D13C8 *);

void ov101_021D2B8C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D2BC0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D2BDC(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

void ov101_021D2BF4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

int ov101_021D2C04(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

void ov101_021D2C10(SysTask *param0, void *param1);

int ov101_021D2C30(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2C34(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2C4C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2CA8(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2D50(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

extern int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, UnkStruct_ov101_021D13C8 *);

int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2DC0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2E1C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2E58(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);

int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);

int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);

int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);

int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2);

void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

void ov101_021D3830(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D38E4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1);

int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int *param2, int *param3, int *param4);

int ov101_021D3AF0(UnkStruct_ov101_021D13C8 *param0, int param1);

int ov101_021D3B34(UnkStruct_ov101_021D13C8 *param0, int param1, UnkEnum_ov101_021D9688 param2);

int ov101_021D3B50(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);

int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);

int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);

int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);

int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);

int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2);

void ov101_021D3FE8(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2);

fx32 ov101_021D4024(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2);

u32 ov101_021D405C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D406C(u32 param0, u32 *param1);

int ov101_021D4084(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D40A8(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D41EC(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4210(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D42D0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D4370(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4394(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D44A0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D44C4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D44E8(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D44FC(UnkStruct_ov101_021D13C8 *param0);

UnkEnum_ov101_021D4550 ov101_021D4550(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D45B0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D45C4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D45E8(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D45F8(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D460C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4614(SysTask *param0, void *param1);

void ov101_021D4714(UnkStruct_ov101_021D4714 *param0);

void ov101_021D4764(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4788(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4798(UnkStruct_ov101_021D13C8 *param0, u32 param1);

int ov101_021D47AC(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D47B4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D47F0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4824(SysTask *param0, void *param1);

int ov101_021D4844(UnkStruct_ov101_021D4764 *param0);

int ov101_021D485C(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4880(UnkStruct_ov101_021D4764 *param0);

int ov101_021D48A8(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8648[1])(UnkStruct_ov101_021D4764 *);

extern int (*const Unk_ov101_021D8690[4])(UnkStruct_ov101_021D4764 *);

int ov101_021D48AC(UnkStruct_ov101_021D4764 *param0);

int ov101_021D48C4(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8678[3])(UnkStruct_ov101_021D4764 *work);

int ov101_021D48E8(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4900(UnkStruct_ov101_021D4764 *param0);

int ov101_021D492C(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4954(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8714[5])(UnkStruct_ov101_021D4764 *);

int ov101_021D4978(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4998(UnkStruct_ov101_021D4764 *param0);

int ov101_021D49CC(UnkStruct_ov101_021D4764 *param0);

int ov101_021D49EC(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D86EC[5])(UnkStruct_ov101_021D4764 *);

int ov101_021D4A10(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4A30(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4A5C(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D86A0[4])(UnkStruct_ov101_021D4764 *);

int ov101_021D4A8C(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4AB8(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8684[3])(UnkStruct_ov101_021D4764 *);

int ov101_021D4AFC(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8654[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4B14(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4B38(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4B6C(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4BA0(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4BC4(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8728[6])(UnkStruct_ov101_021D4764 *);

int ov101_021D4BE8(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8664[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4C04(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D865C[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4C20(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D864C[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4C3C(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4C60(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4C98(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4CBC(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4CEC(UnkStruct_ov101_021D4764 *param0);

int ov101_021D4D14(UnkStruct_ov101_021D4764 *param0);

extern int (*const Unk_ov101_021D8758[7])(UnkStruct_ov101_021D4764 *);

extern int (*const *const Unk_ov101_021D8774[13])(UnkStruct_ov101_021D4764 *);

void ov101_021D4D38(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4EA4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2);

void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3);

void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3);

void ov101_021D4F40(UnkStruct_ov101_021D13C8 *param0, u32 param1, int param2, u16 *param3);

extern int Unk_ov101_021D9E60[UnkEnum_ov101_021D4F58_05];

void ov101_021D4F58(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1);

void ov101_021D4F78(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1);

void ov101_021D4FB8(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1);

void ov101_021D4FF8(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D5010(UnkStruct_ov101_021D13C8 *param0);

extern const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

OverworldAnimManager *ov101_021D5028(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1, u32 param2);

int ov101_021D505C(OverworldAnimManager *param0);

int ov101_021D5068(OverworldAnimManager *param0, void *param1);

void ov101_021D508C(OverworldAnimManager *param0, void *param1);

void ov101_021D5098(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

extern const OverworldAnimManagerFuncs Unk_ov101_021D8700;

void ov101_021D5200(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D5244(UnkStruct_ov101_021D13C8 *param0);

#define LB_WAIT_DATA(wait) (1 << 5), (FX32_ONE * (wait)), 0, 0

extern const UnkStruct_ov101_021D8938 Unk_ov101_021D8938[82];

void ov101_021D5268(UnkStruct_ov101_021D5388 *param0);

int ov101_021D5388(OverworldAnimManager *param0, void *param1);

void ov101_021D53A0(OverworldAnimManager *param0, void *param1);

void ov101_021D53A4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D8700;

void ov101_021D53B0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D53D4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D53F8(UnkStruct_ov101_021D13C8 *param0, int param1);

void ov101_021D542C(SysTask *param0, void *param1);

void ov101_021D548C(SysTask *param0, void *param1);

void ov101_021D54EC(SysTask *param0, void *param1);

UnkEnum_ov101_021D9688 ov101_021D55A4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, int param2);

UnkEnum_ov101_021D9688 ov101_021D55D4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, int param2);

int ov101_021D55F8(u32 param0);

UnkEnum_ov101_021D9688 ov101_021D5618(u32 param0);

UnkEnum_ov101_021D9688 ov101_021D5660(UnkStruct_ov101_021D13C8 *param0);

UnkEnum_ov101_021D9688 ov101_021D5698(UnkStruct_ov101_021D13C8 *param0);

UnkEnum_ov101_021D9688 ov101_021D56D0(UnkStruct_ov101_021D13C8 *param0);

UnkEnum_ov101_021D9688 ov101_021D5708(UnkStruct_ov101_021D13C8 *param0);

UnkEnum_ov101_021D9688 ov101_021D5740(UnkStruct_ov101_021D13C8 *param0);

UnkEnum_ov101_021D9688 ov101_021D5778(UnkStruct_ov101_021D13C8 *param0, u32 param1, u32 *param2);

UnkEnum_ov101_021D9688 ov101_021D57EC(UnkStruct_ov101_021D13C8 *param0, u32 param1, u32 *param2);

UnkEnum_ov101_021D5814 ov101_021D5814(u32 param0);

void ov101_021D5848(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D5858(UnkStruct_ov101_021D13C8 *param0, u32 param1);

int ov101_021D5880(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D58C0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D58F4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

void ov101_021D5938(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

u32 ov101_021D597C(UnkStruct_ov101_021D13C8 *param0);

extern const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6];

extern const int Unk_ov101_021D8740[3][2];
