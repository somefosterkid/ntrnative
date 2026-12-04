#include "global.h"

#include "overlay_07_ball_particle_effect.h"
#include "unk_02014DA0.h"

s32 ov07_02232644(s32);

void ov07_02232CD8(SPLEmitter *);


void ov07_02232D80(BallParticleEffect *arg) {
    s32 res_no;
    s32 v0;
    s32 v1;

    res_no = arg->params.resourceIndex;
    if (res_no == 0xFF) {
        if (arg->params.useDefaultFile != 0) {
            v0 = 0;
            if (arg->resourceCount > 0) {
                do {
                    sub_02015494(arg->particleSystem, v0, ov07_02232CD8, arg);
                    v0 += 1;
                } while (v0 < arg->resourceCount);
            }
        } else {
            v1 = 0;
            if (arg->resourceCount > 0) {
                do {
                    if (v1 != ov07_02232644(arg->params.ballId)) {
                        sub_02015494(arg->particleSystem, v1, ov07_02232CD8, arg);
                    }
                    v1 += 1;
                } while (v1 < arg->resourceCount);
            }
        }
    } else {
        sub_02015494(arg->particleSystem, res_no, ov07_02232CD8, arg);
    }
    sub_02015528(arg->particleSystem, 1);
}

void *ov07_0221FF2C(ParticleSystem *);


BOOL ov07_02232DF4(BallParticleEffect *arg0) {
    if (sub_020154B0(arg0->particleSystem) == 0) {
        ov07_0221FF2C(arg0->particleSystem);
        return 0;
    }
    return 1;
}
