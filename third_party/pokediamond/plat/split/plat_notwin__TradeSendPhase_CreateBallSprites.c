/* TradeSendPhase_CreateBallSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum trade_sequence + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"
#include "graphics.h"
#include "narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "string_gf.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_022393A4.h"

void TradeSendPhase_CreateBallSprites(TradeSendPhase *tsPhase)
{
    NNSG2dImagePaletteProxy plttProxy;
    NNSG2dImageProxy imgProxy;
    SpriteResourcesHeader header;

    SpriteAnimResources_Load(&tsPhase->animResources, 93, 7, 8);

    NNS_G2dInitImagePaletteProxy(&plttProxy);
    NNS_G2dInitImageProxy(&imgProxy);

    Graphics_LoadImageMapping(93, 9, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &imgProxy);
    Graphics_LoadPartialPalette(93, 10, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &plttProxy);

    SpriteResourcesHeader_InitFromAnimResources(&header, &tsPhase->animResources, &imgProxy, &plttProxy, 2);

    tsPhase->sprites[0] = TradeSequence_AddSprite(tsPhase->sequenceData, &header, 128, 100, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
    tsPhase->sprites[1] = TradeSequence_AddSprite(tsPhase->sequenceData, &header, 128, 90, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetExplicitPriority(tsPhase->sprites[1], 1);
    Sprite_SetDrawFlag(tsPhase->sprites[0], FALSE);
    Sprite_SetDrawFlag(tsPhase->sprites[1], FALSE);
}
