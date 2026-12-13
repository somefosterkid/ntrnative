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

void ov05_021DFD44(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    UnkStruct_ov05_WeatherCtx *v1 = (UnkStruct_ov05_WeatherCtx *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DFAA8(v0, v1);
        ov05_021DC608(v0->unk_00, 0, 17);
        ov05_021DC608(v0->unk_00, 3, 17);
        v0->unk_F62 = 1;
        break;
    case 1:
        if (ov05_021DFB30(v0, v1)) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        ov05_021DFB7C(v0, v1);
        ov05_021DC608(v0->unk_00, 0, 17);
        ov05_021DC608(v0->unk_00, 3, 17);
        v0->unk_F62 = 3;
        break;
    case 3:
        ov05_021DFC10(v0, v1);

        if (v0->unk_F66 == 5) {
            ov05_021DFC4C(v0, v1);
            ov05_021DC608(v0->unk_00, 5, 17);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        if (ov05_021DFC8C(v0, v1)) {
            v0->unk_F62 = 5;
        }
        break;
    case 5:
        ov05_021DFCE4(v0, v1);
        ov05_021DC608(v0->unk_00, 8, 17);
        break;
    default:
        break;
    }

    ov05_021DFD10(v0, v1);
}

void ov05_021DFE30(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    UnkStruct_ov05_WeatherCtx *v1 = (UnkStruct_ov05_WeatherCtx *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DFAA8(v0, v1);
        v0->unk_F62 = 1;
        break;
    case 1:
        if (ov05_021DFB30(v0, v1)) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        ov05_021DFB7C(v0, v1);
        v0->unk_F62 = 3;
        break;
    case 3:
        ov05_021DFC10(v0, v1);

        if (v0->unk_F66 == 5) {
            ov05_021DFC4C(v0, v1);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        if (ov05_021DFC8C(v0, v1)) {
            v0->unk_F62 = 5;
        }
        break;
    case 5:
        ov05_021DFCE4(v0, v1);
        break;
    default:
        break;
    }

    ov05_021DFD10(v0, v1);
}

void ov05_021DFEE0(UnkStruct_ov05_Weather *param0, int param1)
{
    int v0;
    UnkStruct_ov05_WeatherParticle *v1;
    s32 *v3;
    UnkStruct_ov05_WeatherCtx *v4;
    int v6;

    v4 = (UnkStruct_ov05_WeatherCtx *)param0->unk_F58;

    for (v0 = 0; v0 < param1; v0++) {
        v1 = ov05_021DD048(param0, sizeof(s32) * 8);

        if (v1 == NULL) {
            break;
        }

        v3 = (s32 *)v1->unk_08;
        v3[0] = 0;
        v6 = MTRandom() % 3;
        sub_02020208(v1->unk_04, v6);

        v3[4] = -24 * (v6 + 1);
        v3[2] = 24 * (v6 + 1);
        v3[4] *= ov05_021F6808[v4->unk_B4[2] / 60];
        v3[2] *= ov05_021F6808[v4->unk_B4[2] / 60];
        v3[4] /= 100;
        v3[2] /= 100;
        v3[3] = 0;
        v3[1] = (MTRandom() % 4) * 100;
        v3[1] /= ov05_021F6808[v4->unk_B4[2] / 60];

        {
            VecFx32 v9 = ov05_021DD168(v1);

            v9.x = MTRandom() % 512;
            v9.y = -80 + (MTRandom() % 48);
            v9.z = 0;
            v9.x <<= FX32_SHIFT;
            v9.y <<= FX32_SHIFT;

            ov05_021DC4FC(v1->unk_04, &v9);
        }
    }
}

void ov05_021E0000(UnkStruct_ov05_WeatherParticle *param0)
{
    int v0;
    UnkStruct_ov05_WeatherParticle *v1 = param0;
    s32 *v2 = (s32 *)v1->unk_08;
    VecFx32 v3 = ov05_021DD168(v1);

    switch (v2[3]) {
    case 0:
        for (v0 = 0; v0 < 2; v0++) {
            v3.x += v2[4] << FX32_SHIFT;
            v3.y += v2[2] << FX32_SHIFT;

            if (v2[0]++ > v2[1]) {
                if ((MTRandom() % 10) < 5) {
                    v2[3] = 2;
                } else {
                    v2[3] = 1;
                    v2[0] = 4;
                    sub_02020208(v1->unk_04, 3);
                }
            }

            ov05_021DC4FC(v1->unk_04, &v3);
        }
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

void ov05_021E0400(UnkStruct_ov05_Weather *param0, int param1);
