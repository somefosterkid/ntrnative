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

int ov101_021D4A5C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D6E1C(param0->unk_34) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
        OverworldAnimManager_Finish(param0->unk_34);
        param0->unk_04++;
        param0->unk_10 = 0;
        param0->unk_08 = 1;
    }

    return 0;
}

extern int (*const Unk_ov101_021D86A0[4])(UnkStruct_ov101_021D4764 *);

int ov101_021D4A8C(UnkStruct_ov101_021D4764 *param0)
{
    const UnkStruct_ov101_021D87A8 *v0 = &Unk_ov101_021D87A8[param0->unk_20->unk_34];

    param0->unk_04++;
    param0->unk_14 = 0;

    ov101_021D679C(param0->unk_30, v0->unk_0C[param0->unk_14]);

    return 0;
}

int ov101_021D4AB8(UnkStruct_ov101_021D4764 *param0)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        if (param0->unk_20->unk_7C[v0] != 1) {
            v1++;
        }
    }

    if ((param0->unk_14 < 2) && (param0->unk_14 != v1)) {
        const UnkStruct_ov101_021D87A8 *v2 = &Unk_ov101_021D87A8[param0->unk_20->unk_34];

        param0->unk_14 = v1;
        ov101_021D679C(param0->unk_30, v2->unk_0C[param0->unk_14]);
    }

    return 0;
}

extern int (*const Unk_ov101_021D8684[3])(UnkStruct_ov101_021D4764 *);

int ov101_021D4AFC(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
    param0->unk_04++;
    return 0;
}

extern int (*const Unk_ov101_021D8654[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4B14(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D47F0(param0->unk_20);
    param0->unk_2C = ov101_021D6484(param0->unk_20);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_04++;
    return 0;
}

int ov101_021D4B38(UnkStruct_ov101_021D4764 *param0)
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

int ov101_021D4B6C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        ov101_021D72D4(param0->unk_20);
        ov101_021D7460(param0->unk_20);
        ov101_021D77E4(param0->unk_20, UnkEnum_ov101_021D77E4_00);
        ov101_021D77E4(param0->unk_20, UnkEnum_ov101_021D77E4_01);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D4BA0(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 45) {
        param0->unk_10 = 0;
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D4BC4(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

extern int (*const Unk_ov101_021D8728[6])(UnkStruct_ov101_021D4764 *);

int ov101_021D4BE8(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_04);
    param0->unk_08 = 1;
    param0->unk_04++;
    return 0;
}

extern int (*const Unk_ov101_021D8664[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4C04(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_08);
    param0->unk_08 = 1;
    param0->unk_04++;
    return 0;
}

extern int (*const Unk_ov101_021D865C[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4C20(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_06);
    param0->unk_04++;
    param0->unk_08 = 1;
    return 0;
}

extern int (*const Unk_ov101_021D864C[2])(UnkStruct_ov101_021D4764 *);

int ov101_021D4C3C(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_2C = ov101_021D6484(param0->unk_20);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_0C = 1;
    param0->unk_04++;
    return 0;
}

int ov101_021D4C60(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        OverworldAnimManager_Finish(param0->unk_30);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_10 = 0;
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D4C98(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 30) {
        param0->unk_10 = 0;
        param0->unk_04++;
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_02);
    }

    return 0;
}

int ov101_021D4CBC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        param0->unk_2C = ov101_021D6484(param0->unk_20);
        param0->unk_30 = ov101_021D6764(param0->unk_20, param0->unk_1C);
        param0->unk_0C = 0;
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D4CEC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_01);
        ov101_021D5DA4(param0->unk_28, 1);
        param0->unk_04++;
    }

    return 0;
}

int ov101_021D4D14(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

extern int (*const Unk_ov101_021D8758[7])(UnkStruct_ov101_021D4764 *);

extern int (*const *const Unk_ov101_021D8774[13])(UnkStruct_ov101_021D4764 *);

void ov101_021D4D38(UnkStruct_ov101_021D13C8 *param0)
{
    void *v0;
    NNSG2dPaletteData *v1;
    UnkStruct_ov101_021D4F58 *v2 = &param0->unk_184;

    v2->unk_00 = param0;
    v0 = ov101_021D19E4(param0, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &v1);

    ov101_021D4EA8(v1, 0x1, v2->unk_04);
    ov101_021D4EA8(v1, 0x2, v2->unk_A4[UnkEnum_ov101_021D4F58_00]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[UnkEnum_ov101_021D4F58_01]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[UnkEnum_ov101_021D4F58_02]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[UnkEnum_ov101_021D4F58_03]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[UnkEnum_ov101_021D4F58_04]);

    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 5, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_24);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 6, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_44);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 7, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_64);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 74, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_00]);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 75, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_01]);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_02]);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 76, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_03]);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_04]);
    Heap_Free(v0);
}

void ov101_021D4EA4(UnkStruct_ov101_021D13C8 *param0)
{
    return;
}

void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2)
{
    int v0;
    u16 *v1 = param0->pRawData;

    v1 = &v1[param1 * 16];

    for (v0 = 0; v0 < 16; v0++) {
        param2[v0] = v1[v0];
    }
}

void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3)
{
    const UnkStruct_ov101_021D4EC0 *v0 = (UnkStruct_ov101_021D4EC0 *)&param0;
    const UnkStruct_ov101_021D4EC0 *v1 = (UnkStruct_ov101_021D4EC0 *)&param1;

    if (param2 > 16) {
        param2 = 16;
    }

    (*param3) = (v0->unk_00_0 + ((v1->unk_00_0 - v0->unk_00_0) * param2 >> 4)) | ((v0->unk_00_5 + ((v1->unk_00_5 - v0->unk_00_5) * param2 >> 4)) << 5) | ((v0->unk_00_10 + ((v1->unk_00_10 - v0->unk_00_10) * param2 >> 4)) << 10);
}

void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3)
{
    int v0 = 0;

    do {
        ov101_021D4EC0(param0[v0], param1[v0], param2, &param3[v0]);
        v0++;
    } while (v0 < 16);
}

void ov101_021D4F40(UnkStruct_ov101_021D13C8 *param0, u32 param1, int param2, u16 *param3)
{
    Bg_LoadPalette(param1, param3, PALETTE_SIZE_BYTES, PLTT_OFFSET(param2));
}

extern int Unk_ov101_021D9E60[UnkEnum_ov101_021D4F58_05];

void ov101_021D4F58(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1)
{
    UnkStruct_ov101_021D4F58 *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];

    ov101_021D4F40(param0, 1, v1, v0->unk_A4[param1]);
}

void ov101_021D4F78(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1)
{
    UnkStruct_ov101_021D4F58 *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 10, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

void ov101_021D4FB8(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1)
{
    UnkStruct_ov101_021D4F58 *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 12, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

void ov101_021D4FF8(UnkStruct_ov101_021D13C8 *param0)
{
    int v0 = UnkEnum_ov101_021D4F58_00;

    do {
        ov101_021D4F58(param0, v0);
        v0++;
    } while (v0 < UnkEnum_ov101_021D4F58_05);
}

void ov101_021D5010(UnkStruct_ov101_021D13C8 *param0)
{
    int v0 = UnkEnum_ov101_021D4F58_00;

    do {
        ov101_021D4F78(param0, v0);
        v0++;
    } while (v0 < UnkEnum_ov101_021D4F58_05);
}

extern const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

OverworldAnimManager *ov101_021D5028(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D4F58 param1, u32 param2)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    UnkStruct_ov101_021D5068 v2;

    v2.unk_00 = param1;
    v2.unk_04 = param2;
    v2.unk_08 = param0;

    v0 = OverworldAnimManagerList_InitManager(param0->unk_44C, &Unk_ov101_021D86B0, &v1, 0, &v2, 143);

    return v0;
}

int ov101_021D505C(OverworldAnimManager *param0)
{
    UnkStruct_ov101_021D505C *v0 = OverworldAnimManager_GetFuncsContext(param0);
    return v0->unk_0C;
}

int ov101_021D5068(OverworldAnimManager *param0, void *param1)
{
    const UnkStruct_ov101_021D5068 *v0;
    UnkStruct_ov101_021D505C *v1 = param1;

    v0 = (const UnkStruct_ov101_021D5068 *)OverworldAnimManager_GetUserData(param0);
    v1->unk_1C = v0->unk_08;
    v1->unk_10 = v0->unk_00;
    v1->unk_14 = v0->unk_04;
    v1->unk_20 = &v1->unk_1C->unk_184;

    return 1;
}

void ov101_021D508C(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D505C *v0 = param1;
    ov101_021D4F58(v0->unk_1C, v0->unk_10);
}

void ov101_021D5098(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D505C *v1 = param1;
    int v2 = Unk_ov101_021D9E60[v1->unk_10];
    u16 *v3 = v1->unk_20->unk_1E4[v1->unk_10];
    const u16 *v4 = v1->unk_20->unk_A4[v1->unk_10];
    const u16 *v5 = v1->unk_20->unk_144[v1->unk_10];

    switch (v1->unk_00) {
    case 0:
        v1->unk_18 += 0x4000;

        if (v1->unk_18 > (FX32_ONE * 16)) {
            v1->unk_18 = (FX32_ONE * 16);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 16) {
            v1->unk_00++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 1:
        v1->unk_18 -= 0x4000;

        if (v1->unk_18 < (FX32_ONE * 0)) {
            v1->unk_18 = (FX32_ONE * 0);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 0) {
            v1->unk_04++;

            if (v1->unk_04 >= 4) {
                if (v1->unk_14) {
                    v1->unk_00++;
                    v1->unk_0C = 1;
                } else {
                    v1->unk_00 = 4;
                    v1->unk_0C = 1;
                }
            } else {
                v1->unk_00--;
            }
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 2:
        v1->unk_18 += 0x8000;

        if (v1->unk_18 > (FX32_ONE * 16)) {
            v1->unk_18 = (FX32_ONE * 16);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 16) {
            v1->unk_00++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 3:
        v1->unk_18 -= 0x8000;

        if (v1->unk_18 < (FX32_ONE * 0)) {
            v1->unk_18 = (FX32_ONE * 0);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 0) {
            v1->unk_00--;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 4:
        break;
    }
}

extern const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

extern const OverworldAnimManagerFuncs Unk_ov101_021D8700;

void ov101_021D5200(UnkStruct_ov101_021D13C8 *param0)
{
    VecFx32 v0 = { 0, 0, 0 };

    GF_ASSERT(param0->unk_120.unk_14 == NULL);
    param0->unk_120.unk_14 = OverworldAnimManagerList_InitManager(param0->unk_44C, &Unk_ov101_021D8700, &v0, 0, param0, 143);
}

void ov101_021D5244(UnkStruct_ov101_021D13C8 *param0)
{
    if (param0->unk_120.unk_14 != NULL) {
        OverworldAnimManager_Finish(param0->unk_120.unk_14);
        param0->unk_120.unk_14 = NULL;
    }

    ov101_021D4FF8(param0);
}

#define LB_WAIT_DATA(wait) (1 << 5), (FX32_ONE * (wait)), 0, 0

extern const UnkStruct_ov101_021D8938 Unk_ov101_021D8938[82];

void ov101_021D5268(UnkStruct_ov101_021D5388 *param0)
{
    u32 v0;
    int v1, v2, v3;
    u16 *v4;
    const u16 *v5, *v6;
    const UnkStruct_ov101_021D8938 *v7 = &Unk_ov101_021D8938[param0->unk_04];

    for (v1 = 0, v2 = 1, v0 = (1 << 0); v0 <= (1 << 4); v1++, v0 <<= 1) {
        if (v7->unk_00 & v0) {
            if (param0->unk_08 == 0) {
                param0->unk_14[v1] = v7->unk_04;
                v2 = 0;
            } else {
                if (v7->unk_04 < v7->unk_08) {
                    param0->unk_14[v1] += v7->unk_0C;

                    if (param0->unk_14[v1] >= v7->unk_08) {
                        param0->unk_14[v1] = v7->unk_08;
                    } else {
                        v2 = 0;
                    }
                } else {
                    param0->unk_14[v1] -= v7->unk_0C;

                    if (param0->unk_14[v1] <= v7->unk_08) {
                        param0->unk_14[v1] = v7->unk_08;
                    } else {
                        v2 = 0;
                    }
                }
            }

            v3 = Unk_ov101_021D9E60[v1];
            v5 = param0->unk_2C->unk_A4[v1];
            v6 = param0->unk_2C->unk_144[v1];
            v4 = param0->unk_2C->unk_1E4[v1];

            ov101_021D4F18(v5, v6, ((param0->unk_14[v1]) / FX32_ONE), v4);
            ov101_021D4F40(param0->unk_28, 1, v3, v4);
        }
    }

    for (; v0 <= (1 << 5); v0 <<= 1) {
        if (v7->unk_00 & (1 << 5)) {
            param0->unk_0C += FX32_ONE;

            if (param0->unk_0C >= v7->unk_04) {
                param0->unk_0C = 0;
            } else {
                v2 = 0;
            }
        }
    }

    param0->unk_08 = 1;

    if (v2 == 1) {
        param0->unk_08 = 0;
        param0->unk_04++;
        v7 = &Unk_ov101_021D8938[param0->unk_04];

        if (v7->unk_00 == (1 << 6)) {
            param0->unk_04 = (int)v7->unk_04;
            param0->unk_04 = 0;
        }
    }
}

int ov101_021D5388(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5388 *v0 = param1;

    v0->unk_28 = (UnkStruct_ov101_021D13C8 *)OverworldAnimManager_GetUserData(param0);
    v0->unk_2C = &v0->unk_28->unk_184;

    return 1;
}

void ov101_021D53A0(OverworldAnimManager *param0, void *param1)
{
    return;
}

void ov101_021D53A4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5388 *v0 = param1;
    ov101_021D5268(v0);
}

extern const OverworldAnimManagerFuncs Unk_ov101_021D8700;

void ov101_021D53B0(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D542C, v0, 143);
}

void ov101_021D53D4(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D548C, v0, 143);
}

void ov101_021D53F8(UnkStruct_ov101_021D13C8 *param0, int param1)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_08 = param1;
    v0->unk_04 = (FX32_ONE * 8);
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D54EC, v0, 143);
    Sound_PlayEffect(SEQ_SE_DP_025_sseq);
}

void ov101_021D542C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    UnkStruct_ov101_021D4F58 *v1 = &v0->unk_0C->unk_184;
    const u16 *v2 = v1->unk_04;
    const u16 *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    u16 v5;

    v0->unk_04 += 0x800;
    v5 = ((v0->unk_04) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    ov101_021D4F18(v2, v3, v5, v4);
    ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

    if ((v5 == 16) || (v0->unk_0C->unk_00 == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

void ov101_021D548C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    UnkStruct_ov101_021D4F58 *v1 = &v0->unk_0C->unk_184;
    const u16 *v2 = v1->unk_24;
    const u16 *v3 = v1->unk_04;
    u16 *v4 = v1->unk_84;
    u16 v5;

    v0->unk_04 += 0x800;
    v5 = ((v0->unk_04) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    ov101_021D4F18(v2, v3, v5, v4);
    ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

    if ((v5 == 16) || (v0->unk_0C->unk_00 == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

void ov101_021D54EC(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    UnkStruct_ov101_021D4F58 *v1 = &v0->unk_0C->unk_184;
    const u16 *v2, *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    int v5;

    if (v0->unk_0C->unk_00 == 63) {
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }

    if (v0->unk_08 == 0) {
        v2 = v1->unk_44;
    } else {
        v2 = v1->unk_64;
    }

    switch (v0->unk_00) {
    case 0:
        v0->unk_04 += 0x1000;
        v5 = ((v0->unk_04) / FX32_ONE);

        if (v5 > 16) {
            v5 = 16;
            v0->unk_00++;
        }

        ov101_021D4F18(v3, v2, v5, v4);
        ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);
        break;
    case 1:
        v0->unk_04 -= 0x400;
        v5 = ((v0->unk_04) / FX32_ONE);

        if (v5 < 0) {
            v5 = 0;
        }

        ov101_021D4F18(v3, v2, v5, v4);
        ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

        if (v5 == 0) {
            Heap_Free(v0);
            SysTask_Done(param0);
        }
    }
}

UnkEnum_ov101_021D9688 ov101_021D55A4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, int param2)
{
    int v0 = (param0->unk_A8[param1] + param2) % 21;

    if (v0 < 0) {
        v0 = 21 + v0;
    }

    return Unk_ov101_021D9688[param1][v0];
}

UnkEnum_ov101_021D9688 ov101_021D55D4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1, int param2)
{
    int v0 = 0;

    if (param0->unk_90[param1] % (FX32_ONE * 32)) {
        v0--;
    }

    return ov101_021D55A4(param0, param1, param2 + v0);
}

int ov101_021D55F8(u32 param0)
{
    u32 v0 = gSystem.pressedKeys & param0;

    if (v0 == param0) {
        return 2;
    }

    if (v0 & param0) {
        return 1;
    }

    return 0;
}

UnkEnum_ov101_021D9688 ov101_021D5618(u32 param0)
{
    if (param0 & ((1 << 0) | (1 << 1))) {
        return 2;
    }

    if (param0 & ((1 << 2) | (1 << 3))) {
        return 3;
    }

    if (param0 & ((1 << 4) | (1 << 5))) {
        return 4;
    }

    if (param0 & ((1 << 6) | (1 << 7))) {
        return 5;
    }

    if (param0 & (1 << 8)) {
        return 1;
    }

    if (param0 & (1 << 9)) {
        return 0;
    }

    return 6;
}

UnkEnum_ov101_021D9688 ov101_021D5660(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 1);
    u32 v1 = ov101_021D55D4(param0, 1, 1);
    u32 v2 = ov101_021D55D4(param0, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

UnkEnum_ov101_021D9688 ov101_021D5698(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 2);
    u32 v1 = ov101_021D55D4(param0, 1, 2);
    u32 v2 = ov101_021D55D4(param0, 2, 2);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

UnkEnum_ov101_021D9688 ov101_021D56D0(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 3);
    u32 v1 = ov101_021D55D4(param0, 1, 3);
    u32 v2 = ov101_021D55D4(param0, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

UnkEnum_ov101_021D9688 ov101_021D5708(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 1);
    u32 v1 = ov101_021D55D4(param0, 1, 2);
    u32 v2 = ov101_021D55D4(param0, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

UnkEnum_ov101_021D9688 ov101_021D5740(UnkStruct_ov101_021D13C8 *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 3);
    u32 v1 = ov101_021D55D4(param0, 1, 2);
    u32 v2 = ov101_021D55D4(param0, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

UnkEnum_ov101_021D9688 ov101_021D5778(UnkStruct_ov101_021D13C8 *param0, u32 param1, u32 *param2)
{
    u32 v0, v1;

    *param2 = 0;

    v1 = 6;
    v0 = ov101_021D5660(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 1);
    }

    v0 = ov101_021D5698(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 0);
    }

    v0 = ov101_021D56D0(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 2);
    }

    v0 = ov101_021D5708(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 3);
    }

    v0 = ov101_021D5740(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 4);
    }

    return v1;
}

UnkEnum_ov101_021D9688 ov101_021D57EC(UnkStruct_ov101_021D13C8 *param0, u32 param1, u32 *param2)
{
    u32 v0;

    *param2 = 0;
    v0 = ov101_021D5698(param0);

    if (v0 != 6) {
        GF_ASSERT(v0 == 2);
        *param2 |= (1 << 0);
    }

    return v0;
}

UnkEnum_ov101_021D5814 ov101_021D5814(u32 param0)
{
    if (param0 & ((1 << 0) | (1 << 1))) {
        return UnkEnum_ov101_021D5814_01;
    }

    if (param0 & ((1 << 2) | (1 << 3))) {
        return UnkEnum_ov101_021D5814_00;
    }

    if (param0 & ((1 << 4) | (1 << 5))) {
        return UnkEnum_ov101_021D5814_02;
    }

    if (param0 & ((1 << 6) | (1 << 7))) {
        return UnkEnum_ov101_021D5814_03;
    }

    GF_ASSERT(FALSE);
    return UnkEnum_ov101_021D5814_04;
}

void ov101_021D5848(UnkStruct_ov101_021D13C8 *param0)
{
    int v0 = 0;

    do {
        param0->unk_54[v0] = 0;
        v0++;
    } while (v0 < 3);
}

void ov101_021D5858(UnkStruct_ov101_021D13C8 *param0, u32 param1)
{
    int v0 = 0;

    do {
        if (param0->unk_54[v0] == 0) {
            break;
        }

        v0++;
    } while (v0 < 3);

    GF_ASSERT(v0 < 3);
    param0->unk_54[v0] = param1;
}

int ov101_021D5880(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D58C0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D58F4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

void ov101_021D5938(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D2BDC param1);

u32 ov101_021D597C(UnkStruct_ov101_021D13C8 *param0);

extern const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6];

extern const int Unk_ov101_021D8740[3][2];
