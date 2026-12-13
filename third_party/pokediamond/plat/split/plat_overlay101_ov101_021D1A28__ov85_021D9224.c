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

void ov101_021D1A28(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1A4C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1A68(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1AAC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1AD0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1B40(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1B9C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1BD0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1C9C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1CBC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1DB4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1DEC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1E54(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1E68(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1E84(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1E9C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1EBC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1EEC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1F34(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1F54(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1FA0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1FC8(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D1FF4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D200C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D203C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2088(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D20B0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D20FC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2114(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D212C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2198(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D21F4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2228(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D22D0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D22F0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D23E8(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2420(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2464(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2480(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D24A0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D24D0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D24F0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2510(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D254C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2598(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D25C4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D25DC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2628(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D269C(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2704(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2738(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2828(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2850(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2950(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2988(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D29C0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D29E4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2A18(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2A44(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2A78(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D2AC8(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    param0->unk_00 = 42;
    return 1;
}

int ov101_021D2AE0(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    param0->unk_00 = 42;
    return 1;
}

int ov101_021D2AF8(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    if (param0->unk_1C > param0->unk_20) {
        param0->unk_20 = param0->unk_1C;
    }

    ov101_021D1894(param0, UnkEnum_ov101_021D1894_00);
    ov101_021D53D4(param0);
    param0->unk_00 = 0;

    return 1;
}

int ov101_021D2B28(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D148C(param0, 0);
    param0->unk_00 = 62;
    return 0;
}

int ov101_021D2B3C(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D148C(param0, 2);
    param0->unk_00 = 62;
    return 0;
}

int ov101_021D2B50(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D148C(param0, 1);
    param0->unk_00 = 62;
    return 0;
}

int ov101_021D2B64(UnkStruct_ov101_021D13C8 *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_A | PAD_BUTTON_B)) {
        ov101_021D14E4(param0);
        param0->unk_00 = param0->unk_04;
    }

    return 0;
}

int ov101_021D2B80(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D5244(param0);
    return 2;
}

extern int (*const Unk_ov101_021D8838[64])(UnkStruct_ov101_021D13C8 *);

void ov101_021D2B8C(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = 0;
    UnkStruct_ov101_021D2D88 *v1 = param0->unk_B4;

    do {
        v1->unk_00 = 0;
        v1->unk_10 = v0;
        v1->unk_20 = param0;
        v1->unk_1C = SysTask_Start(ov101_021D2C10, &param0->unk_B4[v0], 129 + v0);
        v1++;
        v0++;
    } while (v0 < 3);
}

void ov101_021D2BC0(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = 0;

    do {
        SysTask_Done(param0->unk_B4[v0].unk_1C);
        v0++;
    } while (v0 < 3);
}

void ov101_021D2BDC(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1)
{
    param0->unk_B4[param1].unk_00 = 1;
    param0->unk_B4[param1].unk_04 = 1;
}

void ov101_021D2BF4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1)
{
    param0->unk_B4[param1].unk_00 = 2;
}

int ov101_021D2C04(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1)
{
    return param0->unk_B4[param1].unk_04;
}

void ov101_021D2C10(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D2D88 *v0 = param1;
    UnkStruct_ov101_021D13C8 *v1 = v0->unk_20;

    while (Unk_ov101_021D86C4[v0->unk_00](v0, v1) == 1) {
        (void)0;
    }
}

int ov101_021D2C30(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    return 0;
}

int ov101_021D2C34(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    ov101_021D3FE8(param1, param0->unk_10, param1->unk_8C);
    return 0;
}

int ov101_021D2C4C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    param0->unk_00++;
    param0->unk_14 = 0;
    param0->unk_18 = 0;

    if (param1->unk_30 == 1) {
        if (param1->unk_08 == 0) {
            if (ov101_021D2D88(param0, param1) == 0) {
                ov101_021D3780(param0, param1);
                param1->unk_30 = 0;
            }
        } else {
            if (ov101_021D2DC0(param0, param1) == 0) {
                ov101_021D3830(param0, param1);
                param1->unk_30 = 0;
            }
        }
    } else {
        if (param1->unk_08 == 0) {
            ov101_021D3780(param0, param1);
        } else {
            ov101_021D3830(param0, param1);
        }
    }

    return 1;
}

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
