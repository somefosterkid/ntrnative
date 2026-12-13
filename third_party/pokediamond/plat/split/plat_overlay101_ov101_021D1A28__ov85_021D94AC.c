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

int ov101_021D2D50(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    int v0 = param0->unk_10;

    param1->unk_9C[v0] = param0->unk_08;
    param0->unk_08 = -param0->unk_08;
    param0->unk_0C++;

    if ((param0->unk_0C & 0x1) == 0) {
        param0->unk_08 >>= 2;
    }

    if (param0->unk_08 == 0) {
        param0->unk_00 = 0;
        param0->unk_04 = 0;
        param1->unk_9C[v0] = 0;
    }

    return 0;
}

extern int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, UnkStruct_ov101_021D13C8 *);

int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    if (param1->unk_74 == 0) {
        return 0;
    }

    switch (param0->unk_10) {
    case 0:
        return ov101_021D2DE0(param0, param1);
    case 1:
        return ov101_021D2E1C(param0, param1);
    case 2:
        return ov101_021D2E58(param0, param1);
    }

    GF_ASSERT(FALSE);
    return 0;
}

int ov101_021D2DC0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    if (param1->unk_74 == 0) {
        return 0;
    }

    {
        UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);
        return ov101_021D3738(param0, param1, v0);
    }
}

int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D2E94(param0, param1, v0);
    }

    return ov101_021D2FAC(param0, param1, v0);
}

int ov101_021D2E1C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

int ov101_021D2E58(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2, v3, v4;
    int v5 = param0->unk_10;

    for (v0 = 1; v0 <= 3; v0++) {
        if (ov101_021D55D4(param1, v5, v0) == param2) {
            for (v1 = 0; (v0 + v1) <= 3; v1++) {
                if (ov101_021D3B34(param1, v1, param2) == 1) {
                    param0->unk_14 = v0 + v1;
                    param0->unk_18 = v1;
                    return 1;
                }
            }
        }
    }

    v2 = 4;

    if (param1->unk_70 == 1) {
        v2 = 21;
    }

    v4 = (int)param1->unk_A8[0];

    for (v0 = 1; v0 <= v2; v0++) {
        if (ov101_021D55D4(param1, v5, 1 - v0) == param2) {
            for (v1 = 0; v1 < 3; v1++) {
                if (ov101_021D3B34(param1, v0 + v1, param2) == 1) {
                    if (v1 == 0) {
                        v3 = v4 % 4;

                        if ((v3 == 0) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->unk_14 = 3;
                            param0->unk_18 = v0 + 2;
                            return 1;
                        }
                    } else if (v1 == 1) {
                        v3 = v4 % 6;

                        if ((v3 < 2) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->unk_14 = 3;
                            param0->unk_18 = v0 + 2;
                            return 1;
                        }
                    }

                    param0->unk_14 = 1 + v1;
                    param0->unk_18 = v0 + v1;
                    return 1;
                }
            }
        }
    }

    return 0;
}

int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2, v3, v4, v5;
    int v6 = param0->unk_10;

    if (ov101_021D394C(param0, param1, &v2, &v3, &v4) == 0) {
        return 0;
    }

    if (ov101_021D3B34(param1, 0, param2) == 1) {
        if (ov101_021D55D4(param1, v6, v2) == param2) {
            param0->unk_14 = v2;
            param0->unk_18 = 0;
            return 1;
        }

        if ((v3 != 0) && (ov101_021D55D4(param1, v6, v3) == param2)) {
            param0->unk_14 = v3;
            param0->unk_18 = 0;
            return 1;
        }

        if ((v4 != 0) && (ov101_021D55D4(param1, v6, v4) == param2)) {
            param0->unk_14 = v4;
            param0->unk_18 = 0;
            return 1;
        }
    }

    v5 = 4;

    if (param1->unk_70 == 1) {
        v5 = 21;
    }

    if (v3 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (v0 & 0x1) {
                if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v2;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }

                if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v3;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }
            } else {
                if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v3;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }

                if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v2;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }
            }
        }

        return 0;
    }

    for (v0 = 1; v0 <= v5; v0++) {
        int v7 = v0 & 0x3;

        if (v7 == 0) {
            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else if (v7 == 1) {
            if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else {
            if (ov101_021D55D4(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }
    }

    return 0;
}

int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2;
    int v3 = param0->unk_10;

    for (v0 = 1; v0 <= 3; v0++) {
        if (ov101_021D55D4(param1, v3, v0) == param2) {
            param0->unk_14 = v0;
            param0->unk_18 = 0;
            return 1;
        }
    }

    v2 = 4;

    if (param1->unk_70 == 1) {
        v2 = 21;
    }

    for (v0 = 1; v0 <= v2; v0++) {
        if (ov101_021D55D4(param1, v3, 1 - v0) == param2) {
            v1 = v0 % 4;

            if (v1 == 1) {
                param0->unk_14 = 3;
                param0->unk_18 = v0 + 2;
                return 1;
            }

            if ((v1 == 2) || (v1 == 3)) {
                param0->unk_14 = 2;
                param0->unk_18 = v0 + 1;
                return 1;
            }

            param0->unk_14 = 1;
            param0->unk_18 = v0;
            return 1;
        }
    }

    return 0;
}

int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2, v3, v4, v5, v6 = 4, v7 = param0->unk_10;

    if (ov101_021D394C(param0, param1, &v3, &v4, &v5) == 0) {
        return 0;
    }

    if (ov101_021D55D4(param1, v7, v3) == param2) {
        param0->unk_14 = v3;
        param0->unk_18 = 0;
        return 1;
    }

    if ((v4 != 0) && (ov101_021D55D4(param1, v7, v4) == param2)) {
        param0->unk_14 = v4;
        param0->unk_18 = 0;
        return 1;
    }

    if ((v5 != 0) && (ov101_021D55D4(param1, v7, v5) == param2)) {
        param0->unk_14 = v5;
        param0->unk_18 = 0;
        return 1;
    }

    v6 = 4;

    if (param1->unk_70 == 1) {
        v6 = 21;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        return 0;
    }

    v2 = (int)param1->unk_A8[v7];

    if (v5 == 0) {
        if (v2 & 0x1) {
            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else {
            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    v2 %= 3;

    if (v2 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }
    } else if (v2 == 1) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }
    } else {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }
    }

    return 0;
}

int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2;
    int v3 = param0->unk_10;

    v2 = 4;

    if (param1->unk_70 == 1) {
        v2 = 21;
    }

    for (v0 = 0; v0 <= v2; v0++) {
        if (ov101_021D55D4(param1, v3, 2 - v0) == param2) {
            param0->unk_14 = 2;
            param0->unk_18 = v0;
            return 1;
        }
    }

    return 0;
}

void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->unk_10 != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->unk_10 == 0) && (v1 < 2)) {
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3AF0(param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    }

    switch (param0->unk_10) {
    case 0:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3B50(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3C9C(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);

        break;
    case 2:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3DD4(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        break;
    }

    GF_ASSERT(FALSE);
}

void ov101_021D3830(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->unk_10 != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->unk_10 == 0) && (v1 < 2)) {
        for (v0 = 0; v0 < 21; v0++) {
            if (ov101_021D55D4(param1, 0, 2 - v0) != 3) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    switch (param0->unk_10) {
    case 0:
        for (v0 = 0; v0 < 21; v0++) {
            if (ov101_021D3F0C(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3F58(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 2:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3FA0(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    GF_ASSERT(FALSE);
}

int ov101_021D38E4(UnkStruct_ov101_021D13C8 *param0)
{
    int v0 = 0, v1 = 0;

    do {
        if (param0->unk_7C[v0] != 1) {
            v1++;
        }

        v0++;
    } while (v0 < 3);

    return v1;
}

int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1)
{
    switch (param0->unk_10) {
    case 0:
        if ((param1->unk_7C[1] != 1) || (param1->unk_7C[2] != 1)) {
            return 0;
        }

        break;
    case 1:
        if ((param1->unk_7C[0] != 1) || (param1->unk_7C[2] != 1)) {
            return 0;
        }

        break;
    case 2:
        if ((param1->unk_7C[0] != 1) || (param1->unk_7C[1] != 1)) {
            return 0;
        }

        break;
    }

    return 1;
}

int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int *param2, int *param3, int *param4)
{
    UnkEnum_ov101_021D394C v0 = param1->unk_7C[0];
    UnkEnum_ov101_021D394C v1 = param1->unk_7C[1];
    UnkEnum_ov101_021D394C v2 = param1->unk_7C[2];
    UnkStruct_ov101_021D2D88 *v3 = &param1->unk_B4[0];
    UnkStruct_ov101_021D2D88 *v4 = &param1->unk_B4[1];
    UnkStruct_ov101_021D2D88 *v5 = &param1->unk_B4[2];
    int v6 = v3->unk_14;
    int v7 = v4->unk_14;
    int v8 = v5->unk_14;

    *param2 = 0;
    *param3 = 0;
    *param4 = 0;

    switch (param0->unk_10) {
    case 0:
        if ((v1 != 1) && (v2 != 1)) {
            if (v7 == v8) {
                *param2 = v7;
                return 1;
            }

            if (v8 == 1) {
                *param2 = 3;
                return 1;
            }

            *param2 = 1;
            return 1;
        }

        if (v1 != 1) {
            if (v7 == 2) {
                *param2 = 1;
                *param3 = 2;
                *param4 = 3;
                return 1;
            }

            *param2 = v7;
            return 1;
        }

        if (v8 == 2) {
            *param2 = v8;
            return 1;
        }

        *param2 = 1;
        *param3 = 3;
        return 1;
    case 1:
        if ((v0 != 1) && (v2 != 1)) {
            if (v6 == v8) {
                *param2 = v6;
                return 1;
            }

            *param2 = 2;
            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *param2 = 2;
                return 1;
            }

            if (v6 == 1) {
                *param2 = 1;
                *param3 = 2;
                return 1;
            }

            *param2 = 2;
            *param3 = 3;
            return 1;
        }

        if (v8 == 2) {
            *param2 = 2;
            return 1;
        }

        if (v8 == 1) {
            *param2 = 1;
            *param3 = 2;
            return 1;
        }

        *param2 = 2;
        *param3 = 3;
        return 1;
    case 2:
        if ((v0 != 1) && (v1 != 1)) {
            if (v6 == v7) {
                *param2 = v6;
                return 1;
            }

            if (v6 == 1) {
                *param2 = 3;
            } else {
                *param2 = 1;
            }

            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *param2 = 2;
                return 1;
            }

            *param2 = 1;
            *param3 = 3;
            return 1;
        }

        if (v7 == 2) {
            *param2 = 1;
            *param3 = 2;
            *param4 = 3;
            return 1;
        }

        *param2 = v7;
        return 1;
    }

    GF_ASSERT(FALSE);
    return 0;
}

int ov101_021D3AF0(UnkStruct_ov101_021D13C8 *param0, int param1)
{
    u32 v0 = ov101_021D55D4(param0, 0, 1 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = ov101_021D55D4(param0, 0, 2 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = ov101_021D55D4(param0, 0, 3 - param1);

    if (v0 == 3) {
        return 1;
    }

    return 0;
}

int ov101_021D3B34(UnkStruct_ov101_021D13C8 *param0, int param1, UnkEnum_ov101_021D9688 param2)
{
    if (param2 == 3) {
        return 1;
    }

    if (ov101_021D3AF0(param0, param1) == 0) {
        return 1;
    }

    return 0;
}

int ov101_021D3B50(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[1].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 1 - param2);
    v1 = ov101_021D55D4(param1, 1, 1 - v3);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 2 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - param2);
    v1 = ov101_021D55D4(param1, 1, 3 - v3);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 1 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    return 0;
}

int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 1 - param2);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 3 - param2);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[1].unk_18;

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 1 - v4);
    v2 = ov101_021D55D4(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 3 - v4);
    v2 = ov101_021D55D4(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[1].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 2 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == 3) || (v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, UnkStruct_ov101_021D13C8 *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[1].unk_18;

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

void ov101_021D3FE8(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2)
{
    param0->unk_90[param1] += param2;
    param0->unk_90[param1] %= (FX32_ONE * (21 * 32));
    param0->unk_A8[param1] = 21 - (((param0->unk_90[param1]) / FX32_ONE) / 32);
}

fx32 ov101_021D4024(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2)
{
    fx32 v0;

    v0 = param0->unk_90[param1] % (FX32_ONE * 32);

    if (v0) {
        if (v0 < param2) {
            param2 = v0;
        }

        ov101_021D3FE8(param0, param1, param2);
        v0 = param0->unk_90[param1] % (FX32_ONE * 32);
    }

    return v0;
}

u32 ov101_021D405C(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ((u32)LCRNG_Next()) % 100;
    return v0;
}

int ov101_021D406C(u32 param0, u32 *param1)
{
    u32 v0 = *param1;

    (*param1) -= param0;

    if ((int)(*param1) < 0) {
        (*param1) = 0;
    }

    if (v0 < param0) {
        return 1;
    }

    return 0;
}

int ov101_021D4084(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D405C(param0);
    u32 v1 = Unk_ov101_021D9520[param0->unk_88];

    if (v1 > v0) {
        return 1;
    }

    return 0;
}

int ov101_021D40A8(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_74 = 0;

    if (ov101_021D4084(param0) == 1) {
        u32 v0 = ov101_021D405C(param0);
        const UnkStruct_ov101_021D95C8 *v1 = &Unk_ov101_021D95C8[param0->unk_88];

        param0->unk_470++;

        if (ov101_021D406C(v1->unk_00.unk_00, &v0)) {
            param0->unk_74 |= (1 << 3);
            param0->unk_4A0++;
            return 1;
        }

        if (ov101_021D406C(v1->unk_00.unk_02, &v0)) {
            param0->unk_74 |= (1 << 2);
            param0->unk_49C++;
            return 1;
        }

        if (ov101_021D406C(v1->unk_04.unk_00, &v0)) {
            param0->unk_74 |= (1 << 7);
            param0->unk_4B0++;
            return 1;
        }

        if (ov101_021D406C(v1->unk_04.unk_02, &v0)) {
            param0->unk_74 |= (1 << 6);
            param0->unk_4AC++;
            return 1;
        }

        if (ov101_021D406C(v1->unk_08.unk_00, &v0)) {
            param0->unk_74 |= (1 << 5);
            param0->unk_4A8++;
            return 1;
        }

        if (ov101_021D406C(v1->unk_08.unk_02, &v0)) {
            param0->unk_74 |= (1 << 4);
            param0->unk_4A4++;
            return 1;
        }

        if (ov101_021D406C(v1->unk_0C.unk_00, &v0)) {
            param0->unk_74 |= (1 << 1);
            param0->unk_498++;
            return 1;
        }

        param0->unk_74 |= (1 << 0);
        param0->unk_494++;

        return 1;
    }

    return 0;
}

int ov101_021D41EC(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D405C(param0);
    u32 v1 = Unk_ov101_021D94D8[param0->unk_88];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

void ov101_021D4210(UnkStruct_ov101_021D13C8 *param0)
{
    int v0;
    u32 v1 = ov101_021D405C(param0);
    const UnkStruct_ov101_021D9934 *v2 = Unk_ov101_021D9934[param0->unk_88];

    for (v0 = 0; v0 < UnkEnum_ov101_021D9934_06; v0++) {
        if (ov101_021D406C(v2[v0].unk_00, &v1) == 1) {
            param0->unk_50 = v2[v0].unk_04;
            param0->unk_4C = v2[v0].unk_08;
            param0->unk_18 = Unk_ov101_021D9568[param0->unk_50];

            switch (param0->unk_4C) {
            case UnkEnum_ov101_021D9934_1_00:
                param0->unk_478++;
                break;
            case UnkEnum_ov101_021D9934_1_01:
                param0->unk_47C++;
                break;
            case UnkEnum_ov101_021D9934_1_02:
                param0->unk_480++;
                break;
            }

            return;
        }
    }

    v0--;

    param0->unk_50 = v2[v0].unk_04;
    param0->unk_4C = v2[v0].unk_08;
    param0->unk_18 = Unk_ov101_021D9568[param0->unk_50];

    GF_ASSERT(FALSE);
}

void ov101_021D42D0(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = 0, v1 = ov101_021D405C(param0);
    const UnkStruct_ov101_021D9784 *v2 = Unk_ov101_021D9784[param0->unk_88][param0->unk_4C];

    do {
        if (ov101_021D406C(v2[v0].unk_00, &v1) == 1) {
            param0->unk_13C.unk_1C = v2[v0].unk_04;

            switch (param0->unk_13C.unk_1C) {
            case UnkEnum_ov101_021D6764_00:
                param0->unk_488++;
                break;
            case UnkEnum_ov101_021D6764_01:
                param0->unk_484++;
                break;
            case UnkEnum_ov101_021D6764_02:
                param0->unk_48C++;
                break;
            }

            return;
        }

        v0++;
    } while (v0 < UnkEnum_ov101_021D6764_03);

    param0->unk_13C.unk_1C = UnkEnum_ov101_021D6764_01;
    GF_ASSERT(FALSE);
}

int ov101_021D4370(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = Unk_ov101_021D9538[param0->unk_88];
    u32 v1 = ov101_021D405C(param0);

    if (v1 < v0) {
        return 1;
    }

    return 0;
}

void ov101_021D4394(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0;
    const u32 *v1 = Unk_ov101_021D9628[param0->unk_88];
    u32 v2 = ov101_021D405C(param0);

    param0->unk_74 = 0;

    if (ov101_021D4370(param0) == 0) {
        param0->unk_474++;

        switch (param0->unk_50) {
        case UnkEnum_ov101_021D9934_00:
        case UnkEnum_ov101_021D9934_01:
        case UnkEnum_ov101_021D9934_02:
            param0->unk_74 |= (1 << 9);
            param0->unk_4B8++;
            return;
        case UnkEnum_ov101_021D9934_03:
        case UnkEnum_ov101_021D9934_04:
        case UnkEnum_ov101_021D9934_05:
            param0->unk_74 |= (1 << 8);
            param0->unk_4B4++;
            return;
        }

        GF_ASSERT(FALSE);
        param0->unk_74 |= (1 << 9);
        return;
    }

    if (ov101_021D406C(v1[0], &v2) == 1) {
        param0->unk_74 |= (1 << 2);
        param0->unk_49C++;
        return;
    }

    if (ov101_021D406C(v1[1], &v2) == 1) {
        param0->unk_74 |= (1 << 6);
        param0->unk_4AC++;
        return;
    }

    if (ov101_021D406C(v1[1], &v2) == 1) {
        param0->unk_74 |= (1 << 4);
        param0->unk_4A4++;
        return;
    }

    param0->unk_74 = (1 << 0);
    param0->unk_494++;
}

int ov101_021D44A0(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D405C(param0);
    u32 v1 = Unk_ov101_021D9580[param0->unk_88];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

int ov101_021D44C4(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D405C(param0);
    u32 v1 = Unk_ov101_021D9508[param0->unk_88];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

int ov101_021D44E8(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = param0->unk_18;
    u32 v1 = ov101_021D405C(param0);

    if (v1 < v0) {
        return 1;
    }

    return 0;
}

void ov101_021D44FC(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = param0->unk_18;
    u32 v1 = ov101_021D405C(param0);
    const u32 *v2 = Unk_ov101_021D9598[param0->unk_88];

    if (param0->unk_28 == 2) {
        v0 -= 10;
    } else {
        if (ov101_021D406C(v2[0], &v1) == 1) {
            v0 -= 10;
        } else if (ov101_021D406C(v2[1], &v1) == 1) {
            v0 -= 5;
        }
    }

    if ((int)v0 < 0) {
        v0 = 0;
    }

    param0->unk_18 = v0;
}

UnkEnum_ov101_021D4550 ov101_021D4550(UnkStruct_ov101_021D13C8 *param0)
{
    int v0;
    u32 v1 = param0->unk_18;
    u32 v2 = ov101_021D405C(param0);
    const UnkStruct_ov101_021D9AE4 *v3 = Unk_ov101_021D9AE4[param0->unk_88];

    for (v0 = 0; v0 < UnkEnum_ov101_021D9AE4_09; v0++) {
        if (v1 >= v3[v0].unk_00) {
            if (ov101_021D406C(v3[v0].unk_04, &v2) == 1) {
                return UnkEnum_ov101_021D4550_01;
            }

            if (ov101_021D406C(v3[v0].unk_08, &v2) == 1) {
                return UnkEnum_ov101_021D4550_00;
            }

            return UnkEnum_ov101_021D4550_02;
        }
    }

    GF_ASSERT(FALSE);
    return UnkEnum_ov101_021D4550_00;
}

void ov101_021D45B0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_34 = LCRNG_Next() % 6;
}

void ov101_021D45C4(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D4714 *v0 = &param0->unk_120;

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;
    v0->unk_10 = SysTask_Start(ov101_021D4614, v0, 138);
}

void ov101_021D45E8(UnkStruct_ov101_021D13C8 *param0)
{
    SysTask_Done(param0->unk_120.unk_10);
}

void ov101_021D45F8(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_120.unk_04 = 0;
    param0->unk_120.unk_08 = 0;
    param0->unk_120.unk_00 = 1;
}

int ov101_021D460C(UnkStruct_ov101_021D13C8 *param0)
{
    return param0->unk_120.unk_04;
}

void ov101_021D4614(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D4714 *v1 = param1;
    UnkStruct_ov101_021D13C8 *v2 = v1->unk_0C;

    switch (v1->unk_00) {
    case 0:
        break;
    case 1:
        ov101_021D4714(v1);
        v1->unk_00++;
        break;
    case 2:
        if (((v1->unk_14 != NULL) && (ov101_021D505C(v1->unk_14) != 1)) || ((v1->unk_18 != NULL) && (ov101_021D505C(v1->unk_18) != 1))) {
            break;
        }

        v1->unk_00++;
    case 3:
        if (ov101_021D55F8(PAD_BUTTON_X) || (v2->unk_64 == 0)) {
            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);
            v2->unk_60 += v2->unk_64;

            if (v2->unk_60 >= 50000) {
                v2->unk_60 = 50000;
            }

            if (v2->unk_08 == 1) {
                v2->unk_14 += v2->unk_64;
            }

            v2->unk_64 = 0;

            if (v1->unk_14 != NULL) {
                OverworldAnimManager_Finish(v1->unk_14);
                v1->unk_14 = NULL;
            }

            if (v1->unk_18 != NULL) {
                OverworldAnimManager_Finish(v1->unk_18);
                v1->unk_18 = NULL;
            }

            v1->unk_04 = 1;
            v1->unk_00 = 0;

            return;
        }

        v0 = 0x3;

        if (gSystem.heldKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            v0 = 0x1;
        }

        v1->unk_08++;

        if ((v1->unk_08 & v0) == 0) {
            v2->unk_64--;
            v2->unk_60++;

            if (v2->unk_60 >= 50000) {
                v2->unk_60 = 50000;
            }

            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);

            if (v2->unk_08 == 1) {
                v2->unk_14++;
            }
        }
    }
}

void ov101_021D4714(UnkStruct_ov101_021D4714 *param0)
{
    int v0;
    UnkStruct_ov101_021D13C8 *v1 = param0->unk_0C;
    u32 v2 = v1->unk_48;

    GF_ASSERT(v2 != 0);

    for (v0 = 0; v0 < UnkEnum_ov101_021D4F58_05; v0++, v2 >>= 1) {
        if (v2 & 0x1) {
            if (param0->unk_14 == NULL) {
                param0->unk_14 = ov101_021D5028(v1, v0, v1->unk_64);
            } else if (param0->unk_18 == NULL) {
                param0->unk_18 = ov101_021D5028(v1, v0, v1->unk_64);
            } else {
                GF_ASSERT(FALSE);
            }
        }
    }
}

void ov101_021D4764(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_20 = param0;
    v0->unk_24 = SysTask_Start(ov101_021D4824, v0, 132);
}

void ov101_021D4788(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;
    SysTask_Done(v0->unk_24);
}

void ov101_021D4798(UnkStruct_ov101_021D13C8 *param0, u32 param1)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;

    v0->unk_00 = param1;
    v0->unk_04 = 0;
    v0->unk_08 = 0;
    v0->unk_10 = 0;
}

int ov101_021D47AC(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;
    return v0->unk_08;
}

void ov101_021D47B4(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_13C.unk_0C = 0;
    param0->unk_13C.unk_38 = ov101_021D7228(param0);
    param0->unk_13C.unk_3C = ov101_021D73B4(param0);
    param0->unk_13C.unk_40 = ov101_021D7550(param0);
    param0->unk_13C.unk_44 = ov101_021D76B4(param0);
}

void ov101_021D47F0(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_13C.unk_0C = 1;

    OverworldAnimManager_Finish(param0->unk_13C.unk_38);
    OverworldAnimManager_Finish(param0->unk_13C.unk_3C);
    OverworldAnimManager_Finish(param0->unk_13C.unk_40);
    OverworldAnimManager_Finish(param0->unk_13C.unk_44);
}

void ov101_021D4824(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D4764 *v1 = param1;

    int (*const *v2)(UnkStruct_ov101_021D4764 *);

    do {
        v2 = Unk_ov101_021D8774[v1->unk_00];
        v0 = v2[v1->unk_04](v1);
    } while (v0 == 1);
}

int ov101_021D4844(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_28 = ov101_021D5D58(param0->unk_20, param0->unk_18);
    param0->unk_04++;

    return 0;
}

int ov101_021D485C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 0) {
        return 0;
    }

    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_01);
    param0->unk_04++;

    return 0;
}

int ov101_021D4880(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 0) {
        return 0;
    }

    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_05);
    param0->unk_08 = 1;
    param0->unk_04++;

    return 0;
}

int ov101_021D48A8(UnkStruct_ov101_021D4764 *param0)
{
    return 0;
}

extern int (*const Unk_ov101_021D8648[1])(UnkStruct_ov101_021D4764 *);

extern int (*const Unk_ov101_021D8690[4])(UnkStruct_ov101_021D4764 *);

int ov101_021D48AC(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
    param0->unk_04++;
    return 0;
}

int ov101_021D48C4(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

extern int (*const Unk_ov101_021D8678[3])(UnkStruct_ov101_021D4764 *work);

int ov101_021D48E8(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_02);
    param0->unk_04++;
    return 0;
}

int ov101_021D4900(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        param0->unk_2C = ov101_021D6484(param0->unk_20);
        param0->unk_30 = ov101_021D6764(param0->unk_20, param0->unk_1C);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D492C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_01);
        ov101_021D5DA4(param0->unk_28, 1);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D4954(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

extern int (*const Unk_ov101_021D8714[5])(UnkStruct_ov101_021D4764 *);

int ov101_021D4978(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_2C = ov101_021D6484(param0->unk_20);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_04++;
    return 0;
}

int ov101_021D4998(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_30);
        OverworldAnimManager_Finish(param0->unk_2C);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D49CC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D49EC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

extern int (*const Unk_ov101_021D86EC[5])(UnkStruct_ov101_021D4764 *);

int ov101_021D4A10(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
    param0->unk_34 = ov101_021D6DF0(param0->unk_20);
    param0->unk_10 = 0;
    param0->unk_04++;
    return 0;
}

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
