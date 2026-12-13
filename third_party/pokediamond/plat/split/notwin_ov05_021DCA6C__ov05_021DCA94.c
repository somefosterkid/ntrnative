#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "sys_task_manager.h"

/* D/P link names (plat SysTask_Start / SysTask_Done) */
SysTask *SysTask_CreateOnMainQueue(SysTaskFunc func, void *data, u32 priority);
void SysTask_Destroy(SysTask *task);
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

void SysTask_Done(SysTask *task);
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


void ov05_021DCA94(UnkStruct_ov05_WeatherCore *param0, int param1)
{
    UnkStruct_ov05_WeatherTask *v0 = param0->unk_00 + param1;

    if (v0->unk_04 != -1) {
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
        G2_SetBG2Priority(3);
        G2_SetBG0Priority(1);
        G2_BlendNone();
    }

    if (v0->unk_10 != NULL) {
        ov05_021DC880(param0, v0->unk_00, v0->unk_10);
        Heap_FreeExplicit(HEAP_ID_FIELD1, v0->unk_10);
        v0->unk_10 = NULL;

        if (v0->unk_1C != NULL) {
            SysTask_Done(v0->unk_1C);
            v0->unk_1C = NULL;
        }
    }

    if (v0->unk_0C != NULL) {
        ov05_021DD130(&v0->unk_0C->unk_0C);

        if (v0->unk_0C->unk_F5C == 1) {
            ov05_021E0FD0(v0->unk_0C);
        }

        if (v0->unk_0C->unk_F58 != NULL) {
            Heap_FreeExplicit(HEAP_ID_FIELD1, v0->unk_0C->unk_F58);
            v0->unk_0C->unk_F58 = NULL;
        }

        if (v0->unk_14 == 1) {
            if (v0->unk_1C) {
                SysTask_Done(v0->unk_1C);
            }
        } else {
            if (v0->unk_14 == 3) {
                SysTask_Done(v0->unk_0C->unk_F48);
            }
        }

        Heap_FreeExplicit(HEAP_ID_FIELD1, v0->unk_0C);
        v0->unk_0C = NULL;
    }
}

void ov05_021DCB6C(UnkStruct_ov05_WeatherTask *param0)
{
    if (param0->unk_04 != -1) {
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
        G2_SetBG2Priority(3);
        G2_SetBG0Priority(1);
        G2_BlendNone();
    }

    if (param0->unk_0C != NULL) {
        ov05_021DD130(&param0->unk_0C->unk_0C);

        if (param0->unk_0C->unk_F5C == 1) {
            ov05_021E0FD0(param0->unk_0C);
        }

        if (param0->unk_14 == 3) {
            SysTask_Done(param0->unk_0C->unk_F48);
            param0->unk_14 = 2;
        }
    }
}
