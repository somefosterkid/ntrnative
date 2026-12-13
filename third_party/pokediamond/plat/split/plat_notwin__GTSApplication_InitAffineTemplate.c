/* GTSApplication_InitAffineTemplate: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "gts_application/gts.h"
#include "nitro/fx/fx_const.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"

void GTSApplication_InitAffineTemplate(AffineSpriteListTemplate *template, GTSApplicationState *appState, SpriteResourcesHeader *spriteResourceHeader, enum NNS_G2D_VRAM_TYPE vramType)
{
    template->list = appState->spriteList;
    template->resourceData = spriteResourceHeader;
    template->position.z = 0;
    template->affineScale.x = FX32_ONE;
    template->affineScale.y = FX32_ONE;
    template->affineScale.z = FX32_ONE;
    template->affineZRotation = 0;
    template->priority = 1;
    template->vramType = vramType;
    template->heapID = HEAP_ID_62;
}
