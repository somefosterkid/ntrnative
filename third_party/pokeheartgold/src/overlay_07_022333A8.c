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


int ov07_02232644(int param0);

void ov07_02232F74(BallRotation *param0, int param1);

BOOL ov07_022333A8(BallRotation *param0);

struct OverlayManager;
BOOL ov07_02233498(OverlayManager *appMan, int *state);

BOOL ov07_022333A8(BallRotation *param0) {
    switch (param0->unk_08) {
    case 0:

    {
        int v0;

        v0 = ManagedSprite_GetPaletteOverrideOffset(param0->unk_30);
        PaletteData_BeginPaletteFade(param0->unk_90.paletteData, 0x4, 1 << v0, -5, 0, 10, 0x0);

        param0->unk_08++;
    } break;
    case 1:
        if (PaletteData_GetSelectedBuffersBitmask(param0->unk_90.paletteData) != 0) {
            break;
        }

        {
            BallParticleEffectParams v1;

            v1.ballId = param0->unk_90.ball;
            v1.heapID = param0->unk_90.heapID;
            v1.resourceIndex = ov07_02232644(v1.ballId);
            v1.useDefaultFile = 0;

            ManagedSprite_GetPositionXY(param0->unk_30, &v1.x, &v1.y);
            param0->unk_D0 = ov07_02232D20(&v1);
        }
        param0->unk_08++;
        break;
    case 2:
        ov07_02232D80(param0->unk_D0);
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
        if (PaletteData_GetSelectedBuffersBitmask(param0->unk_90.paletteData) != 0) {
            break;
        }

        ov07_02232F74(param0, 22);
        break;
    }

    return 1;
}

BOOL ov07_02233498(OverlayManager *appMan, int *state) {
    return 1;
}
