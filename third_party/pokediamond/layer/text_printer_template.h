#ifndef LAYER_TEXT_PRINTER_TEMPLATE_H
#define LAYER_TEXT_PRINTER_TEMPLATE_H

#include <nitro/types.h>
#include "string_to_print.h"

struct TextPrinterTemplate {
    /* 0x00 */ union StringToPrint toPrint;
    /* 0x04 */ struct Window *window;
    /* 0x08 */ u8 padding[1];
    /* 0x09 */ u8 fontID;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
    /* 0x0C */ u8 currentX;
    /* 0x0D */ u8 currentY;
    /* 0x0E */ u8 letterSpacing;
    /* 0x0F */ u8 lineSpacing;
    /* 0x10 */ u8 unk;
    /* 0x11 */ u8 fgColor;
    /* 0x12 */ u8 bgColor;
    /* 0x13 */ u8 shadowColor;
    /* 0x14 */ u16 unk2;
    /* 0x16 */ u8 unk3;
    /* 0x17 */ u8 unk4;
};

#endif // LAYER_TEXT_PRINTER_TEMPLATE_H
