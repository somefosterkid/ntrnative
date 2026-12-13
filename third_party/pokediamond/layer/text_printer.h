#ifndef LAYER_TEXT_PRINTER_H
#define LAYER_TEXT_PRINTER_H

#include <nitro/types.h>
#include "text_printer_template.h"

struct TextPrinter {
    /* 0x00 */ struct TextPrinterTemplate template;
    /* 0x18 */ unsigned char (*callback)(struct TextPrinterTemplate *, unsigned short);
    /* 0x1C */ u8 subStructFields[7];
    /* 0x23 */ u8 active;
    /* 0x24 */ u8 state;
    /* 0x25 */ u8 textSpeedBottom : 7;
    /* 0x25 */ u8 textSpeedTop : 1;
    /* 0x26 */ u8 delayCounter;
    /* 0x27 */ u8 scrollDistance;
    /* 0x28 */ u8 minLetterSpacing;
    /* 0x29 */ u8 Unk29;
    /* 0x2A */ u16 Unk2A;
    /* 0x2C */ u16 *Unk2C;
};

#endif // LAYER_TEXT_PRINTER_H
