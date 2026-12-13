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
    s32 *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 *unk_18;
    s32 unk_1C;
} UnkStruct_ov05_WeatherSnowData;

typedef struct UnkStruct_ov05_WeatherCounter {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov05_WeatherCounter;

typedef struct UnkStruct_ov05_WeatherFogCtl {
    void *unk_00;
    UnkStruct_ov05_WeatherCounter unk_04;
    UnkStruct_ov05_WeatherCounter unk_18;
    UnkStruct_ov05_WeatherCounter unk_2C;
    UnkStruct_ov05_WeatherCounter unk_40;
    UnkStruct_ov05_WeatherCounter unk_54;
} UnkStruct_ov05_WeatherFogCtl;

typedef struct UnkStruct_ov05_WeatherFogTask {
    UnkStruct_ov05_WeatherCounter unk_00;
    UnkStruct_ov05_WeatherFog unk_14;
    UnkStruct_ov05_WeatherFogCtl unk_44;
} UnkStruct_ov05_WeatherFogTask;

typedef struct UnkStruct_ov05_WeatherFlashTask {
    UnkStruct_ov05_WeatherCounter unk_00;
    s16 unk_14;
    s16 unk_16;
    u16 unk_18;
    u16 unk_1A;
} UnkStruct_ov05_WeatherFlashTask;


void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);
void GfGfx_EngineATogglePlanes(int param0, int param1);
void ov05_021DC6EC(void *param0, int param1, int param2, int param3);
void ov05_021DC6D4(int param0, int param1);
BOOL ov05_021DC6FC(void *param0);
void ov05_021DCB6C(void *param0);
void ov05_021DD420(void *param0, UnkStruct_ov05_WeatherFog *param1, void *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);
int ov05_021DD5D0(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD49C(void *param0, int param1, int param2, GXRgb param3);
void ov05_021DD5EC(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD5B4(UnkStruct_ov05_WeatherFog *param0, int param1, BOOL param2);

void ov05_021E09D8(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    UnkStruct_ov05_WeatherFogTask *v1;
    BOOL v2;
    BOOL v3;

    v1 = (UnkStruct_ov05_WeatherFogTask *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DC6EC(&v1->unk_00, 0, 16, 8);
        ov05_021DC6D4(0, 16);

        G2_SetBG2Priority(3);

        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        v0->unk_F62 = 1;
        break;
    case 1:
        v3 = 1;
        v2 = ov05_021DC6FC(&v1->unk_00);

        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if ((v2 == 1) && (v3 == 1)) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        ov05_021DC6D4(16, 16 - 16);
        G2_SetBG2Priority(3);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);

        v0->unk_F62 = 3;
        break;
    case 3:
        if (v0->unk_F66 == 5) {
            ov05_021DC6EC(&v1->unk_00, 16, 0, 8);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v2 = ov05_021DC6FC(&v1->unk_00);
        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);
        v3 = 1;

        if ((v2 == 1) && (v3 == 1)) {
            v0->unk_F62 = 5;
        }
        break;
    case 5: {
        void *v4 = v0->unk_04;
        ov05_021DCB6C(v4);
    } break;
    default:
        break;
    }
}

void ov05_021E0AC8(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    UnkStruct_ov05_WeatherFlashTask *v1;
    BOOL v2;

    v1 = (UnkStruct_ov05_WeatherFlashTask *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DC6EC(&v1->unk_00, 0, 4, 8);
        ov05_021DC6D4(0, 16);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        v0->unk_F62 = 1;
        break;
    case 1:
        v2 = ov05_021DC6FC(&v1->unk_00);
        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if (v2) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        ov05_021DC6D4(4, 16 - 4);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        v0->unk_F62 = 3;
        break;
    case 3:
        if (v0->unk_F66 == 5) {
            ov05_021DC6EC(&v1->unk_00, 4, 0, 8);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v2 = ov05_021DC6FC(&v1->unk_00);
        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if (v2) {
            v0->unk_F62 = 5;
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

void ov05_021E0B98(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    UnkStruct_ov05_WeatherFogTask *v1;
    int v2;
    BOOL v3;

    v1 = (UnkStruct_ov05_WeatherFogTask *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD420(&v1->unk_44, &v1->unk_14, v0->unk_00->fieldSystem->fogMan, 7, 30287, (GX_RGB(0, 0, 0)), 1, v0->unk_F64);
        ov05_021DC6EC(&v1->unk_00, 0, 9, 30);
        ov05_021DC6D4(0, 16);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        v0->unk_F62 = 1;
        break;
    case 1:
        v2 = ov05_021DD5D0(&v1->unk_14);
        v3 = ov05_021DC6FC(&v1->unk_00);

        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if ((v2 == 1) && (v3 == 1)) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        if (v0->unk_F64 != 0) {
            v1->unk_14.unk_00 = v0->unk_00->fieldSystem->fogMan;
            ov05_021DD49C(v1->unk_14.unk_00, 7, 30287, (GX_RGB(0, 0, 0)));
            ov05_021DD5EC(&v1->unk_14);
        }

        ov05_021DC6D4(9, 16 - 9);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);

        v0->unk_F62 = 3;
        break;
    case 3:
        if (v0->unk_F66 == 5) {
            if (v0->unk_F64 != 0) {
                ov05_021DD5B4(&v1->unk_14, 1, 0);
            }

            ov05_021DC6EC(&v1->unk_00, 9, 0, 30);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        if (v0->unk_F64 != 0) {
            v2 = ov05_021DD5D0(&v1->unk_14);
        } else {
            v2 = 1;
        }

        v3 = ov05_021DC6FC(&v1->unk_00);
        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if ((v2 == 1) && (v3 == 1)) {
            v0->unk_F62 = 5;
        }
        break;
    case 5:
        if (v0->unk_F64 != 0) {
            FogManager_ApplyParameters(v1->unk_14.unk_00, FOG_PARAMETER_ENABLED, FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
        }

        {
            void *v4 = v0->unk_04;
            ov05_021DCB6C(v4);
        }
        break;
    default:
        break;
    }
}

void ov05_021E0D20(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    UnkStruct_ov05_WeatherFogTask *v1;
    int v2;
    BOOL v3;

    v1 = (UnkStruct_ov05_WeatherFogTask *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD420(&v1->unk_44, &v1->unk_14, v0->unk_00->fieldSystem->fogMan, 6, 30037, (GX_RGB(31, 31, 31)), 1, v0->unk_F64);
        ov05_021DC6EC(&v1->unk_00, 0, 9, 30);
        ov05_021DC6D4(0, 16);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        v0->unk_F62 = 1;
        break;
    case 1:
        v2 = ov05_021DD5D0(&v1->unk_14);
        v3 = ov05_021DC6FC(&v1->unk_00);

        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if ((v2 == 1) && (v3 == 1)) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        if (v0->unk_F64 != 0) {
            v1->unk_14.unk_00 = v0->unk_00->fieldSystem->fogMan;
            ov05_021DD49C(v1->unk_14.unk_00, 6, 30037, (GX_RGB(31, 31, 31)));
            ov05_021DD5EC(&v1->unk_14);
        }

        ov05_021DC6D4(9, 16 - 9);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);
        v0->unk_F62 = 3;
        break;
    case 3:
        if (v0->unk_F66 == 5) {
            if (v0->unk_F64 != 0) {
                ov05_021DD5B4(&v1->unk_14, 1, 0);
            }

            ov05_021DC6EC(&v1->unk_00, 9, 0, 30);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        if (v0->unk_F64 != 0) {
            v2 = ov05_021DD5D0(&v1->unk_14);
        } else {
            v2 = 1;
        }

        v3 = ov05_021DC6FC(&v1->unk_00);
        ov05_021DC6D4(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);

        if ((v2 == 1) && (v3 == 1)) {
            v0->unk_F62 = 5;
        }
        break;
    case 5:
        if (v0->unk_F64 != 0) {
            FogManager_ApplyParameters(v1->unk_14.unk_00, FOG_PARAMETER_ENABLED, FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
        }

        {
            void *v4 = v0->unk_04;
            ov05_021DCB6C(v4);
        }
        break;
    default:
        break;
    }
}

