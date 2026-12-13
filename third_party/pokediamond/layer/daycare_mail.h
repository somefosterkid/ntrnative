#ifndef LAYER_DAYCARE_MAIL_H
#define LAYER_DAYCARE_MAIL_H

#include <nitro/types.h>
#include "mail.h"

struct DaycareMail {
    /* 0x00 */ struct Mail mail;
    /* 0x38 */ u16 otName[8];
    /* 0x48 */ u16 monName[11];
    /* 0x5E */ u8 padding_5E[2];
};

#endif // LAYER_DAYCARE_MAIL_H
