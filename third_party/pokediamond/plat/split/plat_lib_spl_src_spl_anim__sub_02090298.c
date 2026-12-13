#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "spl_internal.h"
#include "spl_random.h"

void SPLAnim_Scale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Color(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Alpha(SPLParticle *ptcl, SPLResource *res, int lifeRate)
{
    u32 value;
    SPLAlphaAnim *alphaAnim = res->alphaAnim;
    int in = alphaAnim->curve.in;
    int out = alphaAnim->curve.out;

    if (lifeRate < in) {
        value = (lifeRate * (alphaAnim->alpha.mid - alphaAnim->alpha.start)) / in;
        value += alphaAnim->alpha.start;
    } else if (lifeRate < out) {
        value = alphaAnim->alpha.mid;
    } else {
        value = ((lifeRate - 255) * (alphaAnim->alpha.end - alphaAnim->alpha.mid)) / (255 - out);
        value += alphaAnim->alpha.end;
    }

    ptcl->visibility.animAlpha = SPLRandom_ScaledRangeFX32(value, alphaAnim->flags.randomRange);
}

void SPLAnim_Texture(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildScale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildAlpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);
