/* ov53_021D7C84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "nitro/fx/fx_const.h"
#include "nnsys/g2d/g2d_Image.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

#include "../notwin/ov53_021D7C84.h"

void ov53_021D7C84(Ov53_DrawingApp *app)
{
    int i;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 126, 0, 32, 0, 126, 0, 32, 39);
    app->spriteList = SpriteList_InitRendering(53, &app->spriteRenderer, HEAP_ID_39);
    SetSubScreenViewRect(&app->spriteRenderer, 0, 256 * FX32_ONE);

    for (i = 0; i < 4; i++) {
        app->spriteResourceCollections[i] = SpriteResourceCollection_New(2, i, HEAP_ID_39);
    }

    app->spriteResources[0][0] = SpriteResourceCollection_AddTiles(app->spriteResourceCollections[0], NARC_INDEX_GRAPHIC__OEKAKI, 6, 1, 0, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_39);
    app->spriteResources[0][1] = SpriteResourceCollection_AddPalette(app->spriteResourceCollections[1], NARC_INDEX_GRAPHIC__OEKAKI, 0, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 7, HEAP_ID_39);
    app->spriteResources[0][2] = SpriteResourceCollection_Add(app->spriteResourceCollections[2], NARC_INDEX_GRAPHIC__OEKAKI, 7, 1, 0, 2, HEAP_ID_39);
    app->spriteResources[0][3] = SpriteResourceCollection_Add(app->spriteResourceCollections[3], NARC_INDEX_GRAPHIC__OEKAKI, 8, 1, 0, 3, HEAP_ID_39);
    app->spriteResources[1][0] = SpriteResourceCollection_AddTiles(app->spriteResourceCollections[0], NARC_INDEX_GRAPHIC__OEKAKI, 6, 1, 1, NNS_G2D_VRAM_TYPE_2DSUB, HEAP_ID_39);
    app->spriteResources[1][1] = SpriteResourceCollection_AddPalette(app->spriteResourceCollections[1], NARC_INDEX_GRAPHIC__OEKAKI, 0, 0, 1, NNS_G2D_VRAM_TYPE_2DSUB, 3, HEAP_ID_39);
    app->spriteResources[1][2] = SpriteResourceCollection_Add(app->spriteResourceCollections[2], NARC_INDEX_GRAPHIC__OEKAKI, 7, 1, 1, 2, HEAP_ID_39);
    app->spriteResources[1][3] = SpriteResourceCollection_Add(app->spriteResourceCollections[3], NARC_INDEX_GRAPHIC__OEKAKI, 8, 1, 1, 3, HEAP_ID_39);

    SpriteTransfer_RequestChar(app->spriteResources[0][0]);
    SpriteTransfer_RequestChar(app->spriteResources[1][0]);
    SpriteTransfer_RequestPlttWholeRange(app->spriteResources[0][1]);
    SpriteTransfer_RequestPlttWholeRange(app->spriteResources[1][1]);
}
