/* TradeRoom_InitSpriteRendering: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "nnsys/g2d/g2d_Image.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom) {
    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 127, 0, 32, 0, 127, 0, 32, 26);

    tradeRoom->spriteList = SpriteList_InitRendering(45, &tradeRoom->spriteRenderer, HEAP_ID_TRADE_ROOM);

    for (int i = 0; i < 4; i++) {
        tradeRoom->spriteResourceCollections[i] = SpriteResourceCollection_New(2, i, HEAP_ID_TRADE_ROOM);
    }

    tradeRoom->spriteResources[0][0] = SpriteResourceCollection_AddTiles(tradeRoom->spriteResourceCollections[0], NARC_INDEX_DATA__TRADELIST, 7, 1, 0, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[0][1] = SpriteResourceCollection_AddPalette(tradeRoom->spriteResourceCollections[1], NARC_INDEX_DATA__TRADELIST, 0, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 9, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[0][2] = SpriteResourceCollection_Add(tradeRoom->spriteResourceCollections[2], NARC_INDEX_DATA__TRADELIST, 8, 1, 0, 2, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[0][3] = SpriteResourceCollection_Add(tradeRoom->spriteResourceCollections[3], NARC_INDEX_DATA__TRADELIST, 9, 1, 0, 3, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[1][0] = SpriteResourceCollection_AddTiles(tradeRoom->spriteResourceCollections[0], NARC_INDEX_DATA__TRADELIST, 10, 1, 1, NNS_G2D_VRAM_TYPE_2DSUB, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[1][1] = SpriteResourceCollection_AddPalette(tradeRoom->spriteResourceCollections[1], NARC_INDEX_DATA__TRADELIST, 0, 0, 1, NNS_G2D_VRAM_TYPE_2DSUB, 10, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[1][2] = SpriteResourceCollection_Add(tradeRoom->spriteResourceCollections[2], NARC_INDEX_DATA__TRADELIST, 11, 1, 1, 2, HEAP_ID_TRADE_ROOM);
    tradeRoom->spriteResources[1][3] = SpriteResourceCollection_Add(tradeRoom->spriteResourceCollections[3], NARC_INDEX_DATA__TRADELIST, 12, 1, 1, 3, HEAP_ID_TRADE_ROOM);

    SpriteTransfer_RequestChar(tradeRoom->spriteResources[0][0]);
    SpriteTransfer_RequestChar(tradeRoom->spriteResources[1][0]);
    SpriteTransfer_RequestPlttWholeRange(tradeRoom->spriteResources[0][1]);
    SpriteTransfer_RequestPlttWholeRange(tradeRoom->spriteResources[1][1]);
    Graphics_LoadPalette(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIconPalettesFileIndex(), 1, PLTT_OFFSET(10), PLTT_OFFSET(4), HEAP_ID_TRADE_ROOM);
}
