#include <nitro.h>

#include "overlay005/fog_manager.h"

struct UnkStruct_ov05_Weather;
struct UnkStruct_ov05_WeatherParticle;
typedef void (*UnkFuncPtr_ov05_WeatherAdd)(struct UnkStruct_ov05_Weather *, int);
typedef void (*UnkFuncPtr_ov05_WeatherParticle)(struct UnkStruct_ov05_WeatherParticle *);

struct UnkStruct_ov05_Weather;
struct UnkStruct_ov05_WeatherParticle;
typedef void (*UnkFuncPtr_ov05_WeatherAdd)(struct UnkStruct_ov05_Weather *, int);
typedef void (*UnkFuncPtr_ov05_WeatherParticle)(struct UnkStruct_ov05_WeatherParticle *);

/* D/P weather task: Platinum UnkStruct_ov5_021DB4B8 with 64 (not 48) particle slots */
typedef struct UnkStruct_ov05_WeatherParticle {
    void *unk_00;
    void *unk_04;
    void *unk_08;
    s32 unk_0C[10];
    struct UnkStruct_ov05_WeatherParticle *unk_34;
    struct UnkStruct_ov05_WeatherParticle *unk_38;
} UnkStruct_ov05_WeatherParticle;

typedef struct UnkStruct_ov05_WeatherFieldSystem {
    u8 unk_00[0x44];
    void *fogMan;
} UnkStruct_ov05_WeatherFieldSystem;

typedef struct UnkStruct_ov05_WeatherSys {
    u8 unk_00[0x104];
    UnkStruct_ov05_WeatherFieldSystem *fieldSystem;
} UnkStruct_ov05_WeatherSys;

typedef struct UnkStruct_ov05_Weather {
    UnkStruct_ov05_WeatherSys *unk_00;
    void *unk_04;
    const void *unk_08;
    UnkStruct_ov05_WeatherParticle unk_0C;
    UnkStruct_ov05_WeatherParticle unk_48[64];
    void *unk_F48;
    VecFx32 unk_F4C;
    void *unk_F58;
    BOOL unk_F5C;
    u16 unk_F60;
    u16 unk_F62;
    u16 unk_F64;
    u16 unk_F66;
} UnkStruct_ov05_Weather;
void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2);

typedef struct UnkStruct_ov05_WeatherFog {
    void *unk_00;
    char unk_04[32];
    s32 unk_24;
    s32 unk_28;
    s16 unk_2C;
    s16 unk_2E;
} UnkStruct_ov05_WeatherFog;

typedef struct UnkStruct_ov05_WeatherAddCtl {
    struct UnkStruct_ov05_Weather *unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
    s32 unk_14;
    UnkFuncPtr_ov05_WeatherAdd unk_18;
} UnkStruct_ov05_WeatherAddCtl;

typedef struct UnkStruct_ov05_WeatherCtx {
    UnkStruct_ov05_WeatherAddCtl unk_00;
    UnkStruct_ov05_WeatherFog unk_1C;
    u8 unk_4C[0x68];
    s32 unk_B4[10];
} UnkStruct_ov05_WeatherCtx;

typedef struct UnkStruct_ov05_WeatherSnowData {
    s32 *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 *unk_18;
    s32 unk_1C;
} UnkStruct_ov05_WeatherSnowData;

void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2);
void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);
void GfGfx_EngineATogglePlanes(int param0, int param1);
void ov05_021DD328(void *param0, UnkStruct_ov05_Weather *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov05_WeatherAdd param9);
void ov05_021DD420(void *param0, UnkStruct_ov05_WeatherFog *param1, void *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);
int ov05_021DD35C(void *param0);
int ov05_021DD474(void *param0, UnkStruct_ov05_WeatherFog *param1, u32 param2);
void ov05_021DD49C(void *param0, int param1, int param2, GXRgb param3);
void ov05_021DD5EC(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD680(UnkStruct_ov05_Weather *param0, UnkFuncPtr_ov05_WeatherAdd param1, int param2, int param3, int param4, UnkFuncPtr_ov05_WeatherParticle param5);
void ov05_021DE2E0(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DD350(void *param0, s32 param1, s32 param2, s32 param3, s32 param4);
void ov05_021DD5B4(UnkStruct_ov05_WeatherFog *param0, int param1, BOOL param2);
int ov05_021DD5D0(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DCB6C(void *param0);
void ov05_021DD148(UnkStruct_ov05_WeatherParticle *param0, UnkFuncPtr_ov05_WeatherParticle param1);
void ov05_021DD164(UnkStruct_ov05_Weather *param0);
void ov05_021DE1BC(UnkStruct_ov05_Weather *param0, int param1);
UnkStruct_ov05_WeatherParticle *ov05_021DD048(UnkStruct_ov05_Weather *param0, int param1);
VecFx32 ov05_021DD168(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DC4FC(void *param0, VecFx32 *param1);

void ov05_021DDF78(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    int v1;
    UnkStruct_ov05_WeatherCtx *v2;
    int v3;
    int v4;

    v2 = (UnkStruct_ov05_WeatherCtx *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD328(&v2->unk_00, v0, 1, 30, 6, 3, -5, 2, 1, ov05_021DE1BC);
        ov05_021DD420(&v2->unk_4C, &v2->unk_1C, v0->unk_00->fieldSystem->fogMan, 3, 0x6F6F + -0x200, GX_RGB(24, 24, 24), 2, v0->unk_F64);

        v2->unk_B4[0] = 8;
        v2->unk_B4[1] = 0;
        v0->unk_F62 = 1;
        break;
    case 1:
        v3 = ov05_021DD35C(&v2->unk_00);

        if (v2->unk_B4[0] > 0) {
            v2->unk_B4[0]--;
        } else {
            v4 = ov05_021DD474(&v2->unk_4C, &v2->unk_1C, v0->unk_F64);

            if ((v4 == 1) && (v3 == 3)) {
                v0->unk_F62 = 3;
            }
        }
        break;
    case 2:
        ov05_021DD328(&v2->unk_00, v0, 6, 3, 6, 3, -5, 2, 1, ov05_021DE1BC);

        if (v0->unk_F64 != 0) {
            v2->unk_1C.unk_00 = v0->unk_00->fieldSystem->fogMan;
            ov05_021DD49C(v2->unk_1C.unk_00, 3, 0x6F6F + -0x200, GX_RGB(24, 24, 24));
            ov05_021DD5EC(&v2->unk_1C);
        }

        v2->unk_B4[1] = 0;
        ov05_021DD680(v0, ov05_021DE1BC, 20, 2, 3, ov05_021DE2E0);
        v0->unk_F62 = 3;
        break;
    case 3:
        if (v2->unk_00.unk_06-- <= 0) {
            ov05_021DE1BC(v0, v2->unk_00.unk_04);
            v2->unk_00.unk_06 = v2->unk_00.unk_08;
        }

        if (v0->unk_F66 == 5) {
            ov05_021DD350(&v2->unk_00, 0, 30, 5, -3);

            if (v0->unk_F64 != 0) {
                ov05_021DD5B4(&v2->unk_1C, 1, 0);
            }

            v2->unk_B4[0] = 0;
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v3 = ov05_021DD35C(&v2->unk_00);

        if (v2->unk_B4[0] > 0) {
            v2->unk_B4[0]--;
        } else {
            if (v0->unk_F64 != 0) {
                v4 = ov05_021DD5D0(&v2->unk_1C);
            } else {
                v4 = 1;
            }

            if ((v4 == 1) && (v3 == 3)) {
                if (v0->unk_0C.unk_34 == &v0->unk_0C) {
                    v0->unk_F62 = 5;
                }
            }
        }
        break;
    case 5:
        if (v0->unk_F64 != 0) {
            FogManager_ApplyParameters(v2->unk_1C.unk_00, FOG_PARAMETER_ENABLED, FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
        }

        {
            void *v5 = v0->unk_04;
            ov05_021DCB6C(v5);
        }
        break;
    default:
        break;
    }

    if ((v0->unk_F62 != 5) && (v0->unk_F62 != 0)) {
        ov05_021DD148(&v0->unk_0C, ov05_021DE2E0);
        ov05_021DD2BC(v0, NULL, NULL);
        ov05_021DD164(v0);
    }
}

void ov05_021DE1BC(UnkStruct_ov05_Weather *param0, int param1)
{
    int v0;
    UnkStruct_ov05_WeatherParticle *v1;
    int v2;
    UnkStruct_ov05_WeatherCtx *v3;
    s32 *v4;
    int v5[4] = { 16, 32, 16, 10 };
    int v6[4] = { 2, 2, 2, 2 };
    int v7;

    v3 = (UnkStruct_ov05_WeatherCtx *)param0->unk_F58;

    for (v0 = 0; v0 < param1; v0++) {
        v1 = ov05_021DD048(param0, sizeof(s32) * 8);

        if (v1 == NULL) {
            break;
        }

        v4 = (s32 *)v1->unk_08;
        v3->unk_B4[1]++;

        if (v3->unk_B4[1] >= (200 * 4)) {
            v3->unk_B4[1] = 0;
        }

        v2 = (v3->unk_B4[1] / 200);

        v4[5] = v5[v2];
        v4[0] = 0;
        v4[1] = 4 + (MTRandom() % (46 - 4));

        v7 = (v4[1] - 4) / (((46 - 4) / 3) + 1);
        sub_02020208(v1->unk_04, v7);

        v4[4] = -1 * (v7 + 1);
        v4[2] = v6[v2] * (v7 + 1);
        v4[3] = 0;

        {
            VecFx32 v8 = ov05_021DD168(v1);

            v8.x = -20 + (v7 * 20) + (MTRandom() % 420);
            v8.y = -8;
            v8.z = 0;
            v8.x <<= FX32_SHIFT;
            v8.y <<= FX32_SHIFT;

            ov05_021DC4FC(v1->unk_04, &v8);
        }
    }
}
