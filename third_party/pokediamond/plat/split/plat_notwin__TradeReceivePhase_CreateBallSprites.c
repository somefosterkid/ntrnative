/* TradeReceivePhase_CreateBallSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum trade_sequence + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/main.h"
#include "graphics.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"

#include "../notwin/ov81_0223C854.h"

void TradeReceivePhase_CreateBallSprites(TradeReceivePhase *trPhase)
{
    NNSG2dImagePaletteProxy plttProxy;
    NNSG2dImageProxy imgProxy;
    SpriteResourcesHeader header;

    SpriteAnimResources_Load(&trPhase->animResources, 93, 7, 8);

    NNS_G2dInitImagePaletteProxy(&plttProxy);
    NNS_G2dInitImageProxy(&imgProxy);

    Graphics_LoadImageMapping(93, 9, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &imgProxy);
    Graphics_LoadPartialPalette(93, 10, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &plttProxy);

    SpriteResourcesHeader_InitFromAnimResources(&header, &trPhase->animResources, &imgProxy, &plttProxy, 2);

    trPhase->sprites[0] = TradeSequence_AddSprite(trPhase->sequenceData, &header, 128, 100, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
    trPhase->sprites[1] = TradeSequence_AddSprite(trPhase->sequenceData, &header, 128, 90, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetExplicitPriority(trPhase->sprites[1], 1);
    Sprite_SetDrawFlag(trPhase->sprites[0], FALSE);
    Sprite_SetDrawFlag(trPhase->sprites[1], FALSE);
}
