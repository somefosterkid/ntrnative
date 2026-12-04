#include "global.h"

#include "battle/battle.h"
#include "library/spl_emitter.h"

#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_manager.h"
#include "overlay_07_ball_rotation.h"
#include "particle_system.h"
#include "overlay_07_battle_anim_common.h"
#include "overlay_07_value_lerp_context.h"
#include "overlay_07_palette_fade.h"

struct UnkBallData;

struct BattleMonOBJData;

struct PaletteFadeContext;

struct ParticleSystem;


typedef struct BattleMonOBJData BattleMonOBJData;


BOOL ov07_022335B4(BallRotation *param0);

void ov07_02232F74(BallRotation *param0, int param1);

BOOL ov07_0223308C(BallRotation *param0);

struct OverlayManager;
BOOL ov07_022330E0(OverlayManager *appMan, int *state);

BOOL ov07_0223308C(BallRotation *param0) {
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
        v0 = ov07_022335B4(param0);

        if (v0 == 0) {
            ov07_02232F74(param0, 6);
        }
    } break;
    }

    return 1;
}

BOOL ov07_022330E0(OverlayManager *appMan, int *state) {
    return 1;
}
