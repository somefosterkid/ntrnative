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

void ov12_02237D8C(BallRotation *param0)
{
    int v0;
    SpriteTemplate v1;
    int v2;

    ov12_02237B14(param0, &v1.x, &v1.y);

    v1.z = 0;
    v1.animIdx = 0;
    v1.priority = 0;
    v1.plttIdx = 0;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v1.bgPriority = param0->unk_90.bgPrio;
    v1.vramTransfer = FALSE;

    for (v0 = 0; v0 < 6; v0++) {
        v1.resources[v0] = param0->unk_90.target + 6000;
    }

    param0->unk_30 = SpriteSystem_NewSprite(param0->unk_90.cellActorSys, param0->unk_2C, &v1);

    ManagedSprite_SetDrawFlag(param0->unk_30, TRUE);
    ManagedSprite_SetAffineOverwriteMode(param0->unk_30, AFFINE_OVERWRITE_MODE_DOUBLE);
    ManagedSprite_SetAnimationFrame(param0->unk_30, 0);
    ManagedSprite_SetAnim(param0->unk_30, 0);
    ManagedSprite_TickFrame(param0->unk_30);

    BattleAnimSystem_SetDefaultAlphaBlending();
}

void ov12_02237E0C(BallRotation *param0, int param1)
{
    ManagedSprite_SetDrawFlag(param0->unk_30, param1);
}

void ov12_02237E18(BallRotation *param0, s16 param1, s16 param2)
{
    ManagedSprite_SetPositionXY(param0->unk_30, param1, param2);
}

void ov12_02237E24(BallRotation *param0, u16 param1)
{
    ManagedSprite_SetAffineZRotation(param0->unk_30, param1);
}

void ov12_02237E30(BallRotation *param0, BOOL param1)
{
    param0->unk_24 = param1;
}

void ov12_02237E34(BallRotation *param0, int param1)
{
    ManagedSprite_SetPriority(param0->unk_30, param1);
}

void ov12_02237E40(BallRotation *param0, int param1)
{
    ManagedSprite_SetExplicitPriority(param0->unk_30, param1);
}

void ov12_02237E4C(BallRotation *param0, int param1)
{
    param0->unk_DC = param1;
}
