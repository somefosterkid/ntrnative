#include "nitro/types.h"
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/fx/fx_trig.h>

#include "spl_emitter.h"
#include "spl_internal.h"
#include "spl_list.h"
#include "spl_particle.h"
#include "spl_random.h"
#include "spl_resource.h"

void SPLEmitter_ComputeOrthogonalAxes(SPLEmitter *emtr);
void SPLUtil_TiltCoordinates(VecFx32 *ptclPos, VecFx32 *pos, SPLEmitter *emtr);

extern VecFx16 sUpVector;

void SPLEmitter_ComputeOrthogonalAxes(SPLEmitter *emtr)
{
    VecFx16 vec = sUpVector, axis;

    switch (emtr->resource->header->flags.circleAxis) {
    case SPL_CIRCLE_AXIS_X:
        axis.x = FX32_ONE;
        axis.y = 0;
        axis.z = 0;
        break;
    case SPL_CIRCLE_AXIS_Y:
        axis.x = 0;
        axis.y = FX32_ONE;
        axis.z = 0;
        break;
    case SPL_CIRCLE_AXIS_Z:
        axis.x = 0;
        axis.y = 0;
        axis.z = FX32_ONE;
        break;
    default: // SPL_CIRCLE_AXIS_EMITTER
        VEC_Fx16Normalize(&emtr->axis, &axis);
        break;
    }

    fx32 dot = VEC_Fx16DotProduct(&vec, &axis);
    if (dot == FX32_ONE || dot == -FX32_ONE) {
        vec.x = FX32_ONE;
        vec.y = 0;
        vec.z = 0;
    }

    emtr->crossAxis1.x = FX_MUL(axis.y, vec.z) - FX_MUL(axis.z, vec.y);
    emtr->crossAxis1.y = FX_MUL(axis.z, vec.x) - FX_MUL(axis.x, vec.z);
    emtr->crossAxis1.z = FX_MUL(axis.x, vec.y) - FX_MUL(axis.y, vec.x);

    emtr->crossAxis2.x = FX_MUL(axis.y, emtr->crossAxis1.z) - FX_MUL(axis.z, emtr->crossAxis1.y);
    emtr->crossAxis2.y = FX_MUL(axis.z, emtr->crossAxis1.x) - FX_MUL(axis.x, emtr->crossAxis1.z);
    emtr->crossAxis2.z = FX_MUL(axis.x, emtr->crossAxis1.y) - FX_MUL(axis.y, emtr->crossAxis1.x);

    VEC_Fx16Normalize(&emtr->crossAxis1, &emtr->crossAxis1);
    VEC_Fx16Normalize(&emtr->crossAxis2, &emtr->crossAxis2);
}

// Tilt the coordinates of a particle based on the emitter's axis
void SPLUtil_TiltCoordinates(VecFx32 *ptclPos, VecFx32 *pos, SPLEmitter *emtr);

void SPLEmitter_EmitParticles(SPLEmitter *emtr, SPLParticleList *list);

void SPLEmitter_EmitChildren(SPLParticle *ptcl, SPLEmitter *emtr, SPLParticleList *list);
