#ifndef LAYER_BAG_CURSOR_H
#define LAYER_BAG_CURSOR_H

#include <nitro/types.h>
#include "field_bag_cursor.h"
#include "battle_bag_cursor.h"

typedef struct BagCursor {
    FieldBagCursor field;
    BattleBagCursor battle;
} BagCursor;

#endif // LAYER_BAG_CURSOR_H
