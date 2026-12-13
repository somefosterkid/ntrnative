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

void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);
void GfGfx_EngineATogglePlanes(int param0, int param1);
void ov05_021DC6D4(int param0, int param1);
void ov05_021DCB6C(void *param0);
void ov05_021DD328(void *param0, UnkStruct_ov05_Weather *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov05_WeatherAdd param9);
void ov05_021DFEE0(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021DD420(void *param0, UnkStruct_ov05_WeatherFog *param1, void *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);
void ov05_021E0FA4(UnkStruct_ov05_Weather *param0, int param1);

void ov05_021DF90C(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    int v1;
    s32 *v2 = (s32 *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        v2[0] = 0;
        v2[1] = 0;

        ov05_021DC6D4(0, 16);
        G2_SetBG2Offset(0, 32);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);

        v0->unk_F62 = 1;
        break;
    case 1:
        v2[0]++;

        if (v2[0] >= 10) {
            v2[0] = 0;
            v2[1]++;

            ov05_021DC6D4(v2[1], 16);

            if (v2[1] >= 10) {
                v2[2] = 10 + (MTRandom() % 20);
                v2[3] = 5 + (MTRandom() % 3);
                v2[4] = 1;
                v0->unk_F62 = 3;
            }
        }
        break;
    case 2:
        v2[0] = 0;
        v2[1] = 10;

        G2_SetBG2Offset(0, 32);
        ov05_021DC6D4(v2[1], 16);

        v2[2] = 10 + (MTRandom() % 20);
        v2[3] = 5 + (MTRandom() % 3);
        v2[4] = 1;

        v0->unk_F62 = 3;
        break;
    case 3:
        v2[0]++;

        if (v2[0] >= v2[2]) {
            v2[0] = 0;

            if (v2[4] == 1) {
                v2[1]--;

                if (v2[1] <= v2[3]) {
                    v2[2] = 10 + (MTRandom() % 15);
                    v2[3] = 7 + (MTRandom() % 3);
                    v2[4] = 0;
                }
            } else {
                v2[1]++;

                if (v2[1] >= v2[3]) {
                    v2[2] = 10 + (MTRandom() % 20);
                    v2[3] = 5 + (MTRandom() % 3);
                    v2[4] = 1;
                }
            }
        }

        ov05_021DC6D4(v2[1], 16);

        if (v0->unk_F66 == 5) {
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v2[0]++;

        if (v2[0] >= 10) {
            v2[0] = 0;
            v2[1]--;

            ov05_021DC6D4(v2[1], 16);

            if (v2[1] <= 0) {
                v0->unk_F62 = 5;
            }
        }
        break;
    case 5: {
        void *v3 = v0->unk_04;
        ov05_021DCB6C(v3);
    } break;
    default:
        break;
    }
}

void ov05_021DFAA8(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1)
{
    ov05_021DD328(&param1->unk_00, param0, 1, 15, 24, 1, -3, 2, 4, ov05_021DFEE0);
    ov05_021DD420(&param1->unk_4C, &param1->unk_1C, param0->unk_00->fieldSystem->fogMan, 3, 0x6F6F, GX_RGB(26, 26, 26), 1, param0->unk_F64);

    param1->unk_B4[0] = 0;
    param1->unk_B4[1] = 0;
    param1->unk_B4[2] = 0;

    ov05_021E0FA4(param0, 1595);
}
