/* Shop_ChangeItemIconGfx: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "item.h"
#include "sprite.h"
#include "sprite_resource.h"

#include "../notwin/ov06_0223EC3C.h"

u16 GetItemIndexMapping(u16 item, enum ItemFileType type);
void sub_020090FC(SpriteResourceCollection *spriteResources, SpriteResource *spriteRes, enum NarcID narcID, int memberIdx, BOOL compressed, enum HeapID heapID);
void sub_02009BE8(const SpriteResource *resource);
void Sprite_SetDrawFlag(Sprite *sprite, BOOL draw);

void Shop_ChangeItemIconGfx(UnkStruct_ov06_0223EC3C *arg0, u16 arg1) {
    SpriteResource *temp_r5;
    SpriteResource *temp_r5_2;

    if (arg0->unk_241 != 0) {
        Sprite_SetDrawFlag(arg0->unk_204, 0);
        return;
    }
    temp_r5 = SpriteResourceCollection_Find(arg0->unk_1C4, 2);
    sub_020090FC(arg0->unk_1C4, temp_r5, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, (s32) GetItemIndexMapping(arg1, ITEM_FILE_TYPE_ICON), 0, HEAP_ID_FIELD);
    sub_02009BE8(temp_r5);
    temp_r5_2 = SpriteResourceCollection_Find(arg0->unk_1C8, 1);
    SpriteResourceCollection_ModifyPalette(arg0->unk_1C8, temp_r5_2, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, (s32) GetItemIndexMapping(arg1, ITEM_FILE_TYPE_PALETTE), 0, HEAP_ID_FIELD);
    SpriteTransfer_ReplacePlttData(temp_r5_2);
}
