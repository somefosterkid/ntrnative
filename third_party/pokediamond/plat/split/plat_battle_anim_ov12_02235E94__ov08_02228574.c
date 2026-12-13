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
#include "dpcall/Seal_GetYCoord.h"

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

void ov12_022363CC(SysTask *param0, void *param1);
void ov12_0223646C(BallCapsuleSealEffect *ballCapSealEff, SPLEmitterCallback param1);
void ov12_02236598(SPLEmitter *param0);
void ov12_022365D4(SPLEmitter *param0);
void ov12_02237C54(BallRotation *param0);
void ov12_02237D8C(BallRotation *param0);
void ov12_022378A0(BallRotation *param0);
void ov12_02237B14(BallRotation *param0, s16 *param1, s16 *param2);
BOOL ov12_02236F24(BallRotation *param0);
BOOL ov12_022371E4(BallRotation *param0);
BOOL ov12_02237608(BallRotation *param0);
BOOL ov12_02236F10(BallRotation *param0);
BOOL ov12_02237694(BallRotation *param0);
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

void ov12_02236384(BallCapsuleSealEffect *ballCapSealEff, SPLEmitterCallback param1)
{
    ballCapSealEff->isActive = 1;

    BattleAnimSystem_SetDefaultAlphaBlending();
    ov12_0223646C(ballCapSealEff, param1);

    ballCapSealEff->task = SysTask_Start(ov12_022363CC, ballCapSealEff, 1000);
}

void ov12_022363B4(BallCapsuleSealEffect *ballCapSealEff)
{
    ov12_02236384(ballCapSealEff, ov12_02236598);
}

BOOL ov12_022363C4(BallCapsuleSealEffect *ballCapSealEff)
{
    return ballCapSealEff->isActive;
}

void ov12_022363CC(SysTask *param0, void *ballCapSealEffPtr)
{
    int v0;
    BOOL v1;
    BallCapsuleSealEffect *ballCapSealEff = (BallCapsuleSealEffect *)ballCapSealEffPtr;

    v1 = 0;

    GF_ASSERT(ballCapSealEff->sealCount <= 9);

    for (v0 = 0; v0 < ballCapSealEff->sealCount; v0++) {
        if (ballCapSealEff->sealParticleSystems[v0] == NULL) {
            continue;
        }

        if ((ParticleSystem_GetActiveEmitterCount(ballCapSealEff->sealParticleSystems[v0]) == 0) && (ballCapSealEff->sealActiveFlags[v0] != 0)) {
            BattleParticleUtil_FreeParticleSystem(ballCapSealEff->sealParticleSystems[v0]);
            ballCapSealEff->sealParticleSystems[v0] = NULL;
            ballCapSealEff->sealActiveFlags[v0] = 0;
            continue;
        }

        v1 = 1;
    }

    if (v1 == 0) {
        ballCapSealEff->isActive = 0;
        SysTask_Done(param0);
    }
}

void ov12_02236428(BallCapsuleSealEffect *ballCapSealEff)
{
    Heap_Free(ballCapSealEff);
}

void ov12_02236430(SysTask *param0, void *param1)
{
    UnkStruct_02236430 *v0 = (UnkStruct_02236430 *)param1;

    if (v0->unk_04 == 0) {
        *(v0->unk_0C) = 1;
        ParticleSystem_CreateEmitterWithCallback(v0->unk_10, 0, v0->unk_18, v0);
        ParticleSystem_SetCameraProjection(v0->unk_10, 1);
        SysTask_Done(param0);
        Heap_Free(v0);
    } else {
        v0->unk_04--;
    }
}

void ov12_0223646C(BallCapsuleSealEffect *ballCapSealEff, SPLEmitterCallback param1)
{
    int v0, v1;
    int v2;
    int v3;

    if (ballCapSealEff->hasCapsule == 0) {
        v3 = ov12_02235F78(ballCapSealEff->ballType);

        for (v0 = 0; v0 < v3; v0++) {
            ParticleSystem_CreateEmitterWithCallback(ballCapSealEff->sealParticleSystems[0], v0, param1, ballCapSealEff);
        }

        ballCapSealEff->sealActiveFlags[0] = 1;
        ParticleSystem_SetCameraProjection(ballCapSealEff->sealParticleSystems[0], 1);
    } else {
        for (v0 = 0; v0 < ballCapSealEff->sealCount; v0++) {
            UnkStruct_02236430 *v4 = Heap_Alloc(ballCapSealEff->heapID, sizeof(UnkStruct_02236430));

            GF_ASSERT(v4 != NULL);

            v4->unk_00 = v0;
            v4->unk_08 = ballCapSealEff->ballCapCfg.battlerType;
            v4->unk_18 = ov12_022365D4;

            ballCapSealEff->sealActiveFlags[v0] = 0;

            v4->unk_0C = &ballCapSealEff->sealActiveFlags[v0];
            v4->unk_10 = ballCapSealEff->sealParticleSystems[v0];
            v4->unk_14 = ballCapSealEff->seals[v0];

            GF_ASSERT(v4->unk_14 != NULL);
            v4->unk_04 = ov12_02237EA0(v4->unk_14);

            SysTask_Start(ov12_02236430, v4, 1001);
        }
    }
}

void ov12_02236520(int param0, VecFx32 *param1)
{
    BattleAnimUtil_GetBattlerTypeWorldPos(param0, param1, 0, 1);

    {
        int v0;
        int v1;
        s16 v2;
        s16 v3;
        VecFx32 v4;

        switch (param0) {
        case 0:
            v2 = 0;
            v3 = -16;
            break;
        case 1:
            v2 = -15;
            v3 = -25;
            break;
        case 2:
            v2 = -8;
            v3 = -12;
            break;
        case 3:
            v2 = -14;
            v3 = -25;
            break;
        case 4:
            v2 = -8;
            v3 = -12;
            break;
        case 5:
        default:
            v2 = -16;
            v3 = -29;
            break;
        }

        v0 = 172 * ((+10) + v2);
        v1 = 172 * (32 + v3);

        VEC_Set(&v4, v0, v1, 0);

        param1->x -= v4.x;
        param1->y -= v4.y;
    }
}

void ov12_02236598(SPLEmitter *param0)
{
    int v0;
    BallCapsuleSealEffect *ballCapSealEff = ParticleSystem_GetEmitterCallbackParam();
    v0 = ballCapSealEff->ballCapCfg.battlerType;

    {
        VecFx32 v2;

        ov12_02236520(v0, &v2);
        SPLEmitter_SetPos(param0, &v2);
    }
}

void ov12_022365D4(SPLEmitter *param0)
{
    VecFx32 v0;
    int v1;
    BallCapsuleSealEffect *unused;
    UnkStruct_02236430 *v3 = ParticleSystem_GetEmitterCallbackParam();
    v1 = v3->unk_08;

    ov12_02236520(v1, &v0);

    {
        u8 v4;
        u8 v5, v6;
        s16 v7, v8;
        int v9, v10;
        VecFx32 v11;

        v4 = BallSeal_GetSealType(v3->unk_14);

        if (CapsuleMenu_IsAlphabetSeal(v4) == 1) {
            v5 = BallSeal_GetX(v3->unk_14);
            v6 = Seal_GetYCoord(v3->unk_14);
            v7 = (v5 - 190);
            v8 = (70 - v6 + (+30));
            v9 = v7 * 172;
            v10 = v8 * 172;

            VEC_Set(&v11, v9, v10, 0);

            v0.x += v11.x;
            v0.y += v11.y;
            v0.z += v11.z;
        } else {
            v5 = BallSeal_GetX(v3->unk_14);
            v6 = Seal_GetYCoord(v3->unk_14);
            v7 = (v5 - 190);
            v8 = (70 - v6 + (+30));
            v9 = v7 * 172;
            v10 = v8 * 172;

            VEC_Set(&v11, v9, v10, 0);

            v0.x += v11.x;
            v0.y += v11.y;
            v0.z += v11.z;
        }
    }

    SPLEmitter_SetPos(param0, &v0);
}

void ov12_02236648(SPLEmitter *param0)
{
    UnkStruct_ov12_02236648 *v0 = ParticleSystem_GetEmitterCallbackParam();

    {
        VecFx32 v1;
        int v2, v3;
        s16 v4, v5;

        v4 = (v0->unk_00.unk_00 - 190 + 61);
        v5 = (70 - v0->unk_00.unk_02 + (+30));
        v2 = v4 * 172;
        v3 = v5 * 172;

        VEC_Set(&v1, v2, v3, 0);
        SPLEmitter_SetPos(param0, &v1);
    }
}

UnkStruct_ov12_02236648 *ov12_02236690(UnkStruct_ov12_02236690 *param0)
{
    UnkStruct_ov12_02236648 *v0 = Heap_Alloc(param0->heapID, sizeof(UnkStruct_ov12_02236648));
    GF_ASSERT(v0 != NULL);

    v0->unk_00 = *param0;

    if (v0->unk_00.unk_10) {
        v0->unk_20 = ov12_02235F8C(0xFF + 20);
        v0->unk_1C = ov12_02235FA0(0xFF + 20);
    } else {
        v0->unk_20 = ov12_02235F8C(v0->unk_00.unk_04);
        v0->unk_1C = ov12_02235FA0(v0->unk_00.unk_04);
    }

    v0->unk_18 = BattleParticleUtil_CreateParticleSystemEx(v0->unk_00.heapID, 99, v0->unk_20, 0);

    return v0;
}

void ov12_022366F0(UnkStruct_ov12_02236648 *param0)
{
    int v0;
    int v1;
    UnkStruct_ov12_02236648 *v2 = param0;

    if (v2->unk_00.unk_0C == 0xFF) {
        if (v2->unk_00.unk_10) {
            for (v0 = 0; v0 < v2->unk_1C; v0++) {
                ParticleSystem_CreateEmitterWithCallback(v2->unk_18, v0, ov12_02236648, v2);
            }
        } else {
            for (v0 = 0; v0 < v2->unk_1C; v0++) {
                if (v0 == ov12_02235FB4(v2->unk_00.unk_04)) {
                    continue;
                }

                ParticleSystem_CreateEmitterWithCallback(v2->unk_18, v0, ov12_02236648, v2);
            }
        }
    } else {
        v1 = v2->unk_00.unk_0C;
        ParticleSystem_CreateEmitterWithCallback(v2->unk_18, v1, ov12_02236648, v2);
    }

    ParticleSystem_SetCameraProjection(v2->unk_18, 1);
}

BOOL ov12_02236764(UnkStruct_ov12_02236648 *param0)
{
    UnkStruct_ov12_02236648 *v0 = param0;

    if (ParticleSystem_GetActiveEmitterCount(v0->unk_18) == 0) {
        BattleParticleUtil_FreeParticleSystem(v0->unk_18);
        return 0;
    }

    return 1;
}

void ov12_02236780(UnkStruct_ov12_02236648 *param0)
{
    Heap_Free(param0);
}

extern BOOL (*const Unk_ov12_0223AB84[6])(BallRotation *);

BOOL ov12_02236788(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 1);
    }

    v0 = ov12_0223782C(param0, 2);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_022367B0(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 3);
    }

    v0 = ov12_0223782C(param0, 4);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_022367D8(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 5);
    }

    v0 = ov12_0223782C(param0, 6);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_02236800(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 7);
    }

    v0 = ov12_0223782C(param0, 14);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_02236828(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 15);
    }

    v0 = ov12_0223782C(param0, 18);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_02236850(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 19);
    }

    v0 = ov12_0223782C(param0, 27);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_02236878(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 21);
    }

    v0 = ov12_0223782C(param0, 22);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

BOOL ov12_022368A0(BallRotation *param0)
{
    BOOL v0;

    if (param0->unk_04 == 0) {
        param0->unk_04++;
        ov12_02237828(param0, 23);
    }

    v0 = ov12_0223782C(param0, 27);

    if (v0 == 1) {
        return 0;
    }

    return 1;
}

extern BOOL (*const Unk_ov12_0223AB9C[8])(BallRotation *);

void ov12_022368C8(BallRotation *param0, int param1)
{
    param0->unk_00 = param1;
    param0->unk_04 = 0;
}

BOOL ov12_022368D0(BallRotation *param0, int param1)
{
    BOOL v0 = Unk_ov12_0223AB9C[param0->unk_00](param0);
    return v0;
}

void ov12_022368E4(BallRotation *param0, int param1)
{
    param0->unk_14 = param1;
    param0->unk_08 = 0;
    param0->unk_0C = 0;
    param0->unk_10 = 0;
}

BOOL ov12_022368F0(BallRotation *param0)
{
    return 1;
}

BOOL ov12_022368F4(BallRotation *param0)
{
    BOOL v0 = ov12_02236F24(param0);

    if (v0 == 0) {
        ov12_022368E4(param0, 2);
    }

    return 1;
}

BOOL ov12_0223690C(BallRotation *param0)
{
    ov12_022368E4(param0, 3);
    return 1;
}

BOOL ov12_02236918(BallRotation *param0)
{
    switch (param0->unk_08) {
    case 0:
        ManagedSprite_SetAnim(param0->unk_30, 1);
        {
            UnkStruct_ov12_02236690 v0;

            v0.unk_04 = param0->unk_90.ballID;
            v0.heapID = param0->unk_90.heapID;
            v0.unk_0C = 0xFF;
            v0.unk_10 = 0;

            ManagedSprite_GetPositionXY(param0->unk_30, &v0.unk_00, &v0.unk_02);

            param0->unk_D8 = BattleMonOBJData_NewAll(param0->unk_90.battleSys, param0->unk_90.heapID);
            param0->unk_D0 = ov12_02236690(&v0);
        }
        param0->unk_08++;
        break;
    case 1: {
        int v1 = ManagedSprite_GetAnimationFrame(param0->unk_30);

        if (v1 >= 2) {
            param0->unk_24 = 0;
            param0->unk_08++;
        }
    } break;
    case 2:
        ov12_022366F0(param0->unk_D0);
        BattleMonOBJData_Free(param0->unk_D8);
        param0->unk_08++;
        break;
    case 3: {
        if (ov12_02236764(param0->unk_D0) == 0) {
            ManagedSprite_SetAnimationFrame(param0->unk_30, 0);
            ov12_02236780(param0->unk_D0);
            param0->unk_08++;
        }
    } break;
    default:
        ov12_022368E4(param0, 4);
        break;
    }

    return 1;
}

BOOL ov12_022369F8(BallRotation *param0)
{
    return 1;
}

BOOL ov12_022369FC(BallRotation *param0)
{
    BOOL v0;

    switch (param0->unk_0C) {
    case 0:
        ManagedSprite_GetPositionXY(param0->unk_30, &param0->unk_B8.unk_00, &param0->unk_B8.unk_02);
        param0->unk_B8.unk_04 = 60;
        param0->unk_B8.unk_06 = 180;
        param0->unk_B8.unk_08 = 10;
        param0->unk_B8.unk_10 = 12;
        param0->unk_0C++;
        break;
    default: {
        v0 = ov12_02236F24(param0);

        if (v0 == 0) {
            ov12_022368E4(param0, 6);
        }
    } break;
    }

    return 1;
}

BOOL ov12_02236A50(BallRotation *param0)
{
    return 1;
}

BOOL ov12_02236A54(BallRotation *param0)
{
    ov12_022368E4(param0, 8);
    return 1;
}

BOOL ov12_02236A60(BallRotation *param0)
{
    ov12_022368E4(param0, 9);
    return 1;
}

BOOL ov12_02236A6C(BallRotation *param0)
{
    switch (param0->unk_08) {
    case 0:

    {
        int v0;

        v0 = ManagedSprite_GetExplicitPaletteOffset(param0->unk_30);
        PaletteData_StartFade(param0->unk_90.paletteSys, 0x4, 1 << v0, -1, 0, 12, 0x37F);

        param0->unk_08++;
    } break;
    case 1:
        if (PaletteData_GetSelectedBuffersMask(param0->unk_90.paletteSys) != 0) {
            break;
        }

        {
            int v1;

            v1 = ManagedSprite_GetExplicitPaletteOffset(param0->unk_30);
            PaletteData_StartFade(param0->unk_90.paletteSys, 0x4, 1 << v1, -1, 12, 0, 0x37F);
        }

        param0->unk_08++;
        break;
    default:
        if (PaletteData_GetSelectedBuffersMask(param0->unk_90.paletteSys) != 0) {
            break;
        }

        ov12_022368E4(param0, 10);
        break;
    }

    return 1;
}

BOOL ov12_02236B14(BallRotation *param0)
{
    ov12_022368E4(param0, 11);
    return 1;
}

BOOL ov12_02236B20(BallRotation *param0)
{
    switch (param0->unk_08) {
    case 0:
        if ((++param0->unk_0C) < 1) {
            break;
        }

        {
            s16 v0, v1;

            ManagedSprite_GetPositionXY(param0->unk_30, &v0, &v1);
            PosLerpContext_Init(&param0->unk_48[0], v0, v0, v1, v1 + 32, 32 / 3);

            param0->unk_08++;
        }
        break;
    case 1:
        if (PosLerpContext_UpdateAndApplyToSprite(&param0->unk_48[0], param0->unk_30) == 0) {
            param0->unk_08++;

            ov12_022368E4(param0, 13);
        }
        break;
    default:
        break;
    }

    return 1;
}

BOOL ov12_02236B94(BallRotation *param0)
{
    return 1;
}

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

BOOL ov12_02236F24(BallRotation *param0);

BOOL ov12_022371E4(BallRotation *param0);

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
