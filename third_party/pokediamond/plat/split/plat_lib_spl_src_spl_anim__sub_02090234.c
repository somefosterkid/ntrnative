#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "spl_internal.h"
#include "spl_random.h"

void SPLAnim_Scale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Color(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Alpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_Texture(SPLParticle *ptcl, SPLResource *res, int lifeRate)
{
    SPLTexAnim *texAnim = res->texAnim;
    for (int i = 0; i < texAnim->param.frameCount; i++) {
        if (lifeRate < texAnim->param.step * (i + 1)) {
            ptcl->texture = texAnim->textures[i];
            return;
        }
    }
}

void SPLAnim_ChildScale(SPLParticle *ptcl, SPLResource *res, int lifeRate);

void SPLAnim_ChildAlpha(SPLParticle *ptcl, SPLResource *res, int lifeRate);
