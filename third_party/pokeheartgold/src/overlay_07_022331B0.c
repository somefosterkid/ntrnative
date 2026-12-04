#include "global.h"

#include "overlay_07_ball_rotation.h"

#include "constants/heap.h"

#include "battle/battle.h"
#include "library/spl_emitter.h"

#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "overlay_manager.h"


struct BattleMonOBJData;

struct PaletteFadeContext;

struct ParticleSystem;


typedef struct BattleMonOBJData BattleMonOBJData;

typedef struct ParticleSystem ParticleSystem;


typedef struct PaletteFadeContext PaletteFadeContext;

void ov07_02222268(XYTransformContext *ctx, s16 sx, s16 ex, s16 sy, s16 ey, u16 steps);

BOOL ov07_022222F0(XYTransformContext *ctx, ManagedSprite *sprite);


void ov07_02232F74(BallRotation *param0, int param1);

BOOL ov07_022331B0(BallRotation *param0);

struct ApplicationManager;
typedef struct ApplicationManager ApplicationManager;
struct ApplicationManager {
    OverlayManagerTemplate template;
    int execState;
    int procState;
    void *args;
    void *data;
    ApplicationManager *parent;
    ApplicationManager *child;
};
BOOL ov07_02233224(ApplicationManager *appMan, int *state);

BOOL ov07_022331B0(BallRotation *param0) {
    switch (param0->unk_08) {
    case 0:
        if ((++param0->unk_0C) < 1) {
            break;
        }

        {
            s16 v0, v1;

            ManagedSprite_GetPositionXY(param0->unk_30, &v0, &v1);
            ov07_02222268(&param0->unk_48[0], v0, v0, v1, v1 + 32, 32 / 3);

            param0->unk_08++;
        }
        break;
    case 1:
        if (ov07_022222F0(&param0->unk_48[0], param0->unk_30) == 0) {
            param0->unk_08++;

            ov07_02232F74(param0, 13);
        }
        break;
    default:
        break;
    }

    return 1;
}

BOOL ov07_02233224(ApplicationManager *appMan, int *state) {
    return 1;
}
