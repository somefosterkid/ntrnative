#ifndef LAYER_DAYCARE_MON_H
#define LAYER_DAYCARE_MON_H

#include <nitro/types.h>
#include "box_pokemon.h"
#include "daycare_mail.h"

struct DaycareMon {
    /* 0x00 */ struct BoxPokemon boxMon;
    /* 0x88 */ struct DaycareMail daycareMail;
    /* 0xE8 */ u32 steps;
};

#endif // LAYER_DAYCARE_MON_H
