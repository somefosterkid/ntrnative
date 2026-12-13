#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "spl_internal.h"
#include "spl_random.h"

void SPLAnim_Scale(SPLParticle *ptcl, SPLResource *res, int lifeRate)
{
    SPLScaleAnim *scaleAnim = res->scaleAnim;
    int in = scaleAnim->curve.in;
    int out = scaleAnim->curve.out;

    if (lifeRate < in) {
        fx16 start = scaleAnim->start;
        fx16 mid = scaleAnim->mid;
        ptcl->animScale = start + ((lifeRate * (mid - start)) / in);
    } else if (lifeRate < out) {
        ptcl->animScale = scaleAnim->mid;
    } else {
        fx16 mid = scaleAnim->mid;
        fx16 end = scaleAnim->end;
        ptcl->animScale = end + (((lifeRate - 255) * (end - mid)) / (255 - out));
    }
}

void SPLAnim_Color(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Alpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Texture(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildScale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildAlpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);
