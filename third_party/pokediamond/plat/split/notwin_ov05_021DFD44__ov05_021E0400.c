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
    uintptr_t unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    uintptr_t unk_18;
    s32 unk_1C;
} UnkStruct_ov05_WeatherSnowData;

void ov05_021DC608(UnkStruct_ov05_WeatherSys *param0, int param1, int param2);
void ov05_021DFAA8(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
BOOL ov05_021DFB30(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
void ov05_021DFB7C(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
void ov05_021DFC10(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
void ov05_021DFC4C(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
BOOL ov05_021DFC8C(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
void ov05_021DFCE4(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
void ov05_021DFD10(UnkStruct_ov05_Weather *param0, UnkStruct_ov05_WeatherCtx *param1);
UnkStruct_ov05_WeatherParticle *ov05_021DD048(UnkStruct_ov05_Weather *param0, int param1);
VecFx32 ov05_021DD168(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DD100(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DC4FC(void *param0, VecFx32 *param1);
void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);

extern const int ov05_021F6808[];

void ov05_021DFD44(void *param0, void *param1);

void ov05_021DFE30(void *param0, void *param1);

void ov05_021DFEE0(UnkStruct_ov05_Weather *param0, int param1);

void ov05_021E0000(UnkStruct_ov05_WeatherParticle *param0);

void ov05_021E0400(UnkStruct_ov05_Weather *param0, int param1)
{
    int v0;
    int v1;
    UnkStruct_ov05_WeatherParticle *v2;
    UnkStruct_ov05_WeatherCtx *v3;
    int v4;
    UnkStruct_ov05_WeatherSnowData *v5;

    v3 = param0->unk_F58;

    if (v3->unk_B4[1] == 1) {
        param1 *= 2;
    }

    for (v0 = 0; v0 < param1; v0++) {
        v2 = ov05_021DD048(param0, sizeof(UnkStruct_ov05_WeatherSnowData));

        if (v2 == NULL) {
            break;
        }

        v5 = (UnkStruct_ov05_WeatherSnowData *)v2->unk_08;
        v4 = MTRandom() % 4;
        sub_02020208(v2->unk_04, v4);

        v5->unk_10 = 10;
        v5->unk_14 = 0;

        v1 = MTRandom();

        if ((v1 % 2) == 0) {
            v5->unk_04 = 1;
        } else {
            v5->unk_04 = -1;
        }

        v5->unk_0C = 1 + (MTRandom() % 1);
        v5->unk_00 = (uintptr_t)&v3->unk_B4[1];
        v5->unk_18 = (uintptr_t)&v3->unk_B4[5];
        v5->unk_1C = 10 + (MTRandom() % 20);

        {
            VecFx32 v6 = ov05_021DD168(v2);

            v6.x = -32 + (MTRandom() % 414);

            if ((v3->unk_B4[1] == 1) && (v0 >= (param1 / 2))) {
                v6.y = -40 - (MTRandom() % 20);
            } else {
                v6.y = -8 - (MTRandom() % 20);
            }

            v6.x <<= FX32_SHIFT;
            v6.y <<= FX32_SHIFT;
            v6.z = 0;

            ov05_021DC4FC(v2->unk_04, &v6);
        }
    }
}
