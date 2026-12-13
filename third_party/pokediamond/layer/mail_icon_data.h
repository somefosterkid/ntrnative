#ifndef LAYER_MAIL_ICON_DATA_H
#define LAYER_MAIL_ICON_DATA_H

#include <nitro/types.h>

union MailIconData {
    struct {
        u16 spriteIndex : 12;
        u16 palIndex : 4;
    } asStruct;
    u16 asValue;
};

#endif // LAYER_MAIL_ICON_DATA_H
