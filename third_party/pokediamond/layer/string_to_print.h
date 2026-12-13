#ifndef LAYER_STRING_TO_PRINT_H
#define LAYER_STRING_TO_PRINT_H

#include <nitro/types.h>
#include "charcode.h"

union StringToPrint {
    const charcode_t *raw;
    const struct String *string;
};

#endif // LAYER_STRING_TO_PRINT_H
