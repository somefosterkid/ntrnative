#ifndef LAYER_BATTLE_BAG_CURSOR_H
#define LAYER_BATTLE_BAG_CURSOR_H

#include <nitro/types.h>

typedef struct BattleBagCursor {
    u8 scroll[5];
    union { u8 index[5]; u8 position[5]; };
    union { u16 lastUsedItemID; u16 lastUsedItem; };
    union { u16 lastUsedCategory; u16 lastUsedPocket; };
    union { u16 currentCategory; u16 pocket; };
} BattleBagCursor;
typedef BattleBagCursor BagCursorBattle;   // D/P name

#endif // LAYER_BATTLE_BAG_CURSOR_H
