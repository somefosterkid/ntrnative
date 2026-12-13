#ifndef LAYER_SAVE_SLOT_SPEC_H
#define LAYER_SAVE_SLOT_SPEC_H

#include <nitro/types.h>

struct SaveSlotSpec {
    u8 id;
    u8 firstPage;
    u8 numPages;
    u8 padding_3;
    u32 offset;
    u32 size;
};

#endif // LAYER_SAVE_SLOT_SPEC_H
