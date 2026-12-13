#ifndef LAYER_HIDDEN_ITEM_H
#define LAYER_HIDDEN_ITEM_H

#include <nitro/types.h>

/* one entry of gHiddenItems (D/P's table has the same 6-byte rows as Platinum's: Script_GetHiddenItemRange / sub_02038C78 ...) */
typedef struct HiddenItem {
    u16 item; //< Item given on pickup
    u8 qty; //< Quantity of the item given on pickup
    u8 range; //< Search range of the item
    u16 pad; //< Padding; unused
    u16 script; //< Index of the script to invoke on pickup
} HiddenItem;

#endif // LAYER_HIDDEN_ITEM_H
