#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "sys_task_manager.h"
#include "bg_window.h"
#include "camera.h"
#include "fx_util.h"
#include "gx_layers.h"
#include "narc.h"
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
    u8 unk_00[0x8];
    BgConfig *bgConfig;
    u8 unk_0C[0x14];
    Camera *camera;
    u8 unk_24[0x20];
    void *fogMan;
} UnkStruct_ov05_WeatherFieldSystem;

typedef struct UnkStruct_ov05_WeatherSys {
    u8 unk_00[0x104];
    UnkStruct_ov05_WeatherFieldSystem *fieldSystem;
} UnkStruct_ov05_WeatherSys;

typedef struct UnkStruct_ov05_Weather {
    UnkStruct_ov05_WeatherSys *unk_00;
    void *unk_04;
    const struct UnkStruct_ov05_WeatherRes *unk_08;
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

typedef struct UnkStruct_ov05_WeatherSpriteTemplate {
    void *list;
    void *resourceData;
    VecFx32 position;
    VecFx32 affineScale;
    u16 affineZRotation;
    u32 priority;
    int vramType;
    int heapID;
} UnkStruct_ov05_WeatherSpriteTemplate;

typedef struct UnkStruct_ov05_WeatherRes {
    void *unk_00[4];
    UnkStruct_ov05_WeatherSpriteTemplate unk_10;
    u8 unk_40[0x24];
} UnkStruct_ov05_WeatherRes;

typedef struct UnkStruct_ov05_WeatherTask {
    int unk_00;
    int unk_04;
    int unk_08;
    UnkStruct_ov05_Weather *unk_0C;
    UnkStruct_ov05_WeatherRes *unk_10;
    int unk_14;
    int unk_18;
    SysTask *unk_1C;
    SysTaskFunc unk_20;
} UnkStruct_ov05_WeatherTask;

typedef struct UnkStruct_ov05_WeatherBgFile {
    int unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_ov05_WeatherBgFile;

typedef struct UnkStruct_ov05_WeatherCore {
    UnkStruct_ov05_WeatherTask *unk_00;
    const UnkStruct_ov05_WeatherBgFile *unk_04;
    u8 unk_08[0xF4];
    void *unk_FC;
    u8 unk_100[4];
    UnkStruct_ov05_WeatherFieldSystem *fieldSystem;
    NARC *unk_108;
} UnkStruct_ov05_WeatherCore;

typedef struct UnkStruct_ov05_WeatherRamp {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov05_WeatherRamp;

typedef struct UnkStruct_ov05_WeatherFogFade {
    FogManager *unk_00;
    UnkStruct_ov05_WeatherRamp unk_04;
    UnkStruct_ov05_WeatherRamp unk_18;
    UnkStruct_ov05_WeatherRamp unk_2C;
    UnkStruct_ov05_WeatherRamp unk_40;
    UnkStruct_ov05_WeatherRamp unk_54;
} UnkStruct_ov05_WeatherFogFade;

typedef struct UnkStruct_ov05_WeatherScreen {
    char *unk_00;
    char *unk_04;
    char *unk_08;
    NNSG2dScreenData *unk_0C;
    NNSG2dCharacterData *unk_10;
    NNSG2dPaletteData *unk_14;
} UnkStruct_ov05_WeatherScreen;

void ov05_021DC880(UnkStruct_ov05_WeatherCore *param0, int param1, UnkStruct_ov05_WeatherRes *param2);
void ov05_021DD130(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021E0FD0(UnkStruct_ov05_Weather *param0);
void ov05_021DD100(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DD010(UnkStruct_ov05_WeatherParticle *param0, int param1);
UnkStruct_ov05_WeatherParticle *ov05_021DD6FC(UnkStruct_ov05_Weather *param0);
void *sub_0201FE94(const UnkStruct_ov05_WeatherSpriteTemplate *param0);
VecFx32 ov05_021DD168(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DC4FC(void *param0, VecFx32 *param1);
void ov05_021DC6EC(UnkStruct_ov05_WeatherRamp *param0, int param1, int param2, int param3);
BOOL ov05_021DC948(UnkStruct_ov05_WeatherCore *param0, int param1, int param2, u32 param3);
void ov05_021DCA94(UnkStruct_ov05_WeatherCore *param0, int param1);
void ov05_021DCB6C(UnkStruct_ov05_WeatherTask *param0);
UnkStruct_ov05_WeatherParticle *ov05_021DD048(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021DD180(fx32 *param0, fx32 *param1, UnkStruct_ov05_Weather *param2);
void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2);
void ov05_021DD4C8(UnkStruct_ov05_WeatherFogFade *param0, FogManager *param1, int param2, int param3, GXRgb param4, int param5);


void ov05_021DD180(fx32 *param0, fx32 *param1, UnkStruct_ov05_Weather *param2)
{
    VecFx32 v0;
    fx32 v1, v2;
    fx32 v3, v4;
    fx32 v5, v6;
    int v7;
    fx32 v8;

    v8 = FX_Div(FX32_CONST(4), FX32_CONST(3));
    CalcLinearFov(Camera_GetFOV(param2->unk_00->fieldSystem->camera), Camera_GetDistance(param2->unk_00->fieldSystem->camera), v8, &v3, &v4);
    v3 = FX_Div(v3, 256 * FX32_ONE);
    v4 = FX_Div(v4, 192 * FX32_ONE);
    v0 = *(NNS_G3dGlbGetCameraTarget());
    v5 = (v0.x - param2->unk_F4C.x);
    v6 = (v0.z - param2->unk_F4C.z);
    v7 = FX32_ONE;

    if (v5 < 0) {
        v7 = -FX32_ONE;
        v5 = FX_Mul(v5, -FX32_ONE);
    }

    v1 = FX_Div(v5, v3);

    if (v7 < 0) {
        v1 = FX_Mul(v1, v7);
    }

    v7 = FX32_ONE;

    if (v6 < 0) {
        v7 = -FX32_ONE;
        v6 = FX_Mul(v6, -FX32_ONE);
    }

    v2 = FX_Div(v6, v4);

    if (v7 < 0) {
        v2 = FX_Mul(v2, v7);
    }

    if ((v1 + v2) != 0) {
        param2->unk_F4C = v0;
    }

    *param0 = v1;
    *param1 = v2;
}

void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2)
{
    UnkStruct_ov05_WeatherParticle *v0;
    fx32 v1, v2;
    VecFx32 v3;

    ov05_021DD180(&v1, &v2, param0);
    v0 = param0->unk_0C.unk_34;

    while (v0 != &param0->unk_0C) {
        v3 = ov05_021DD168(v0);
        v3.x -= v1;
        v3.y -= v2;
        ov05_021DC4FC(v0->unk_04, &v3);
        v0 = v0->unk_34;
    }

    if (param1 != NULL) {
        *param1 = v1 >> FX32_SHIFT;

        if (*param1 < 0) {
            *param1 += 1;
        }
    }

    if (param2 != NULL) {
        *param2 = v2 >> FX32_SHIFT;

        if (*param2 < 0) {
            *param2 += 1;
        }
    }
}
