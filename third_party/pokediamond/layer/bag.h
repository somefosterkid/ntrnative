#ifndef LAYER_BAG_H
#define LAYER_BAG_H

#include <nitro/types.h>
#include "bag_item.h"
#include "bag_item.h"
#include "bag_item.h"
#include "bag_item.h"
#include "bag_item.h"
#include "bag_item.h"
#include "bag_item.h"
#include "bag_item.h"

typedef struct Bag {
    BagItem items[165];
    BagItem keyItems[50];
    union { BagItem tmHms[100]; BagItem TMsHMs[100]; };
    BagItem mail[12];
    BagItem medicine[40];
    BagItem berries[64];
    union { BagItem pokeballs[15]; BagItem balls[15]; };
    BagItem battleItems[30];
    u32 registeredItem;
} Bag;

#endif // LAYER_BAG_H
