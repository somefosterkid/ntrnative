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


void ov07_02232F74(BallRotation *param0, int param1);

BOOL ov07_0223349C(BallRotation *param0);

BOOL ov07_0223349C(BallRotation *param0) {
    switch (param0->unk_08) {
    case 0: {
        int v0;

        v0 = ManagedSprite_GetPaletteOverrideOffset(param0->unk_30);
        PaletteData_BeginPaletteFade(param0->unk_90.paletteData, 0x4, 1 << v0, -5, 10, 0, 0x0);
    }
        param0->unk_08++;
        break;
    case 1:
        if (PaletteData_GetSelectedBuffersBitmask(param0->unk_90.paletteData) != 0) {
            break;
        }

        param0->unk_08++;
        break;
    default:
        ov07_02232F74(param0, 24);
        break;
    }

    return 1;
}
