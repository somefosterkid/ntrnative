#include <nitro.h>

#include "overlay005/fog_manager.h"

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
    uintptr_t unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    uintptr_t unk_18;
    s32 unk_1C;
} UnkStruct_ov05_WeatherSnowData;

void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);
void GfGfx_EngineATogglePlanes(int param0, int param1);
void ov05_021DD328(void *param0, UnkStruct_ov05_Weather *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov05_WeatherAdd param9);
void ov05_021E0400(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021DD420(void *param0, UnkStruct_ov05_WeatherFog *param1, void *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);
int ov05_021DD35C(void *param0);
int ov05_021DD474(void *param0, UnkStruct_ov05_WeatherFog *param1, u32 param2);
void ov05_021DD49C(void *param0, int param1, int param2, GXRgb param3);
void ov05_021DD5EC(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD680(UnkStruct_ov05_Weather *param0, UnkFuncPtr_ov05_WeatherAdd param1, int param2, int param3, int param4, UnkFuncPtr_ov05_WeatherParticle param5);
void ov05_021E051C(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DD350(void *param0, s32 param1, s32 param2, s32 param3, s32 param4);
void ov05_021DD5B4(UnkStruct_ov05_WeatherFog *param0, int param1, BOOL param2);
int ov05_021DD5D0(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DCB6C(void *param0);
void ov05_021DD148(UnkStruct_ov05_WeatherParticle *param0, UnkFuncPtr_ov05_WeatherParticle param1);
void ov05_021DD164(UnkStruct_ov05_Weather *param0);
void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2);

void ov05_021E00A4(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    int v1;
    int v2;
    int v3, v4;
    short v5, v6;
    UnkStruct_ov05_WeatherCtx *v7;
    int v8;
    int v9;

    v7 = (UnkStruct_ov05_WeatherCtx *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD328(&v7->unk_00, v0, 1, 12, 1, 6, -1, 4, 0, ov05_021E0400);

        v7->unk_B4[1] = 0;
        v7->unk_B4[2] = 0;
        v7->unk_B4[4] = 0;
        v7->unk_B4[5] = 0;

        ov05_021DD420(&v7->unk_4C, &v7->unk_1C, v0->unk_00->fieldSystem->fogMan, 3 + 0, 0x6F6F + -0x40, GX_RGB(20, 20, 14), 1, v0->unk_F64);

        v7->unk_B4[0] = 0;
        v0->unk_F62 = 1;
        break;
    case 1:
        v8 = ov05_021DD35C(&v7->unk_00);

        if (v7->unk_B4[0] > 0) {
            v7->unk_B4[0]--;
        } else {
            v9 = ov05_021DD474(&v7->unk_4C, &v7->unk_1C, v0->unk_F64);

            if ((v9 == 1) && (v8 == 3)) {
                v0->unk_F62 = 3;
                GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
            }
        }

        break;
    case 2:
        ov05_021DD328(&v7->unk_00, v0, 1, 6, 1, 6, -1, 4, 0, ov05_021E0400);

        v7->unk_B4[1] = 0;
        v7->unk_B4[2] = 0;
        v7->unk_B4[4] = 0;
        v7->unk_B4[5] = 0;

        if (v0->unk_F64 != 0) {
            v7->unk_1C.unk_00 = v0->unk_00->fieldSystem->fogMan;
            ov05_021DD49C(v7->unk_1C.unk_00, 3, 0x6F6F + -0x40, GX_RGB(20, 20, 14));
            ov05_021DD5EC(&v7->unk_1C);
        }

        ov05_021DD680(v0, ov05_021E0400, 20, 2, 16, ov05_021E051C);
        v0->unk_F62 = 3;
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        break;
    case 3:
        if (v7->unk_00.unk_06-- <= 0) {
            ov05_021E0400(v0, v7->unk_00.unk_04);
            v7->unk_00.unk_06 = v7->unk_00.unk_08;
        }

        if (v0->unk_F66 == 5) {
            ov05_021DD350(&v7->unk_00, 0, 12, 1, -1);

            if (v0->unk_F64 != 0) {
                ov05_021DD5B4(&v7->unk_1C, 1, 0);
            }

            v7->unk_B4[0] = 9;
            v0->unk_F62 = 4;
            v7->unk_B4[5] = 1;

            GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 0);
        }
        break;
    case 4:
        v8 = ov05_021DD35C(&v7->unk_00);

        if (v7->unk_B4[0] > 0) {
            v7->unk_B4[0]--;
        } else {
            if (v0->unk_F64 != 0) {
                v9 = ov05_021DD5D0(&v7->unk_1C);
            } else {
                v9 = 1;
            }

            if ((v9 == 1) && (v8 == 3)) {
                if (v0->unk_0C.unk_34 == &v0->unk_0C) {
                    v0->unk_F62 = 5;
                }
            }
        }
        break;
    case 5:
        if (v0->unk_F64 != 0) {
            FogManager_ApplyParameters(v7->unk_1C.unk_00, FOG_PARAMETER_ENABLED, FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
        }

        {
            void *v10 = v0->unk_04;
            ov05_021DCB6C(v10);
        }
        break;
    default:
        break;
    }

    if ((v0->unk_F62 != 5) && (v0->unk_F62 != 0)) {
        ov05_021DD148(&v0->unk_0C, ov05_021E051C);
        ov05_021DD2BC(v0, &v3, &v4);
        ov05_021DD164(v0);

        v5 = v7->unk_B4[2] >> 16;
        v6 = v7->unk_B4[2] & 0xffff;
        v5 += v3;
        v6 -= v4 * 5;

        if (v5 < 0) {
            v5 += 256;
        } else {
            if (v5 >= 256) {
                v5 -= 256;
            }
        }

        if (v6 < 0) {
            v6 += 2048;
        }

        v7->unk_B4[4] += 2;

        if (v7->unk_B4[4] > 60) {
            v7->unk_B4[4] = 0;

            v5 = (v5 + 32) % 256;
        }

        v6 = (v6 + 2) % 2048;
        G2_SetBG2Offset(v5, -v6 / 5);

        v7->unk_B4[2] = v5 << 16;
        v7->unk_B4[2] |= v6 & 0xffff;
    }
}
