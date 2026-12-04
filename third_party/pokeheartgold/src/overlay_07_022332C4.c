#include "global.h"

#include "overlay_manager.h"
#include "constants/heap.h"
#include "battle/battle.h"
#include "library/spl_emitter.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_07_ball_rotation.h"
#include "particle_system.h"
#include "overlay_07_battle_anim_common.h"
#include "overlay_07_value_lerp_context.h"
#include "overlay_07_palette_fade.h"

struct OverlayManager;

BOOL ov07_022332C4(OverlayManager *appMan, int *state);

struct UnkBallData;
struct BattleMonOBJData;
struct PaletteFadeContext;
struct ParticleSystem;
typedef struct BattleMonOBJData BattleMonOBJData;
void ov07_02232F74(BallRotation *param0, int param1);
BOOL ov07_022332C8(BallRotation *param0);

BOOL ov07_022332C4(OverlayManager *appMan, int *state) {
    return 1;
}

BOOL ov07_022332C8(BallRotation *param0) {
    param0->unk_0C++;

    if (param0->unk_0C >= 14) {
        param0->unk_08++;
        param0->unk_0C = 0;
        ov07_02232F74(param0, 16);
    }

    return 1;
}
