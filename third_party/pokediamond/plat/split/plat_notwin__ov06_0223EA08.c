/* ov06_0223EA08: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/capsule_menu/main.h"
#include "constants/heap.h"
#include "generated/goods.h"
#include "goods.h"
#include "item.h"

#include "../notwin/ov06_0223D9E8.h"

void ov06_0223EA08(UnkStruct_ov06_0223EA08 *arg0, u16 arg1) {
    u8 temp_r0;

    temp_r0 = arg0->unk_241;
    if (temp_r0 == 0) {
        Item_LoadParam(arg1, ITEM_PARAM_PRICE, HEAP_ID_FIELD);
        return;
    }
    if (temp_r0 == 1) {
        Good_GetInteractMessageID((enum Good) arg1);
        return;
    }
    CapsuleMenu_GetSealMemberIdx((u8) arg1);
}
