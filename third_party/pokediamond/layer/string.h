#ifndef LAYER_STRING_H
#define LAYER_STRING_H

#include <nitro/types.h>
#include "charcode.h"

typedef struct String {
    union { u16 maxSize; u16 maxsize; };
    u16 size;
    union { u32 integrity; u32 magic; };
    charcode_t data[1];
    u8 padding[2];
} String;

#endif // LAYER_STRING_H
