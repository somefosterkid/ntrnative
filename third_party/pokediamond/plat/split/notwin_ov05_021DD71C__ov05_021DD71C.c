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

typedef struct UnkStruct_ov05_WeatherDriftData {
    uintptr_t unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    uintptr_t unk_1C;
    s32 unk_20;
    s32 unk_24;
} UnkStruct_ov05_WeatherDriftData;

void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2);
void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);
void GfGfx_EngineATogglePlanes(int param0, int param1);
void ov05_021DCB6C(void *param0);
void ov05_021DD328(void *param0, UnkStruct_ov05_Weather *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov05_WeatherAdd param9);
void ov05_021DD420(void *param0, UnkStruct_ov05_WeatherFog *param1, void *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);
void ov05_021E0FA4(UnkStruct_ov05_Weather *param0, int param1);
int ov05_021DD35C(void *param0);
int ov05_021DD474(void *param0, UnkStruct_ov05_WeatherFog *param1, u32 param2);
void ov05_021DD49C(void *param0, int param1, int param2, GXRgb param3);
void ov05_021DD5EC(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD680(UnkStruct_ov05_Weather *param0, UnkFuncPtr_ov05_WeatherAdd param1, int param2, int param3, int param4, UnkFuncPtr_ov05_WeatherParticle param5);
void ov05_021DD350(void *param0, s32 param1, s32 param2, s32 param3, s32 param4);
void ov05_021DD5B4(UnkStruct_ov05_WeatherFog *param0, int param1, BOOL param2);
void ov05_021E0FD0(UnkStruct_ov05_Weather *param0);
int ov05_021DD5D0(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD148(UnkStruct_ov05_WeatherParticle *param0, UnkFuncPtr_ov05_WeatherParticle param1);
void ov05_021DD164(UnkStruct_ov05_Weather *param0);
UnkStruct_ov05_WeatherParticle *ov05_021DD048(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021DC4FC(void *param0, VecFx32 *param1);
VecFx32 ov05_021DD168(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DD100(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DDF44(UnkStruct_ov05_WeatherParticle *param0);

void ov05_021DD71C(void *param0, void *param1);
void ov05_021DD770(void *param0, void *param1);
void ov05_021DD9BC(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021DDA7C(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DDB14(void *param0, void *param1);
void ov05_021DDD64(UnkStruct_ov05_Weather *param0, int param1);

void ov05_021DD71C(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;

    switch (v0->unk_F62) {
    case 0:
        v0->unk_F62 = 1;
        break;
    case 1:
        v0->unk_F62 = 3;
        break;
    case 2:
        v0->unk_F62 = 3;
        break;
    case 3:
        if (v0->unk_F66 == 5) {
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v0->unk_F62 = 5;
        break;
    case 5: {
        void *v1 = v0->unk_04;
        ov05_021DCB6C(v1);
    } break;
    default:
        break;
    }
}

void ov05_021DD770(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    int v1;
    UnkStruct_ov05_WeatherCtx *v2;
    int v3;
    int v4;

    v2 = (UnkStruct_ov05_WeatherCtx *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD328(&v2->unk_00, v0, 1, 8, 20, 1, -1, 1, 2, ov05_021DD9BC);
        ov05_021DD420(&v2->unk_4C, &v2->unk_1C, v0->unk_00->fieldSystem->fogMan, 3, 0x6F6F + 0x300, GX_RGB(26, 26, 26), 1, v0->unk_F64);

        v2->unk_B4[0] = 0;

        ov05_021E0FA4(v0, 1593);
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
        ov05_021DD328(&v2->unk_00, v0, 20, 1, 20, 1, -1, 1, 2, ov05_021DD9BC);

        if (v0->unk_F64 != 0) {
            v2->unk_1C.unk_00 = v0->unk_00->fieldSystem->fogMan;
            ov05_021DD49C(v2->unk_1C.unk_00, 3, 0x6F6F + 0x300, GX_RGB(26, 26, 26));

            ov05_021DD5EC(&v2->unk_1C);
        }

        ov05_021DD680(v0, ov05_021DD9BC, 20, 10, 1, ov05_021DDA7C);
        ov05_021E0FA4(v0, 1593);
        v0->unk_F62 = 3;
        break;
    case 3:
        if (v2->unk_00.unk_06-- <= 0) {
            ov05_021DD9BC(v0, v2->unk_00.unk_04);
            v2->unk_00.unk_06 = v2->unk_00.unk_08;
        }

        if (v0->unk_F66 == 5) {
            ov05_021DD350(&v2->unk_00, 0, 8, 1, -2);

            if (v0->unk_F64 != 0) {
                ov05_021DD5B4(&v2->unk_1C, 1, 0);
            }

            v2->unk_B4[0] = 0;
            v0->unk_F62 = 4;

            ov05_021E0FD0(v0);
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
        ov05_021DD148(&v0->unk_0C, ov05_021DDA7C);
        ov05_021DD2BC(v0, NULL, NULL);
        ov05_021DD164(v0);
    }
}

void ov05_021DD9BC(UnkStruct_ov05_Weather *param0, int param1)
{
    int v0;
    UnkStruct_ov05_WeatherParticle *v1;
    int v2;
    s32 *v3;
    int v4;
    VecFx32 v5;

    for (v0 = 0; v0 < param1; v0++) {
        v1 = ov05_021DD048(param0, sizeof(s32) * 8);

        if (v1 == NULL) {
            break;
        }

        v3 = (s32 *)v1->unk_08;

        v3[0] = 0;
        v4 = MTRandom() % 3;

        sub_02020208(v1->unk_04, v4);

        v2 = MTRandom() % 20;
        v3[2] = 10 * (v4 + 1) + v2;

        if (v4 == 2) {
            v3[2] += 10;
        }

        v2 /= -5;
        v3[4] = -5 * (v4 + 1) + v2;

        if (v4 == 2) {
            v3[4] += -5;
        }

        v3[3] = 0;
        v3[1] = 1 + (MTRandom() % 3);

        v5.x = (0 + (v4 * 15) + (MTRandom() % 270)) << FX32_SHIFT;
        v5.y = -96 << FX32_SHIFT;
        v5.z = 0;

        ov05_021DC4FC(v1->unk_04, &v5);
    }
}

void ov05_021DDA7C(UnkStruct_ov05_WeatherParticle *param0)
{
    int v0;
    UnkStruct_ov05_WeatherParticle *v1 = param0;
    s32 *v2 = (s32 *)v1->unk_08;
    VecFx32 v3;

    v3 = ov05_021DD168(v1);

    switch (v2[3]) {
    case 0:
        for (v0 = 0; v0 < 2; v0++) {
            v3.x += v2[4] << FX32_SHIFT;
            v3.y += v2[2] << FX32_SHIFT;

            if (v2[0]++ > v2[1]) {
                if ((MTRandom() % 10) < 7) {
                    v2[3] = 2;
                } else {
                    v2[3] = 1;
                    v2[0] = 4;
                    sub_02020208(v1->unk_04, 3);
                }
            }
        }

        ov05_021DC4FC(v1->unk_04, &v3);
        break;
    case 1:
        if (v2[0]-- <= 0) {
            v2[3] = 2;
        }
        break;
    case 2:
        ov05_021DD100(v1);
        break;
    }
}

void ov05_021DDB14(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    int v1;
    int v2;
    UnkStruct_ov05_WeatherCtx *v3 = (UnkStruct_ov05_WeatherCtx *)v0->unk_F58;
    int v4;
    int v5;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD328(&v3->unk_00, v0, 1, 20, 1, 8, -5, 1, 0, ov05_021DDD64);
        v3->unk_B4[1] = 0;

        ov05_021DD420(&v3->unk_4C, &v3->unk_1C, v0->unk_00->fieldSystem->fogMan, 3, 0x6F6F + 0x300, GX_RGB(26, 26, 26), 1, v0->unk_F64);
        v3->unk_B4[0] = 16;

        v0->unk_F62 = 1;
        break;
    case 1:
        v4 = ov05_021DD35C(&v3->unk_00);

        if (v3->unk_B4[0] > 0) {
            v3->unk_B4[0]--;
        } else {
            v5 = ov05_021DD474(&v3->unk_4C, &v3->unk_1C, v0->unk_F64);

            if ((v5 == 1) && (v4 == 3)) {
                v0->unk_F62 = 3;
            }
        }
        break;
    case 2:
        ov05_021DD328(&v3->unk_00, v0, 1, 8, 1, 8, -5, 1, 0, ov05_021DDD64);

        v3->unk_B4[1] = 0;
        v3->unk_B4[2] = 0;

        if (v0->unk_F64 != 0) {
            v3->unk_1C.unk_00 = v0->unk_00->fieldSystem->fogMan;
            ov05_021DD49C(v3->unk_1C.unk_00, 3, 0x6F6F + 0x300, GX_RGB(26, 26, 26));
            ov05_021DD5EC(&v3->unk_1C);
        }

        ov05_021DD680(v0, ov05_021DDD64, 20, 2, 24, ov05_021DDF44);

        v0->unk_F62 = 3;
        break;
    case 3:
        if (v3->unk_00.unk_06-- <= 0) {
            ov05_021DDD64(v0, v3->unk_00.unk_04);
            v3->unk_00.unk_06 = v3->unk_00.unk_08;
        }

        if (v0->unk_F66 == 5) {
            ov05_021DD350(&v3->unk_00, 0, 20, 5, -1);

            if (v0->unk_F64 != 0) {
                ov05_021DD5B4(&v3->unk_1C, 2, 0);
            }

            v3->unk_B4[0] = 32;
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v4 = ov05_021DD35C(&v3->unk_00);

        if (v3->unk_B4[0] > 0) {
            v3->unk_B4[0]--;
        } else {
            if (v0->unk_F64 != 0) {
                v5 = ov05_021DD5D0(&v3->unk_1C);
            } else {
                v5 = 1;
            }

            if ((v5 == 1) && (v4 == 3)) {
                v3->unk_B4[2] = 1;

                if (v0->unk_0C.unk_34 == &v0->unk_0C) {
                    v0->unk_F62 = 5;
                }
            }
        }
        break;
    case 5:
        if (v0->unk_F64 != 0) {
            FogManager_ApplyParameters(v3->unk_1C.unk_00, FOG_PARAMETER_ENABLED, FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
        }

        {
            void *v6 = v0->unk_04;
            ov05_021DCB6C(v6);
        }
        break;
    default:
        break;
    }

    if ((v0->unk_F62 != 5) && (v0->unk_F62 != 0)) {
        ov05_021DD148(&v0->unk_0C, ov05_021DDF44);
        ov05_021DD2BC(v0, NULL, NULL);
        ov05_021DD164(v0);
    }
}

void ov05_021DDD64(UnkStruct_ov05_Weather *param0, int param1)
{
    int v0;
    int v1;
    UnkStruct_ov05_WeatherParticle *v2;
    UnkStruct_ov05_WeatherCtx *v3;
    UnkStruct_ov05_WeatherDriftData *v4;
    int v5;
    VecFx32 v6;

    v3 = (UnkStruct_ov05_WeatherCtx *)param0->unk_F58;

    if (v3->unk_B4[1] == 1) {
        param1 *= 2;
    }

    for (v0 = 0; v0 < param1; v0++) {
        v2 = ov05_021DD048(param0, sizeof(UnkStruct_ov05_WeatherDriftData));

        if (v2 == NULL) {
            break;
        }

        v4 = (UnkStruct_ov05_WeatherDriftData *)v2->unk_08;
        v5 = MTRandom() % 4;

        sub_02020208(v2->unk_04, v5);

        v4->unk_10 = 10;
        v4->unk_14 = 0;
        v4->unk_18 = 0;
        v4->unk_20 = 0;

        v1 = MTRandom();

        v4->unk_24 = 4 + (v1 % 60);

        if ((v1 % 2) == 0) {
            v4->unk_04 = 1;
        } else {
            v4->unk_04 = -1;
        }

        v4->unk_08 = 4 + (MTRandom() % 2);
        v4->unk_0C = 1 + (MTRandom() % 2);
        v4->unk_00 = (uintptr_t)&v3->unk_B4[1];
        v4->unk_1C = (uintptr_t)&v3->unk_B4[2];

        v6.x = (-32 + (MTRandom() % 414)) << FX32_SHIFT;

        if ((v3->unk_B4[1] == 1) && (v0 >= (param1 / 2))) {
            v6.y = (-40 - (MTRandom() % 20)) << FX32_SHIFT;
        } else {
            v6.y = (-8 - (MTRandom() % 20)) << FX32_SHIFT;
        }

        ov05_021DC4FC(v2->unk_04, &v6);
    }
}
