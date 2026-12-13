#ifndef LAYER_STRING_LIST_H
#define LAYER_STRING_LIST_H

#include <nitro/types.h>

/* Platinum's StringList = D/P's ListMenuItem (text, value): the first member is a String pointer or a callback-data pointer, the
   second a list index or, for header rows, a callback function pointer (both 4 bytes on the DS) */
struct StringList {
    /* 0x00 */ void *entry;
    /* 0x04 */ union {
        u32 index;
        void *callbackFunction;
    };
};

#endif // LAYER_STRING_LIST_H
