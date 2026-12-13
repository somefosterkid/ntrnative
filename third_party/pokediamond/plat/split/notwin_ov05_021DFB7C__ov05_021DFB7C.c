#include <nitro.h>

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

void ov05_021DD328(void *param0, UnkStruct_ov05_Weather *param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, UnkFuncPtr_ov05_WeatherAdd param9);
void ov05_021DD49C(void *param0, int param1, int param2, int param3);
void ov05_021DD5EC(UnkStruct_ov05_WeatherFog *param0);
void ov05_021DD680(UnkStruct_ov05_Weather *param0, UnkFuncPtr_ov05_WeatherAdd param1, int param2, int param3, int param4, UnkFuncPtr_ov05_WeatherParticle param5);
void ov05_021E0FA4(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021DFEE0(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021E0000(UnkStruct_ov05_WeatherParticle *param0);

void ov05_021DFB7C(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1)
{
    ov05_021DD328(&param1->unk_00, param0, 24, 1, 24, 1, -3, 2, 4, ov05_021DFEE0);

    if (param0->unk_F64 != 0) {
        param1->unk_1C.unk_00 = param0->unk_00->fieldSystem->fogMan;
        ov05_021DD49C(param1->unk_1C.unk_00, 3, 0x6F6F, GX_RGB(26, 26, 26));
        ov05_021DD5EC(&param1->unk_1C);
    }

    param1->unk_B4[1] = 0;
    param1->unk_B4[2] = 0;

    ov05_021DD680(param0, ov05_021DFEE0, 20, 5, 1, ov05_021E0000);
    ov05_021E0FA4(param0, 1595);
}
