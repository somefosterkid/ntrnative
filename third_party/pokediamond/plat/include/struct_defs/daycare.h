#ifndef POKEPLATINUM_STRUCT_DAYCARE_H
#define POKEPLATINUM_STRUCT_DAYCARE_H

#include "constants/daycare.h"

#include "struct_defs/pokemon.h"

#include "mail.h"

#include "../../../layer/daycare_mail.h"
typedef struct DaycareMail DaycareMail;
#ifdef __MWERKS__
typedef char LAYER_CHK_DaycareMail[(sizeof(struct DaycareMail) == 96) ? 1 : -1];   /* dp13: D/P size */
#endif

#include "../../../layer/daycare_mon.h"
typedef struct DaycareMon DaycareMon;
#ifdef __MWERKS__
typedef char LAYER_CHK_DaycareMon[(sizeof(struct DaycareMon) == 236) ? 1 : -1];   /* dp13: D/P size */
#endif

#include "../../../layer/daycare.h"
typedef struct Daycare Daycare;
#ifdef __MWERKS__
typedef char LAYER_CHK_Daycare[(sizeof(struct Daycare) == 480) ? 1 : -1];   /* dp13: D/P size */
#endif

#endif // POKEPLATINUM_STRUCT_DAYCARE_H
