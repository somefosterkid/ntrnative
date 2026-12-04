#include "global.h"
struct UnkBallData;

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

struct UnkBallData;

struct BattleMonOBJData;

struct PaletteFadeContext;

struct ParticleSystem;


typedef struct BattleMonOBJData BattleMonOBJData;


void ov07_022344C4(BallRotation *param0, u16 param1);

void ov07_022344DC(struct UnkBallData *arg0, s32 arg1);

void ov07_022344C4(BallRotation *param0, u16 param1) {
    ManagedSprite_SetDrawPriority(param0->unk_30, param1);
}

void ov07_022344D0(BallRotation *param0, u16 param1);

void ov07_022344D0(BallRotation *param0, u16 param1) {
    ManagedSprite_SetPriority(param0->unk_30, param1);
}

void ov07_022344DC(UnkBallData *arg0, s32 arg1) {
    *((s32 *)&arg0->unk_DC) = arg1;
}
