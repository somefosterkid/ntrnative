#include "global.h"

#include "overlay_07_ball_rotation.h"

#include "constants/heap.h"

#include "battle/battle.h"
#include "overlay_07_ball_particle_effect.h"
#include "library/spl_emitter.h"

#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_manager.h"
#include "particle_system.h"
#include "overlay_07_battle_anim_common.h"
#include "overlay_07_value_lerp_context.h"
#include "overlay_07_palette_fade.h"


struct BattleMonOBJData;

struct PaletteFadeContext;

struct ParticleSystem;


typedef struct BattleMonOBJData BattleMonOBJData;

BattleMonOBJData *ov07_0221FDFC(BattleSystem *battleSys, enum HeapID heapID);

void ov07_0221FE08(BattleMonOBJData *btlMonObjData);


void ov07_02232F74(BallRotation *param0, int param1);

BOOL ov07_02232FA8(BallRotation *param0);

struct OverlayManager;
BOOL ov07_02233088(OverlayManager *appMan, int *state);

BOOL ov07_02232FA8(BallRotation *param0) {
    switch (param0->unk_08) {
    case 0:
        ManagedSprite_SetAnim(param0->unk_30, 1);
        {
            BallParticleEffectParams v0;

            v0.ballId = param0->unk_90.ball;
            v0.heapID = param0->unk_90.heapID;
            v0.resourceIndex = 0xFF;
            v0.useDefaultFile = 0;

            ManagedSprite_GetPositionXY(param0->unk_30, &v0.x, &v0.y);

            param0->unk_D8 = ov07_0221FDFC(param0->unk_90.battleSystem, param0->unk_90.heapID);
            param0->unk_D0 = ov07_02232D20(&v0);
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
        ov07_02232D80(param0->unk_D0);
        ov07_0221FE08(param0->unk_D8);
        param0->unk_08++;
        break;
    case 3: {
        if (ov07_02232DF4(param0->unk_D0) == 0) {
            ManagedSprite_SetAnimationFrame(param0->unk_30, 0);
            ov07_02232E10(param0->unk_D0);
            param0->unk_08++;
        }
    } break;
    default:
        ov07_02232F74(param0, 4);
        break;
    }

    return 1;
}

BOOL ov07_02233088(OverlayManager *appMan, int *state) {
    return 1;
}
