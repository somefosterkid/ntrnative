#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "sys_task_manager.h"

/* D/P link names (plat SysTask_Start / SysTask_Done) */
SysTask *SysTask_CreateOnMainQueue(SysTaskFunc func, void *data, u32 priority);
void SysTask_Destroy(SysTask *task);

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

typedef struct UnkStruct_ov05_WeatherCore {
    UnkStruct_ov05_WeatherTask *unk_00;
    u8 unk_04[0xF8];
    void *unk_FC;
} UnkStruct_ov05_WeatherCore;

void SysTask_Destroy(SysTask *task);
void ov05_021DC784(UnkStruct_ov05_WeatherCore *param0, int param1, UnkStruct_ov05_WeatherRes *param2);
void ov05_021DCBE0(UnkStruct_ov05_WeatherCore *param0, int param1);
BOOL ov05_021DCD68(UnkStruct_ov05_WeatherTask *param0);
void ov05_021DCDA0(UnkStruct_ov05_WeatherCore *param0, int param1, UnkStruct_ov05_WeatherRes *param2);
void ov05_021DCDD0(UnkStruct_ov05_WeatherCore *param0, int param1, UnkStruct_ov05_WeatherRes *param2);
void ov05_021DCE00(UnkStruct_ov05_WeatherCore *param0, int param1, UnkStruct_ov05_WeatherRes *param2);
void ov05_021DCE3C(UnkStruct_ov05_WeatherCore *param0, int param1, UnkStruct_ov05_WeatherRes *param2);
void ov05_021DCECC(UnkStruct_ov05_WeatherCore *param0, int param1);
void ov05_021DCF14(UnkStruct_ov05_WeatherCore *param0, int param1);
void ov05_021DCF68(UnkStruct_ov05_WeatherCore *param0, int param1);
void ov05_021DD0A4(void *param0, UnkStruct_ov05_WeatherCore *param1, UnkStruct_ov05_WeatherRes *param2, int param3, int param4);
BOOL ov05_021DC8BC(UnkStruct_ov05_WeatherCore *param0, int param1);
BOOL ov05_021DCBFC(UnkStruct_ov05_WeatherCore *param0, UnkStruct_ov05_WeatherTask *param1);
void ov05_021DCC38(SysTask *param0, void *param1);
BOOL ov05_021DCD04(UnkStruct_ov05_WeatherCore *param0, UnkStruct_ov05_WeatherTask *param1);
void ov05_021DCE74(UnkStruct_ov05_WeatherCore *param0, UnkStruct_ov05_WeatherTask *param1);

BOOL ov05_021DCBFC(UnkStruct_ov05_WeatherCore *param0, UnkStruct_ov05_WeatherTask *param1)
{
    if ((param1->unk_00 != -1) && (param1->unk_10 == NULL)) {
        if (ov05_021DCD68(param1) == 0) {
            return 0;
        }

        ov05_021DC784(param0, param1->unk_00, param1->unk_10);
        ov05_021DCE74(param0, param1);
    }

    return 1;
}

void ov05_021DCC38(SysTask *param0, void *param1)
{
    UnkStruct_ov05_WeatherTask *v0 = param1;
    UnkStruct_ov05_WeatherCore *v1 = (UnkStruct_ov05_WeatherCore *)v0->unk_0C->unk_00;

    switch (v0->unk_18) {
    case 0:
        GF_ASSERT(ov05_021DCD68(v0));
        v0->unk_18++;
        break;
    case 1:
        ov05_021DCDA0(v1, v0->unk_00, v0->unk_10);
        v0->unk_18++;
        break;
    case 2:
        ov05_021DCECC(v1, v0->unk_04);
        v0->unk_18++;
        break;
    case 3:
        ov05_021DCDD0(v1, v0->unk_00, v0->unk_10);
        v0->unk_18++;
        break;
    case 4:
        ov05_021DCF14(v1, v0->unk_04);
        v0->unk_18++;
        break;
    case 5:
        ov05_021DCE00(v1, v0->unk_00, v0->unk_10);
        v0->unk_18++;
        break;
    case 6:
        ov05_021DCF68(v1, v0->unk_04);
        v0->unk_18++;
        break;
    case 7:
        ov05_021DCE3C(v1, v0->unk_00, v0->unk_10);
        v0->unk_18++;
        break;
    case 8:
        ov05_021DCE74(v1, v0);
        v0->unk_0C->unk_08 = v0->unk_10;
        v0->unk_14 = 2;
        v0->unk_18 = 0;
        v0->unk_1C = NULL;
        SysTask_Destroy(param0);
        break;
    }
}

BOOL ov05_021DCD04(UnkStruct_ov05_WeatherCore *param0, UnkStruct_ov05_WeatherTask *param1)
{
    if (param1->unk_0C != NULL) {
        return 1;
    }

    param1->unk_0C = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UnkStruct_ov05_Weather));

    if (param1->unk_0C == NULL) {
        return 0;
    }

    memset(param1->unk_0C, 0, sizeof(UnkStruct_ov05_Weather));

    param1->unk_0C->unk_00 = (UnkStruct_ov05_WeatherSys *)param0;
    param1->unk_0C->unk_F62 = 0;
    param1->unk_0C->unk_F66 = 0;
    param1->unk_0C->unk_0C.unk_34 = &param1->unk_0C->unk_0C;
    param1->unk_0C->unk_0C.unk_38 = &param1->unk_0C->unk_0C;
    param1->unk_0C->unk_F58 = NULL;
    param1->unk_0C->unk_04 = param1;

    return 1;
}
