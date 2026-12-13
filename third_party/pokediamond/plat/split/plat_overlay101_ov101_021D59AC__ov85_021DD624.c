#include "overlay101/ov101_021D59AC.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D8544.h"
#include "overlay101/struct_ov101_021D93D4.h"

#include "enums.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct {
    UnkEnum_ov101_021D5D90 unk_00;
    u32 unk_04;
    u32 unk_08;
    vu32 unk_0C;
    UnkEnum_ov101_021D5814 unk_10;
    VecFx32 unk_14;
    VecFx32 unk_20;
    u32 unk_2C;
    u32 unk_30;
    int unk_34;
    UnkStruct_ov101_021D13C8 *unk_38;
    UnkStruct_ov101_021D8544 unk_3C;
} UnkStruct_ov101_021D630C;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    fx32 unk_04;
    UnkEnum_ov101_021D2BDC unk_08;
} UnkStruct_ov101_021D5A0C;

typedef struct {
    UnkStruct_ov101_021D5A0C unk_00;
    UnkStruct_ov101_021D8544 unk_0C;
} UnkStruct_ov101_021D5A64;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    u32 unk_04;
    u32 unk_08;
    UnkStruct_ov101_021D8544 unk_0C;
} UnkStruct_ov101_021D5B9C;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    u32 unk_04;
    u32 unk_08;
    UnkStruct_ov101_021D8544 unk_0C;
} UnkStruct_ov101_021D5CD4;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    vu32 unk_0C;
    UnkStruct_ov101_021D13C8 *unk_10;
    UnkStruct_ov101_021D8544 unk_14;
} UnkStruct_ov101_021D65F4;

typedef struct {
    u32 unk_00;
    UnkEnum_ov101_021D679C unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    int unk_14;
    UnkEnum_ov101_021D6764 unk_18;
    void *unk_1C;
    UnkStruct_ov101_021D13C8 *unk_20;
    UnkStruct_ov101_021D8544 unk_24;
} UnkStruct_ov101_021D66D0;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    vu32 unk_10;
    VecFx32 unk_14;
    VecFx32 unk_20;
    UnkStruct_ov101_021D13C8 *unk_2C;
    UnkStruct_ov101_021D8544 unk_30;
    UnkStruct_ov101_021D8544 unk_3C;
} UnkStruct_ov101_021D6D10;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    UnkStruct_ov101_021D8544 unk_04;
} UnkStruct_ov101_021D72AC;

typedef struct {
    int unk_00;
    UnkStruct_ov101_021D13C8 *unk_04;
    UnkStruct_ov101_021D8544 unk_08;
} UnkStruct_ov101_021D7394;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    UnkStruct_ov101_021D8544 unk_04;
} UnkStruct_ov101_021D7438;

typedef struct {
    int unk_00;
    UnkStruct_ov101_021D13C8 *unk_04;
    UnkStruct_ov101_021D8544 unk_08;
} UnkStruct_ov101_021D7530;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    UnkStruct_ov101_021D8544 unk_04[2];
} UnkStruct_ov101_021D75F0;

typedef struct {
    UnkStruct_ov101_021D13C8 *unk_00;
    UnkStruct_ov101_021D8544 unk_04[5];
} UnkStruct_ov101_021D7754;

typedef struct {
    UnkEnum_ov101_021D77E4 unk_00;
    u32 unk_04;
    u32 unk_08;
    int unk_0C;
    int unk_10;
    UnkStruct_ov101_021D13C8 *unk_14;
    UnkStruct_ov101_021D8544 unk_18[5];
} UnkStruct_ov101_021D7984;

typedef struct {
    int unk_00;
    int unk_04;
    UnkStruct_ov101_021D13C8 *unk_08;
    UnkStruct_ov101_021D8544 unk_0C[3];
} UnkStruct_ov101_021D7A00;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    UnkEnum_ov101_021D9688 unk_18;
    UnkEnum_ov101_021D4F58 unk_1C;
    UnkStruct_ov101_021D8544 unk_20[3];
    UnkStruct_ov101_021D13C8 *unk_44;
} UnkStruct_ov101_021D7D94;

static void ov101_021D630C(UnkStruct_ov101_021D630C *param0, UnkEnum_ov101_021D5814 param1);
static void ov101_021D63A4(UnkStruct_ov101_021D13C8 *param0);
static void ov101_021D63BC(SysTask *param0, void *param1);
static void ov101_021D63E8(SysTask *param0, void *param1);
static void ov101_021D6410(UnkStruct_ov101_021D13C8 *param0, UnkStruct_ov101_021D8544 *param1, const VecFx32 *param2);
static void ov101_021D65F4(UnkStruct_ov101_021D65F4 *param0);
static void ov101_021D7D94(UnkStruct_ov101_021D7D94 *param0);

extern const OverworldAnimManagerFuncs Unk_ov101_021D91DC;
extern const OverworldAnimManagerFuncs Unk_ov101_021D91F0;
extern const int Unk_ov101_021D927C[6];
extern const fx32 Unk_ov101_021D937C[10];
extern const fx32 Unk_ov101_021D9354[10];
extern const UnkStruct_ov101_021D93D4 Unk_ov101_021D93D4[UnkEnum_ov101_021D5814_05];
extern const UnkStruct_ov101_021D93D4 Unk_ov101_021D93A4[UnkEnum_ov101_021D6764_03];

void ov101_021D59AC(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D5A0C(OverworldAnimManager *param0, void *param1);

void ov101_021D5A64(OverworldAnimManager *param0, void *param1);

void ov101_021D5A70(OverworldAnimManager *param0, void *param1);

void ov101_021D5AEC(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D91DC;

void ov101_021D5AF0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D5B44(OverworldAnimManager *param0, void *param1);

void ov101_021D5B9C(OverworldAnimManager *param0, void *param1);

void ov101_021D5BA8(OverworldAnimManager *param0, void *param1);

void ov101_021D5C24(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D91F0;

extern const OverworldAnimManagerFuncs Unk_ov101_021D9204;

void ov101_021D5C28(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D5C7C(OverworldAnimManager *param0, void *param1);

void ov101_021D5CD4(OverworldAnimManager *param0, void *param1);

void ov101_021D5CE0(OverworldAnimManager *param0, void *param1);

void ov101_021D5D54(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9204;

extern const OverworldAnimManagerFuncs Unk_ov101_021D9218;
extern int (*const *const Unk_ov101_021D9294[UnkEnum_ov101_021D5D90_07])(UnkStruct_ov101_021D630C *);

OverworldAnimManager *ov101_021D5D58(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D5814 param1);

void ov101_021D5D90(OverworldAnimManager *param0, UnkEnum_ov101_021D5D90 param1);

void ov101_021D5DA4(OverworldAnimManager *param0, int param1);

int ov101_021D5DC4(OverworldAnimManager *param0);

int ov101_021D5DD0(OverworldAnimManager *param0, void *param1);

void ov101_021D5DE8(OverworldAnimManager *param0, void *param1);

void ov101_021D5E04(OverworldAnimManager *param0, void *param1);

void ov101_021D5E24(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9218;

int ov101_021D5E28(UnkStruct_ov101_021D630C *param0);

int ov101_021D5E3C(UnkStruct_ov101_021D630C *param0);

int ov101_021D5E4C(UnkStruct_ov101_021D630C *param0);

int ov101_021D5E80(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D911C[4])(UnkStruct_ov101_021D630C *work);

int ov101_021D5E84(UnkStruct_ov101_021D630C *param0);

int ov101_021D5EEC(UnkStruct_ov101_021D630C *param0);

int ov101_021D5F54(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D912C[4])(UnkStruct_ov101_021D630C *);

int ov101_021D5F70(UnkStruct_ov101_021D630C *param0);

int ov101_021D5F9C(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D9028[3])(UnkStruct_ov101_021D630C *);

int ov101_021D5FB8(UnkStruct_ov101_021D630C *param0);

int ov101_021D6020(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D8F38[3])(UnkStruct_ov101_021D630C *);

int ov101_021D6084(UnkStruct_ov101_021D630C *param0);

int ov101_021D60EC(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D8FA4[3])(UnkStruct_ov101_021D630C *);

int ov101_021D6158(UnkStruct_ov101_021D630C *param0);

int ov101_021D61E0(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D8E90[3])(UnkStruct_ov101_021D630C *);

int ov101_021D6288(UnkStruct_ov101_021D630C *param0);

extern int (*const Unk_ov101_021D8E68[2])(UnkStruct_ov101_021D630C *);

extern int (*const *const Unk_ov101_021D9294[UnkEnum_ov101_021D5D90_07])(UnkStruct_ov101_021D630C *);

void ov101_021D630C(UnkStruct_ov101_021D630C *param0, UnkEnum_ov101_021D5814 param1);

void ov101_021D63A4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D63BC(SysTask *param0, void *param1);

void ov101_021D63E8(SysTask *param0, void *param1);

void ov101_021D6410(UnkStruct_ov101_021D13C8 *param0, UnkStruct_ov101_021D8544 *param1, const VecFx32 *param2);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9150;

OverworldAnimManager *ov101_021D6484(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D64BC(OverworldAnimManager *param0, void *param1);

void ov101_021D64D0(OverworldAnimManager *param0, void *param1);

void ov101_021D64FC(OverworldAnimManager *param0, void *param1);

void ov101_021D659C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9150;

void ov101_021D65A0(SysTask *param0, void *param1);

void ov101_021D65CC(SysTask *param0, void *param1);

void ov101_021D65F4(UnkStruct_ov101_021D65F4 *param0);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9164;
extern int (*const *const Unk_ov101_021D9330[UnkEnum_ov101_021D679C_09])(UnkStruct_ov101_021D66D0 *);

void ov101_021D667C(SysTask *param0, void *param1);

void ov101_021D66A8(SysTask *param0, void *param1);

void ov101_021D66D0(UnkStruct_ov101_021D66D0 *param0);

OverworldAnimManager *ov101_021D6764(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D6764 param1);

void ov101_021D679C(OverworldAnimManager *param0, UnkEnum_ov101_021D679C param1);

int ov101_021D67B0(OverworldAnimManager *param0);

int ov101_021D67BC(OverworldAnimManager *param0, void *param1);

void ov101_021D67DC(OverworldAnimManager *param0, void *param1);

void ov101_021D6808(OverworldAnimManager *param0, void *param1);

void ov101_021D6828(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9164;

int ov101_021D682C(UnkStruct_ov101_021D66D0 *param0);

int ov101_021D68A8(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8E80[2])(UnkStruct_ov101_021D66D0 *);

int ov101_021D68AC(UnkStruct_ov101_021D66D0 *param0);

int ov101_021D6908(UnkStruct_ov101_021D66D0 *param0);

int ov101_021D6968(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D910C[4])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6994(UnkStruct_ov101_021D66D0 *param0);

int ov101_021D69FC(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D9064[3])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6A60(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8E58[2])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6AC8(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8E88[2])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6B3C(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8E78[2])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6BA4(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8E70[2])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6C0C(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8E60[2])(UnkStruct_ov101_021D66D0 *);

int ov101_021D6C74(UnkStruct_ov101_021D66D0 *param0);

int ov101_021D6CE0(UnkStruct_ov101_021D66D0 *param0);

extern int (*const Unk_ov101_021D8ED8[3])(UnkStruct_ov101_021D66D0 *);

extern int (*const *const Unk_ov101_021D9330[UnkEnum_ov101_021D679C_09])(UnkStruct_ov101_021D66D0 *);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9178;

void ov101_021D6D10(SysTask *param0, void *param1);

void ov101_021D6D3C(SysTask *param0, void *param1);

void ov101_021D6D68(UnkStruct_ov101_021D6D10 *param0);

OverworldAnimManager *ov101_021D6DF0(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D6E1C(OverworldAnimManager *param0);

int ov101_021D6E28(OverworldAnimManager *param0, void *param1);

void ov101_021D6E3C(OverworldAnimManager *param0, void *param1);

void ov101_021D6E78(OverworldAnimManager *param0, fx32 param1, fx32 param2, fx32 param3, fx32 param4, Sprite *param5, int param6);

void ov101_021D6EC8(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;

    switch (v0->unk_00) {
    case 0:
        if (v0->unk_10 != 2) {
            return;
        }

        {
            VecFx32 v1 = { 0, ((FX32_ONE * 192) + (FX32_ONE * 256)), 0 };

            ov101_021D84A4(v0->unk_2C->unk_450, &v0->unk_30, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 5, 5, 5, 5, 2, 4);
            ov101_021D84A4(v0->unk_2C->unk_450, &v0->unk_3C, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 5, 5, 5, 5, 2, 4);
            Sprite_SetFlipMode(v0->unk_3C.unk_04, 1);
            v0->unk_00++;
        }
    case 1: {
        int v2 = 0;
        VecFx32 v3, v4;

        OverworldAnimManager_GetPosition(param0, &v3);

        v3.x += (FX32_ONE * 8);
        v3.y += (FX32_ONE * 8);

        if (v3.x >= (FX32_ONE * 64)) {
            v3.x = (FX32_ONE * 64);
            v2++;
        }

        if (v3.y >= (FX32_ONE * 56)) {
            v3.y = (FX32_ONE * 64);
            v2++;
        }

        OverworldAnimManager_SetPosition(param0, &v3);

        v4.x = (FX32_ONE * -32) + v3.x;
        v4.y = ((FX32_ONE * 192) + (FX32_ONE * 228)) - v3.y;

        Sprite_SetPosition(v0->unk_30.unk_04, &v4);

        v4.x = (FX32_ONE * 288) - v3.x;
        v4.y = ((FX32_ONE * 192) + (FX32_ONE * 228)) - v3.y;

        Sprite_SetPosition(v0->unk_3C.unk_04, &v4);

        if (v2 == 2) {
            v0->unk_00++;
        }
    } break;
    case 2:
        v0->unk_08++;

        if (v0->unk_08 < 8) {
            break;
        }

        v0->unk_08 = 0;
        v0->unk_00++;
    case 3:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -2), (FX32_ONE * -4), v0->unk_30.unk_04, 0);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 4:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 2), (FX32_ONE * 4), v0->unk_30.unk_04, 0);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 5:
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -2), (FX32_ONE * -4), v0->unk_3C.unk_04, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 6:
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 2), (FX32_ONE * 4), v0->unk_3C.unk_04, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;

            v0->unk_0C++;

            if (v0->unk_0C < 2) {
                v0->unk_00 = 3;
            } else {
                v0->unk_0C = 0;
                v0->unk_00++;
            }
        }
        break;
    case 7:
        v0->unk_08++;

        if (v0->unk_08 < 8) {
            break;
        }

        v0->unk_08 = 0;
        v0->unk_00++;
    case 8:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -2), (FX32_ONE * -4), v0->unk_30.unk_04, 0);
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 0), (FX32_ONE * 0), v0->unk_3C.unk_04, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 9:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 2), (FX32_ONE * 4), v0->unk_30.unk_04, 0);
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 0), (FX32_ONE * 0), v0->unk_3C.unk_04, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;

            v0->unk_0C++;

            if (v0->unk_0C < 2) {
                v0->unk_00 = 8;
            } else {
                v0->unk_0C = 0;
                v0->unk_00++;
            }
        }
        break;
    case 10:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -8), (FX32_ONE * -8), v0->unk_30.unk_04, 0);
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 0), (FX32_ONE * 0), v0->unk_3C.unk_04, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            ov101_021D8544(&v0->unk_30);
            ov101_021D8544(&v0->unk_3C);
            ov101_021D8358(v0->unk_2C->unk_450, 5, 5, 5, 5);
        }

        v0->unk_00++;
        v0->unk_04 = 1;
    }
}

void ov101_021D7224(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9178;

extern const OverworldAnimManagerFuncs Unk_ov101_021D918C;

OverworldAnimManager *ov101_021D7228(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D7260(OverworldAnimManager *param0, void *param1);

void ov101_021D72AC(OverworldAnimManager *param0, void *param1);

void ov101_021D72B8(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D918C;

extern const OverworldAnimManagerFuncs Unk_ov101_021D91C8;

OverworldAnimManager *ov101_021D72D4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D7304(OverworldAnimManager *param0, void *param1);

void ov101_021D7394(OverworldAnimManager *param0, void *param1);

void ov101_021D73A0(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D91C8;

extern const OverworldAnimManagerFuncs Unk_ov101_021D922C;

OverworldAnimManager *ov101_021D73B4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D73EC(OverworldAnimManager *param0, void *param1);

void ov101_021D7438(OverworldAnimManager *param0, void *param1);

void ov101_021D7444(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D922C;

extern const OverworldAnimManagerFuncs Unk_ov101_021D9254;

OverworldAnimManager *ov101_021D7460(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D74A0(OverworldAnimManager *param0, void *param1);

void ov101_021D7530(OverworldAnimManager *param0, void *param1);

void ov101_021D753C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9254;

extern const OverworldAnimManagerFuncs Unk_ov101_021D913C;

OverworldAnimManager *ov101_021D7550(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D7588(OverworldAnimManager *param0, void *param1);

void ov101_021D75F0(OverworldAnimManager *param0, void *param1);

void ov101_021D7604(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D913C;

extern const OverworldAnimManagerFuncs Unk_ov101_021D91A0;

OverworldAnimManager *ov101_021D76B4(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D76EC(OverworldAnimManager *param0, void *param1);

void ov101_021D7754(OverworldAnimManager *param0, void *param1);

void ov101_021D776C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D91A0;

extern const OverworldAnimManagerFuncs Unk_ov101_021D9240;

OverworldAnimManager *ov101_021D77E4(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D77E4 param1);

int ov101_021D7810(OverworldAnimManager *param0, void *param1);

void ov101_021D7984(OverworldAnimManager *param0, void *param1);

void ov101_021D79A8(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9240;

extern const OverworldAnimManagerFuncs Unk_ov101_021D9268;

OverworldAnimManager *ov101_021D79BC(UnkStruct_ov101_021D13C8 *param0, u32 param1);

int ov101_021D7A00(OverworldAnimManager *param0, void *param1);

void ov101_021D7AD0(OverworldAnimManager *param0, void *param1);

void ov101_021D7AF4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D9268;

extern const OverworldAnimManagerFuncs Unk_ov101_021D91B4;

OverworldAnimManager *ov101_021D7B08(UnkStruct_ov101_021D13C8 *param0);

extern const VecFx32 Unk_ov101_021D9424[UnkEnum_ov101_021D4F58_05][3];

int ov101_021D7B34(OverworldAnimManager *param0, void *param1);

void ov101_021D7B74(OverworldAnimManager *param0, void *param1);

void ov101_021D7BB4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov101_021D91B4;

void ov101_021D7D4C(SysTask *param0, void *param1);

void ov101_021D7D6C(SysTask *param0, void *param1);

void ov101_021D7D94(UnkStruct_ov101_021D7D94 *param0);

extern const int Unk_ov101_021D927C[6];

extern const fx32 Unk_ov101_021D937C[10];

extern const fx32 Unk_ov101_021D9354[10];

extern const UnkStruct_ov101_021D93D4 Unk_ov101_021D93D4[UnkEnum_ov101_021D5814_05];

extern const UnkStruct_ov101_021D93D4 Unk_ov101_021D93A4[UnkEnum_ov101_021D6764_03];
