#ifndef LAYER_FIELD_BAG_CURSOR_H
#define LAYER_FIELD_BAG_CURSOR_H

#include <nitro/types.h>

typedef struct FieldBagCursor {
    u8 scroll[8];
    union { u8 index[8]; u8 position[8]; };
    u16 pocket;
    union { u16 dummy12; u16 padding; };
} FieldBagCursor;
typedef FieldBagCursor BagCursorField;   // D/P name

#endif // LAYER_FIELD_BAG_CURSOR_H
