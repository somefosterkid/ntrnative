#include <nitro.h>

#include "sound_playback.h"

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


typedef struct UnkStruct_ov05_WeatherCtxB {
    UnkStruct_ov05_WeatherAddCtl unk_00;
    s32 unk_1C[10];
} UnkStruct_ov05_WeatherCtxB;

void sub_02020208(void *param0, u16 param1);
u32 MTRandom(void);
void GfGfx_EngineATogglePlanes(int param0, int param1);
void ov05_021DC6D4(int param0, int param1);
void ov05_021DCB6C(void *param0);
void ov05_021DD328(void *param0, UnkStruct_ov05_Weather *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov05_WeatherAdd param9);
int ov05_021DD35C(void *param0);
void ov05_021DD680(UnkStruct_ov05_Weather *param0, UnkFuncPtr_ov05_WeatherAdd param1, int param2, int param3, int param4, UnkFuncPtr_ov05_WeatherParticle param5);
void ov05_021E083C(UnkStruct_ov05_Weather *param0, int param1);
void ov05_021E093C(UnkStruct_ov05_WeatherParticle *param0);
void ov05_021DD350(void *param0, s32 param1, s32 param2, s32 param3, s32 param4);
void ov05_021DD148(UnkStruct_ov05_WeatherParticle *param0, UnkFuncPtr_ov05_WeatherParticle param1);
void ov05_021DD164(UnkStruct_ov05_Weather *param0);
void ov05_021DD2BC(UnkStruct_ov05_Weather *param0, int *param1, int *param2);

void ov05_021E05A8(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    s32 *v1;
    int v2;
    int v3;

    v1 = (s32 *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
    case 1:
    case 2:
        v1[0] = 0;
        v1[4] = 0;
        v1[1] = 0;

        ov05_021DC6D4(0, 31);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, 1);

        v0->unk_F62 = 3;
        break;
    case 3:
        if (v1[4] >= 0) {
            v1[4]--;
        } else {
            switch (v1[1]) {
            case 0:
                v1[1] = 1;
                v1[5] = 0;
                v1[6] = 200 + (MTRandom() % 480);
                v1[7] = 0;

                if ((MTRandom() % 3) != 0) {
                    v1[2] = 36;

                    Sound_PlayEffect(SEQ_SE_DP_T_KAMI2_sseq);
                } else {
                    v1[2] = 200;

                    Sound_PlayEffect(SEQ_SE_DP_T_KAMI_sseq);
                }
                break;
            case 1:
                v1[5]++;
                v1[7] += v1[6];

                if (v1[5] >= 2) {
                    v1[1] = 2;
                }

                ov05_021DC6D4(v1[7] / 100, 31);
                break;
            case 2:
                v1[7] -= v1[2];

                if (v1[7] <= 0) {
                    v1[1] = 0;
                    v1[7] = 0;

                    if (v1[2] == 200) {
                        v1[4] = (MTRandom() % 15);
                    } else {
                        v1[4] = ((v1[6] * 50) / 100) + (MTRandom() % 120);
                    }
                }

                ov05_021DC6D4(v1[7] / 100, 31);
                break;
            }
        }

        if (v0->unk_F66 == 5) {
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v0->unk_F62 = 5;
        break;
    case 5: {
        void *v4 = v0->unk_04;
        ov05_021DCB6C(v4);
    } break;
    default:
        break;
    }
}

void ov05_021E0700(void *param0, void *param1)
{
    UnkStruct_ov05_Weather *v0 = (UnkStruct_ov05_Weather *)param1;
    int v1;
    UnkStruct_ov05_WeatherCtxB *v2;
    int v3;

    v2 = (UnkStruct_ov05_WeatherCtxB *)v0->unk_F58;

    switch (v0->unk_F62) {
    case 0:
        ov05_021DD328(&v2->unk_00, v0, 1, 35, 4, 15, -2, 5, 1, ov05_021E083C);
        v0->unk_F62 = 1;
        break;
    case 1:
        v3 = ov05_021DD35C(&v2->unk_00);

        if (v3 == 3) {
            v0->unk_F62 = 3;
        }
        break;
    case 2:
        ov05_021DD328(&v2->unk_00, v0, 1, 4, 15, 15, -2, 5, 1, ov05_021E083C);
        ov05_021DD680(v0, ov05_021E083C, 16, 2, 1, ov05_021E093C);
        v0->unk_F62 = 3;
        break;
    case 3:
        if (v2->unk_00.unk_06-- <= 0) {
            ov05_021E083C(v0, v2->unk_00.unk_04);
            v2->unk_00.unk_06 = v2->unk_00.unk_08;
        }

        if (v0->unk_F66 == 5) {
            ov05_021DD350(&v2->unk_00, 0, 35, 2, -3);
            v0->unk_F62 = 4;
        }
        break;
    case 4:
        v3 = ov05_021DD35C(&v2->unk_00);

        if (v3 == 3) {
            if (v0->unk_0C.unk_34 == &v0->unk_0C) {
                v0->unk_F62 = 5;
            }
        }
        break;
    case 5: {
        void *v4 = v0->unk_04;
        ov05_021DCB6C(v4);
    } break;
    default:
        break;
    }

    if ((v0->unk_F62 != 5) && (v0->unk_F62 != 0)) {
        ov05_021DD148(&v0->unk_0C, ov05_021E093C);
        ov05_021DD2BC(v0, NULL, NULL);
        ov05_021DD164(v0);
    }
}
