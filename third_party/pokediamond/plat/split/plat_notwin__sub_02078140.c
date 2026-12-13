/* sub_02078140: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "applications/naming_screen.h"
#include "constants/heap.h"
#include "inlines.h"
#include "nitro/fx/fx_const.h"
#include "nitro/os/ARM9/cache.h"
#include "nnsys/g2d/g2d_Image.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

SpriteResource *sub_02008F34(SpriteResourceCollection *collection, int narcID, int memberIdx, BOOL compressed, int id, int vramType, enum HeapID heapID);
SpriteResource *sub_02008FEC(SpriteResourceCollection *collection, int narcID, int memberIdx, BOOL compressed, int id, int vramType, int numPalettes, enum HeapID heapID);
SpriteResource *sub_020090AC(SpriteResourceCollection *collection, int narcID, int memberIdx, BOOL compressed, int id, int type, enum HeapID heapID);
void *GfGfxLoader_GetPlttData(int narcIdx, int memberIdx, NNSG2dPaletteData **outPltt, enum HeapID heapID);

void sub_02078140(NamingScreen *namingScreen)
{
    int i;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, HEAP_ID_18);

    namingScreen->spriteList = SpriteList_InitRendering(40 + 4, &namingScreen->g2dRenderer, HEAP_ID_18);

    SetSubScreenViewRect(&namingScreen->g2dRenderer, 0, 256 * FX32_ONE);

    for (i = 0; i < 4; i++) {
        namingScreen->spriteResourceCollections[i] = SpriteResourceCollection_New(2, i, HEAP_ID_18);
    }

    namingScreen->spriteResources[0][SPRITE_RESOURCE_CHAR] = sub_02008F34(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_CHAR], 31, 10, TRUE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_18);
    namingScreen->spriteResources[0][SPRITE_RESOURCE_PLTT] = sub_02008FEC(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_PLTT], 31, 1, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 9, HEAP_ID_18);
    namingScreen->spriteResources[0][SPRITE_RESOURCE_CELL] = sub_020090AC(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_CELL], 31, 12, TRUE, 0, SPRITE_RESOURCE_CELL, HEAP_ID_18);
    namingScreen->spriteResources[0][SPRITE_RESOURCE_ANIM] = sub_020090AC(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_ANIM], 31, 14, TRUE, 0, SPRITE_RESOURCE_ANIM, HEAP_ID_18);

    if (namingScreen->type == NAMING_SCREEN_TYPE_POKEMON) {
        namingScreen->monIconRawCharData = GfGfxLoader_GetCharData(
            19,
            PokeIconSpriteIndex(namingScreen->playerGenderOrMonSpecies, 0, namingScreen->monForm),
            FALSE,
            &namingScreen->monIconCharData,
            HEAP_ID_18);
        DC_FlushRange(namingScreen->monIconCharData, 0x20 * 4 * 4);

        namingScreen->monIconRawPlttData = GfGfxLoader_GetPlttData(
            19,
            PokeIconPalettesFileIndex(),
            &namingScreen->plttData,
            HEAP_ID_18);
        DC_FlushRange(namingScreen->plttData, 0x20 * 4);
    }

    namingScreen->spriteResources[1][SPRITE_RESOURCE_CHAR] = sub_02008F34(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_CHAR], 31, 11, TRUE, 1, NNS_G2D_VRAM_TYPE_2DSUB, HEAP_ID_18);
    namingScreen->spriteResources[1][SPRITE_RESOURCE_PLTT] = sub_02008FEC(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_PLTT], 31, 1, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 3, HEAP_ID_18);
    namingScreen->spriteResources[1][SPRITE_RESOURCE_CELL] = sub_020090AC(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_CELL], 31, 13, TRUE, 1, SPRITE_RESOURCE_CELL, HEAP_ID_18);
    namingScreen->spriteResources[1][SPRITE_RESOURCE_ANIM] = sub_020090AC(namingScreen->spriteResourceCollections[SPRITE_RESOURCE_ANIM], 31, 15, TRUE, 1, SPRITE_RESOURCE_ANIM, HEAP_ID_18);

    SpriteTransfer_RequestChar(namingScreen->spriteResources[0][SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestChar(namingScreen->spriteResources[1][SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestPlttWholeRange(namingScreen->spriteResources[0][SPRITE_RESOURCE_PLTT]);
    SpriteTransfer_RequestPlttWholeRange(namingScreen->spriteResources[1][SPRITE_RESOURCE_PLTT]);
}
