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

int (*const Unk_ov101_021D8838[64])(UnkStruct_ov101_021D13C8 *) = {
    ov101_021D1AD0,
    ov101_021D1B40,
    ov101_021D1B9C,
    ov101_021D1BD0,
    ov101_021D1C9C,
    ov101_021D1CBC,
    ov101_021D1DB4,
    ov101_021D1DEC,
    ov101_021D1E54,
    ov101_021D1E68,
    ov101_021D1E84,
    ov101_021D1E9C,
    ov101_021D1EBC,
    ov101_021D1EEC,
    ov101_021D1F34,
    ov101_021D1F54,
    ov101_021D1FA0,
    ov101_021D1FC8,
    ov101_021D1FF4,
    ov101_021D200C,
    ov101_021D203C,
    ov101_021D2088,
    ov101_021D20B0,
    ov101_021D20FC,
    ov101_021D2114,
    ov101_021D212C,
    ov101_021D2198,
    ov101_021D21F4,
    ov101_021D2228,
    ov101_021D22D0,
    ov101_021D22F0,
    ov101_021D23E8,
    ov101_021D2420,
    ov101_021D2464,
    ov101_021D2480,
    ov101_021D24A0,
    ov101_021D24D0,
    ov101_021D24F0,
    ov101_021D2510,
    ov101_021D254C,
    ov101_021D2598,
    ov101_021D25C4,
    ov101_021D25DC,
    ov101_021D2628,
    ov101_021D269C,
    ov101_021D2704,
    ov101_021D2738,
    ov101_021D2828,
    ov101_021D2850,
    ov101_021D2950,
    ov101_021D2988,
    ov101_021D29C0,
    ov101_021D29E4,
    ov101_021D2A18,
    ov101_021D2A44,
    ov101_021D2A78,
    ov101_021D2AC8,
    ov101_021D2AE0,
    ov101_021D2AF8,
    ov101_021D2B28,
    ov101_021D2B3C,
    ov101_021D2B50,
    ov101_021D2B64,
    ov101_021D2B80
};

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

const UnkStruct_ov101_021D8938 Unk_ov101_021D8938[] = {
    { LB_WAIT_DATA(30) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 6), 1, 0, 0 },
};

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

const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6] = {
    {
        { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
        { UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_07 },
    },
    {
        { PAD_BUTTON_Y, PAD_BUTTON_A, PAD_BUTTON_B },
        { UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_05 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_Y, PAD_BUTTON_A },
        { UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_07 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_Y },
        { UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_06 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_Y, PAD_BUTTON_B },
        { UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_05 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_Y },
        { UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_06 },
    },
};

extern const int Unk_ov101_021D8740[3][2];
