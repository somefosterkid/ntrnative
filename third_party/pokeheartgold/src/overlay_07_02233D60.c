#include "global.h"

#include "overlay_07_ball_rotation.h"

#include "battle/battle.h"
#include "library/spl_emitter.h"

#include "sprite_system.h"
#include "sys_task.h"
#include "error_handling.h"
#include "heap.h"
#include "math_util.h"
#include "sys_task_api.h"


struct BattleMonOBJData;

struct PaletteFadeContext;

struct ParticleSystem;


typedef struct BattleMonOBJData BattleMonOBJData;

typedef struct ParticleSystem ParticleSystem;


typedef struct PaletteFadeContext PaletteFadeContext;


extern BOOL (*const ov07_022371A0[6])(BallRotation *);

void ov07_02233D60(SysTask *param0, void *param1);

void ov07_0221C69C(void);
void ov07_022342E4(BallRotation *param0);
void ov07_0223441C(BallRotation *param0);
void ov07_02233F30(BallRotation *param0);
BOOL ov07_022325BC(int param0);
BallRotation *ov07_02233DB8(BallThrow *param0);
BOOL ov07_02233E88(BallRotation *param0);
BOOL ov07_02233EA0(BallRotation *param0);

void ov07_02233EB8(BallRotation *arg0, s32 arg1);
s32 ov07_02233EBC(BallRotation *arg0, s32 arg1);

void ov07_02233D60(SysTask *param0, void *param1) {
    BOOL v0;
    BallRotation *v1 = (BallRotation *)param1;

    if (v1->unk_1C == 0) {
        return;
    }

    if (v1->unk_DC > 0) {
        v1->unk_DC--;
        SpriteSystem_DrawSprites(v1->unk_2C);
        return;
    }

    v0 = ov07_022371A0[v1->unk_90.mode](v1);

    if (v0 == 0) {
        v1->unk_1C = 0;
    }

    if (v1->unk_24 == 1) {
        ManagedSprite_TickFrame(v1->unk_30);
    }

    SpriteSystem_DrawSprites(v1->unk_2C);
}

BallRotation *ov07_02233DB8(BallThrow *param0) {
    BallRotation *v0 = NULL;

    v0 = Heap_Alloc(param0->heapID, sizeof(BallRotation));
    MI_CpuClear8(v0, sizeof(BallRotation));

    GF_ASSERT(v0 != NULL);

    v0->unk_90 = (*param0);
    v0->unk_08 = 0;
    v0->unk_10 = 0;
    v0->unk_0C = 0;
    v0->unk_14 = 0;
    v0->unk_18 = 0;
    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_2C = SpriteManager_New(v0->unk_90.spriteSystem);
    v0->unk_DC = 0;
    v0->unk_24 = ov07_022325BC(v0->unk_90.type);
    v0->unk_B8.unk_0C = 0;
    v0->unk_20 = 16;
    v0->unk_21 = 0;

    ov07_0221C69C();

    {
        int v1;

        v1 = LCRandom() % 2;

        if (v1) {
            v0->unk_22 = +1;
        } else {
            v0->unk_22 = -1;
        }
    }

    ov07_022342E4(v0);
    ov07_0223441C(v0);
    ov07_02233F30(v0);

    v0->unk_1C = 1;
    v0->unk_28 = 0;
    v0->unk_CC = SysTask_CreateOnMainQueue(ov07_02233D60, v0, 1000);

    return v0;
}

BOOL ov07_02233E88(BallRotation *param0) {
    GF_ASSERT(param0 != NULL);
    return param0->unk_1C ? 1 : 0;
}

BOOL ov07_02233EA0(BallRotation *param0) {
    GF_ASSERT(param0 != NULL);
    return param0->unk_28 ? 1 : 0;
}

void ov07_02233EB8(BallRotation *arg0, s32 arg1) {
    arg0->unk_14 = arg1;
}

s32 ov07_02233EBC(BallRotation *arg0, s32 arg1) {
    if (arg0->unk_14 == arg1) {
        return 1;
    }
    return 0;
}
