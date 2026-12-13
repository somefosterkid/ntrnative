#ifndef LAYER_BAG_ITEM_H
#define LAYER_BAG_ITEM_H

#include <nitro/types.h>

typedef struct BagItem {
    union { u16 item; u16 id; };
    u16 quantity;
} BagItem;
typedef BagItem ItemSlot;   // D/P name

#endif // LAYER_BAG_ITEM_H
