/* AccessoryShop_LoadScrollArrowGfx: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "inlines.h"
#include "nnsys/g2d/g2d_Image.h"
#include "overlay007/accessory_shop.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

void AccessoryShop_LoadScrollArrowGfx(SpriteResourcesHeader *scrollArrowResource, AccessoryShopItemList *itemList, enum HeapID heapID)
{
    itemList->spriteResources[ACCESSORY_SHOP_RES_IDX_TILES] = SpriteResourceCollection_AddTiles(itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_TILES], NARC_INDEX_GRAPHIC__SHOP_GRA, 4, FALSE, 5000, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);
    itemList->spriteResources[ACCESSORY_SHOP_RES_IDX_PALETTE] = SpriteResourceCollection_AddPalette(itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_PALETTE], NARC_INDEX_GRAPHIC__SHOP_GRA, 10, FALSE, 5000, NNS_G2D_VRAM_TYPE_2DMAIN, 1, heapID);
    itemList->spriteResources[ACCESSORY_SHOP_RES_IDX_CELL] = SpriteResourceCollection_Add(itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_CELL], NARC_INDEX_GRAPHIC__SHOP_GRA, 5, FALSE, 5000, 2, heapID);
    itemList->spriteResources[ACCESSORY_SHOP_RES_IDX_ANIM] = SpriteResourceCollection_Add(itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_ANIM], NARC_INDEX_GRAPHIC__SHOP_GRA, 6, FALSE, 5000, 3, heapID);

    SpriteTransfer_RequestCharAtEnd(itemList->spriteResources[ACCESSORY_SHOP_RES_IDX_TILES]);
    SpriteTransfer_RequestPlttFreeSpace(itemList->spriteResources[ACCESSORY_SHOP_RES_IDX_PALETTE]);
    SpriteResourcesHeader_Init(scrollArrowResource, 5000, 5000, 5000, 5000, -1, -1, 0, 0, itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_TILES], itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_PALETTE], itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_CELL], itemList->spriteResCollections[ACCESSORY_SHOP_RES_IDX_ANIM], NULL, NULL);
}
