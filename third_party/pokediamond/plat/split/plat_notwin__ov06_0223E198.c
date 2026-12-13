/* Shop_ShowPurchaseMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_message.h"
#include "sprite.h"

#include "../notwin/ov06_0223D9E8.h"

s32 Shop_ShowQtyWithinInventory(void *);
s32 Shop_ShowQtyTotalItemPurchase(void *, s32);

s32 Shop_ShowPurchaseMenu(UnkStruct_ov06_0223E198 *arg0) {
    if (FieldMessage_FinishedPrinting(arg0->unk_23C) == 0) {
        return 5;
    }
    Shop_ShowQtyWithinInventory(arg0);
    Shop_ShowQtyTotalItemPurchase(arg0, 0);
    Sprite_SetDrawFlag(arg0->unk_1F8, 1);
    Sprite_SetDrawFlag(arg0->unk_1FC, 1);
    return 6;
}
