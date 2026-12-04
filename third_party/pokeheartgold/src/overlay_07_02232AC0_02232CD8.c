#include "global.h"
#include "overlay_07_ball_particle_effect.h"
#include "library/spl_emitter.h"

#include "particle_system.h"

#include "constants/heap.h"

#include "library/spl_texture.h"

#include "camera.h"

struct SPLEmitter;

struct SPLParticle;



void *sub_02015504(void);


void ov07_02232CD8(SPLEmitter *param0);

void ov07_02232CD8(SPLEmitter *param0) {
    BallParticleEffect *v0 = sub_02015504();

    {
        VecFx32 v1;
        int v2, v3;
        s16 v4, v5;

        v4 = (v0->params.x - 190 + 61);
        v5 = (70 - v0->params.y + (+30));
        v2 = v4 * 172;
        v3 = v5 * 172;

        VEC_Set(&v1, v2, v3, 0);
        SPL_SetEmitterPosition(param0, &v1);
    }
}
