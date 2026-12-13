#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "spl_internal.h"
#include "spl_random.h"

void SPLAnim_Scale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Color(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Alpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Texture(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildScale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildAlpha(SPLParticle *ptcl, SPLResource *res, int lifeRate)
{
    ptcl->visibility.animAlpha = ((255 - lifeRate) * 31) / 255;
}
