/* ov09_0221944C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "battle/battle_system.h"
#include "constants/heap.h"

void BagCursor_Battle_SetLastUsedItem(BagCursor *cursor, u16 itemID, u16 category);
BOOL Bag_TakeItem(Bag *bag, u16 item, u16 count, enum HeapID heapID);

void ov09_0221944C(BattleSystem *arg0, u16 arg1, u16 arg2, enum HeapID arg3) {
    Bag_TakeItem(BattleSystem_GetBag(arg0), arg1, 1U, arg3);
    BagCursor_Battle_SetLastUsedItem(BattleSystem_GetBagCursor(arg0), arg1, arg2);
}
