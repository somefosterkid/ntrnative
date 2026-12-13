#ifndef LAYER_SAVE_ARRAY_HEADER_H
#define LAYER_SAVE_ARRAY_HEADER_H

#include <nitro/types.h>

struct SaveArrayHeader {
    int id;
    u32 size;
    u32 offset;
    u16 crc;
    u16 slot;
};

#endif // LAYER_SAVE_ARRAY_HEADER_H
