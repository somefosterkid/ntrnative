#ifndef LAYER_DAYCARE_H
#define LAYER_DAYCARE_H

#include <nitro/types.h>
#include "daycare_mon.h"

struct Daycare {
    /* 0x00 */ struct DaycareMon mons[2];
    /* 0x1D8 */ u32 offspringPersonality;
    /* 0x1DC */ u8 stepCounter;
    /* 0x1DD */ u8 padding_1DD[3];
};

#endif // LAYER_DAYCARE_H
