#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "spl_internal.h"
#include "spl_random.h"

void SPLAnim_Scale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Color(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Alpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Texture(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildScale(SPLParticle *ptcl, SPLResource *res, int lifeRate)
{
    ptcl->animScale = res->childResource->endScale + ((res->childResource->endScale - FX16_ONE) * (lifeRate - 255)) / 255;
}

void SPLAnim_ChildAlpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);
