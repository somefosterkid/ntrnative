#ifndef LAYER_HALL_OF_FAME_H
#define LAYER_HALL_OF_FAME_H

#include <nitro/types.h>
#include "hall_of_fame_entry.h"

typedef struct HallOfFame {
    union { HallOfFameEntry entries[30]; HallOfFameEntry parties[30]; };
    union { u32 nextEntryIndex; u32 next_record; };
    union { u32 totalEntriesCount; u32 num_total; };
} HallOfFame;

#endif // LAYER_HALL_OF_FAME_H
