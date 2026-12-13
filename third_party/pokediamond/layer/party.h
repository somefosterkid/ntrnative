#ifndef LAYER_PARTY_H
#define LAYER_PARTY_H

#include <nitro/types.h>

typedef struct Party {
    union { int capacity; int maxCount; };
    union { int currentCount; int curCount; };
    union { struct Pokemon pokemon[6]; struct Pokemon mons[6]; };
} Party;

#endif // LAYER_PARTY_H
