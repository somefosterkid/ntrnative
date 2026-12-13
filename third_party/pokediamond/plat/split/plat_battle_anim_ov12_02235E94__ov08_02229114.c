#include "battle_anim/ov12_02235E94.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/main.h"
#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "battle_anim/battle_particle_util.h"
#include "battle_anim/ov12_02237E54.h"
#include "battle_anim/struct_ov12_02223764.h"
#include "battle_anim/struct_ov12_02236030.h"
#include "battle_anim/struct_ov12_02236690.h"
#include "battle_anim/struct_ov12_02237728.h"

#include "ball_seal_info.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "sound_playback.h"
#include "spl.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/battle/sprites.naix"

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    BOOL *unk_0C;
    ParticleSystem *unk_10;
    BallSeal *unk_14;
    SPLEmitterCallback unk_18;
} UnkStruct_02236430;

typedef struct BallCapsuleSealEffect_t {
    enum HeapID heapID;
    BallCapsuleConfig ballCapCfg;
    int sealCount;
    ParticleSystem *sealParticleSystems[9];
    BallSeal *seals[9];
    BOOL sealActiveFlags[9];
    SPLEmitter *emitter;
    SysTask *task;
    BOOL isActive;
    NARC *particleNarc;
    int state;
    int hasCapsule;
    int ballType;
    int capsuleID;
    BallCapsule capsule;
} BallCapsuleSealEffect;

typedef struct UnkStruct_ov12_02236648_t {
    UnkStruct_ov12_02236690 unk_00;
    SPLEmitter *unk_14;
    ParticleSystem *unk_18;
    int unk_1C;
    int unk_20;
} UnkStruct_ov12_02236648;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov12_02237C54_sub1;

typedef struct BallRotation {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    BOOL unk_1C;
    u8 unk_20;
    u8 unk_21;
    s8 unk_22;
    BOOL unk_24;
    BOOL unk_28;
    SpriteManager *unk_2C;
    ManagedSprite *unk_30;
    ValueLerpContext unk_34;
    XYTransformContext unk_48[2];
    BallThrow unk_90;
    UnkStruct_ov12_02237C54_sub1 unk_B8;
    SysTask *unk_CC;
    UnkStruct_ov12_02236648 *unk_D0;
    PaletteFadeContext *unk_D4;
    BattleMonOBJData *unk_D8;
    int unk_DC;
} BallRotation;

static void ov12_022363CC(SysTask *param0, void *param1);
static void ov12_0223646C(BallCapsuleSealEffect *ballCapSealEff, SPLEmitterCallback param1);
static void ov12_02236598(SPLEmitter *param0);
static void ov12_022365D4(SPLEmitter *param0);
static void ov12_02237C54(BallRotation *param0);
static void ov12_02237D8C(BallRotation *param0);
static void ov12_022378A0(BallRotation *param0);
static void ov12_02237B14(BallRotation *param0, s16 *param1, s16 *param2);
BOOL ov12_02236F24(BallRotation *param0);
BOOL ov12_022371E4(BallRotation *param0);
static BOOL ov12_02237608(BallRotation *param0);
static BOOL ov12_02236F10(BallRotation *param0);
static BOOL ov12_02237694(BallRotation *param0);
BOOL ov12_02237474(BallRotation *param0);

// clang-format off
extern const int sBallThrowGraphics[20][4];
// clang-format on

extern const int Unk_ov12_0223AD70[20][2];

extern const int Unk_ov12_0223AE10[20][3];

int ov12_02235E94(int param0);

BOOL ov12_02235EB0(int param0);

BOOL ov12_02235EF0(int param0);

BOOL ov12_02235F2C(int param0);

int ov12_02235F64(int param0);

int ov12_02235F78(int param0);

int ov12_02235F8C(int param0);

int ov12_02235FA0(int param0);

int ov12_02235FB4(int param0);

int ov12_02235FC8(int param0, int param1);

BallCapsuleSealEffect *ov12_02235FE0(enum HeapID heapID);

BallCapsuleSealEffect *ov12_02236004(enum HeapID heapID, const BallCapsuleConfig *ballCapCfg);

void ov12_02236030(BallCapsuleSealEffect *ballCapSealEff, const BallCapsuleConfig *ballCapCfgPtr);

void ov12_022360A0(SysTask *param0, void *ballCapSealEffPtr);

void ov12_02236320(BallCapsuleSealEffect *ballCapSealEff);

BOOL ov12_02236374(BallCapsuleSealEffect *ballCapSealEff);

void ov12_02236384(BallCapsuleSealEffect *ballCapSealEff, SPLEmitterCallback param1);

void ov12_022363B4(BallCapsuleSealEffect *ballCapSealEff);

BOOL ov12_022363C4(BallCapsuleSealEffect *ballCapSealEff);

void ov12_022363CC(SysTask *param0, void *ballCapSealEffPtr);

void ov12_02236428(BallCapsuleSealEffect *ballCapSealEff);

void ov12_02236430(SysTask *param0, void *param1);

void ov12_0223646C(BallCapsuleSealEffect *ballCapSealEff, SPLEmitterCallback param1);

void ov12_02236520(int param0, VecFx32 *param1);

void ov12_02236598(SPLEmitter *param0);

void ov12_022365D4(SPLEmitter *param0);

void ov12_02236648(SPLEmitter *param0);

UnkStruct_ov12_02236648 *ov12_02236690(UnkStruct_ov12_02236690 *param0);

void ov12_022366F0(UnkStruct_ov12_02236648 *param0);

BOOL ov12_02236764(UnkStruct_ov12_02236648 *param0);

void ov12_02236780(UnkStruct_ov12_02236648 *param0);

extern BOOL (*const Unk_ov12_0223AB84[6])(BallRotation *);

BOOL ov12_02236788(BallRotation *param0);

BOOL ov12_022367B0(BallRotation *param0);

BOOL ov12_022367D8(BallRotation *param0);

BOOL ov12_02236800(BallRotation *param0);

BOOL ov12_02236828(BallRotation *param0);

BOOL ov12_02236850(BallRotation *param0);

BOOL ov12_02236878(BallRotation *param0);

BOOL ov12_022368A0(BallRotation *param0);

extern BOOL (*const Unk_ov12_0223AB9C[8])(BallRotation *);

void ov12_022368C8(BallRotation *param0, int param1);

BOOL ov12_022368D0(BallRotation *param0, int param1);

void ov12_022368E4(BallRotation *param0, int param1);

BOOL ov12_022368F0(BallRotation *param0);

BOOL ov12_022368F4(BallRotation *param0);

BOOL ov12_0223690C(BallRotation *param0);

BOOL ov12_02236918(BallRotation *param0);

BOOL ov12_022369F8(BallRotation *param0);

BOOL ov12_022369FC(BallRotation *param0);

BOOL ov12_02236A50(BallRotation *param0);

BOOL ov12_02236A54(BallRotation *param0);

BOOL ov12_02236A60(BallRotation *param0);

BOOL ov12_02236A6C(BallRotation *param0);

BOOL ov12_02236B14(BallRotation *param0);

BOOL ov12_02236B20(BallRotation *param0);

BOOL ov12_02236B94(BallRotation *param0);

extern const s16 Unk_ov12_0223ACF0[21][3];

extern const int Unk_ov12_0223ABE4[5][2];

BOOL ov12_02236B98(BallRotation *param0);

BOOL ov12_02236C34(BallRotation *param0);

BOOL ov12_02236C38(BallRotation *param0);

BOOL ov12_02236C58(BallRotation *param0);

extern const s16 Unk_ov12_0223AC38[3][12];

BOOL ov12_02236C64(BallRotation *param0);

BOOL ov12_02236CFC(BallRotation *param0);

BOOL ov12_02236D00(BallRotation *param0);

BOOL ov12_02236D0C(BallRotation *param0);

BOOL ov12_02236D18(BallRotation *param0);

BOOL ov12_02236E08(BallRotation *param0);

BOOL ov12_02236E0C(BallRotation *param0);

BOOL ov12_02236E70(BallRotation *param0);

BOOL ov12_02236E7C(BallRotation *param0);

BOOL ov12_02236F00(BallRotation *param0);

BOOL ov12_02236F0C(BallRotation *param0);

extern BOOL (*const Unk_ov12_0223AC80[28])(BallRotation *);

BOOL ov12_02236F10(BallRotation *param0);

BOOL ov12_02236F24(BallRotation *param0)
{
    switch (param0->unk_08) {
    case 0:
        XYTransformContext_InitParabolic(&param0->unk_48[0], &param0->unk_48[1], param0->unk_B8.unk_00, param0->unk_B8.unk_04, param0->unk_B8.unk_02, param0->unk_B8.unk_06, param0->unk_B8.unk_08, param0->unk_B8.unk_10 * FX32_ONE);

        param0->unk_B8.unk_0C = 0;
        param0->unk_08++;
        param0->unk_D4 = NULL;

        {
            int v0;

            if (ov12_02235EB0(param0->unk_90.type) == 1) {
                v0 = (LCRNG_Next() % 20) + 10;

                ManagedSprite_OffsetAffineZRotation(param0->unk_30, 0x2000 * v0);
            }
        }
        break;
    case 1:
        if (ov12_02235EB0(param0->unk_90.type) == 1) {
            ManagedSprite_OffsetAffineZRotation(param0->unk_30, 0x2000);

            if (param0->unk_B8.unk_0C > ((param0->unk_B8.unk_08 / 2) + 10)) {
                ManagedSprite_OffsetAffineZRotation(param0->unk_30, 0x2000);
            }

            if (ov12_02235EF0(param0->unk_90.type) == 1) {
                if (param0->unk_B8.unk_0C == ((param0->unk_B8.unk_08 / 2) + 10)) {
                    int v1;

                    v1 = ManagedSprite_GetExplicitPaletteOffset(param0->unk_30);
                    param0->unk_D4 = PaletteFadeContext_New(param0->unk_90.paletteSys, param0->unk_90.heapID, 2, v1 * 16, 16, -2, 2, 0, 14, 0xFFFF, 1002);
                }
            }
        }

        param0->unk_B8.unk_0C++;

        if ((param0->unk_90.type >= 6) && (param0->unk_90.type <= 8)) {
            if ((param0->unk_B8.unk_0C > (param0->unk_B8.unk_08 / 2)) && (param0->unk_B8.unk_0C < ((param0->unk_B8.unk_08 / 2) + 5))) {
                break;
            }
        }

        if (XYTransformContext_UpdateAndApplyParabolic(&param0->unk_48[0], &param0->unk_48[1], param0->unk_30) == 0) {
            ov12_02237E24(param0, 0);
            param0->unk_08++;
        }
        break;
    case 2:
        if ((ov12_02235EF0(param0->unk_90.type) == 1) && (param0->unk_D4 != NULL)) {
            if (PaletteFadeContext_IsActive(param0->unk_D4) == 1) {
                break;
            }

            PaletteFadeContext_Free(param0->unk_D4);
            param0->unk_28 = 1;

            return 0;
        } else {
            if (param0->unk_90.type >= 15) {
                param0->unk_28 = 1;
                return 0;
            }

            if (param0->unk_90.ballID == (0xFF + 18)) {
                Sound_PlayPannedEffect(SEQ_SE_DP_W202B_sseq, 117);
            }

            param0->unk_08++;
        }
        break;
    case 3:
        ManagedSprite_SetAnim(param0->unk_30, 1);
        MapObject_SetInitialFacingDirection(param0, 1);
        param0->unk_B8.unk_0C = 0;
        param0->unk_08++;
        break;
    default:
        if (param0->unk_B8.unk_0C == 15) {
            {
                int v2;

                if ((param0->unk_90.type != 12) && (param0->unk_90.type != 13)) {
                    v2 = ManagedSprite_GetExplicitPaletteOffset(param0->unk_30);
                    param0->unk_D4 = PaletteFadeContext_New(param0->unk_90.paletteSys, param0->unk_90.heapID, 2, v2 * 16, 16, -2, 2, 0, 14, 0xFFFF, 1002);
                }
            }
            param0->unk_28 = 1;
        }

        if ((++param0->unk_B8.unk_0C) <= 15) {
            break;
        }

        if ((param0->unk_90.type != 12) && (param0->unk_90.type != 13)) {
            if (PaletteFadeContext_IsActive(param0->unk_D4) == 1) {
                break;
            }

            PaletteFadeContext_Free(param0->unk_D4);
        }

        return 0;
    }

    return 1;
}

BOOL ov12_022371E4(BallRotation *param0)
{
    switch (param0->unk_08) {
    case 0:
        XYTransformContext_InitParabolic(&param0->unk_48[0], &param0->unk_48[1], param0->unk_B8.unk_00, param0->unk_B8.unk_04, param0->unk_B8.unk_02, param0->unk_B8.unk_06, param0->unk_B8.unk_08, param0->unk_B8.unk_10 * FX32_ONE);

        param0->unk_B8.unk_0C = 0;
        param0->unk_08++;
        param0->unk_D4 = NULL;

        {
            int v0;

            if (ov12_02235EB0(param0->unk_90.type) == 1) {
                v0 = (LCRNG_Next() % 20) + 10;

                ManagedSprite_OffsetAffineZRotation(param0->unk_30, 0x2000 * v0);
            }
        }
        break;
    case 1:
        if (ov12_02235EB0(param0->unk_90.type) == 1) {
            ManagedSprite_OffsetAffineZRotation(param0->unk_30, 0x2000);

            if (param0->unk_B8.unk_0C > ((param0->unk_B8.unk_08 / 2) + 10)) {
                ManagedSprite_OffsetAffineZRotation(param0->unk_30, 0x2000);
            }

            if (ov12_02235EF0(param0->unk_90.type) == 1) {
                if (param0->unk_B8.unk_0C == ((param0->unk_B8.unk_08 / 2) + 10)) {
                    int v1;

                    v1 = ManagedSprite_GetExplicitPaletteOffset(param0->unk_30);
                    param0->unk_D4 = PaletteFadeContext_New(param0->unk_90.paletteSys, param0->unk_90.heapID, 2, v1 * 16, 16, -2, 2, 0, 14, 0xFFFF, 1002);
                }
            }
        }

        param0->unk_B8.unk_0C++;

        if ((param0->unk_90.type >= 6) && (param0->unk_90.type <= 8)) {
            if ((param0->unk_B8.unk_0C > (param0->unk_B8.unk_08 / 2)) && (param0->unk_B8.unk_0C < ((param0->unk_B8.unk_08 / 2) + 5))) {
                break;
            }
        }

        if (XYTransformContext_UpdateAndApplyParabolic(&param0->unk_48[0], &param0->unk_48[1], param0->unk_30) == 0) {
            ov12_02237E24(param0, 0);
            param0->unk_08++;
        }
        break;
    case 2:
        if ((ov12_02235EF0(param0->unk_90.type) == 1) && (param0->unk_D4 != NULL)) {
            if (PaletteFadeContext_IsActive(param0->unk_D4) == 1) {
                break;
            }

            PaletteFadeContext_Free(param0->unk_D4);
            param0->unk_28 = 1;

            return 0;
        } else {
            if (param0->unk_90.type >= 15) {
                param0->unk_28 = 1;

                return 0;
            }

            param0->unk_08++;
        }
        break;
    case 3:
        ManagedSprite_SetAnim(param0->unk_30, 1);
        MapObject_SetInitialFacingDirection(param0, 0);
        param0->unk_B8.unk_0C = 0;
        param0->unk_08++;
        break;
    default:
        if (param0->unk_B8.unk_0C == 15) {
            ManagedSprite_SetAnimationFrame(param0->unk_30, 2);

            {
                int v2;

                v2 = ManagedSprite_GetExplicitPaletteOffset(param0->unk_30);
                param0->unk_D4 = PaletteFadeContext_New(param0->unk_90.paletteSys, param0->unk_90.heapID, 2, v2 * 16, 16, -2, 2, 0, 14, 0xFFFF, 1002);
            }

            param0->unk_28 = 1;
        }

        if ((++param0->unk_B8.unk_0C) <= 15) {
            break;
        }

        if (PaletteFadeContext_IsActive(param0->unk_D4) == 1) {
            break;
        }

        PaletteFadeContext_Free(param0->unk_D4);

        return 0;
    }

    return 1;
}

extern const int Unk_ov12_0223ABBC[5][2];

BOOL ov12_02237474(BallRotation *param0);

BOOL ov12_02237608(BallRotation *param0);

BOOL ov12_02237694(BallRotation *param0);

void ov12_022376D0(SysTask *param0, void *param1);

BallRotation *ov12_02237728(BallThrow *param0);

BOOL ov12_022377F8(BallRotation *param0);

BOOL ov12_02237810(BallRotation *param0);

void ov12_02237828(BallRotation *param0, int param1);

BOOL ov12_0223782C(BallRotation *param0, int param1);

void ov12_0223783C(BallRotation *param0);

void ov12_0223786C(BallRotation *param0, int param1);

int ov12_02237890(BallRotation *param0);

void ov12_022378A0(BallRotation *param0);

void ov12_02237B14(BallRotation *param0, s16 *param1, s16 *param2);

void ov12_02237C54(BallRotation *param0);

void ov12_02237D8C(BallRotation *param0);

void ov12_02237E0C(BallRotation *param0, int param1);

void ov12_02237E18(BallRotation *param0, s16 param1, s16 param2);

void ov12_02237E24(BallRotation *param0, u16 param1);

void ov12_02237E30(BallRotation *param0, BOOL param1);

void ov12_02237E34(BallRotation *param0, int param1);

void ov12_02237E40(BallRotation *param0, int param1);

void ov12_02237E4C(BallRotation *param0, int param1);
