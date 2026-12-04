#include "global.h"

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


extern BOOL (*const ov07_0223729C[28])(BallRotation *);

BOOL ov07_022335A0(BallRotation *param0);

BOOL ov07_022335A0(BallRotation *param0) {
    BOOL v0 = ov07_0223729C[param0->unk_14](param0);
    return v0;
}
