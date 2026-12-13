#ifndef POKEDIAMOND_TEXT_H
#define POKEDIAMOND_TEXT_H

#include "global.h"

#include "bg_window.h"
#include "unk_0200CA44.h"

#define MAKE_TEXT_COLOR(fg, sh, bg) ((((fg) & 0xFF) << 16) | (((sh) & 0xFF) << 8) | (((bg) & 0xFF) << 0))

#define TEXT_SPEED_INSTANT    0    // Transfers to VRAM
#define TEXT_SPEED_NOTRANSFER 0xFF // Defers VRAM transfer

#include "../layer/string_to_print.h"

#include "../layer/text_printer_template.h"

#include "../layer/text_printer.h"

struct FontInfo {
    u8 maxLetterWidth;
    u8 maxLetterHeight;
    u8 letterSpacing;
    u8 lineSpacing;
    u8 unk;
    u8 fgColor;
    u8 bgColor;
    u8 shadowColor;
};

void SetFontsPointer(const struct FontInfo *fonts);
u8 sub_0201BCC8(SysTaskFunc func, void *printer, u32 param2);
void sub_0201BCFC(u8 textPrinterNumber);
BOOL sub_0201BD44(u8 textPrinterNumber);
void ResetAllTextPrinters(void);
u8 sub_0201BD70(u8 textPrinterNumber);
void sub_0201BD7C(u8 textPrinterNumber);
u16 AddTextPrinterParameterized(struct Window *window, u8 fontId, struct String *str, u32 x, u32 y, u32 speed, u8 (*callback)(struct TextPrinterTemplate *, u16));
u16 AddTextPrinterParameterized2(struct Window *window, u8 fontId, struct String *str, u32 x, u32 y, u32 speed, u32 colors, u8 (*callback)(struct TextPrinterTemplate *, u16));
u16 AddTextPrinterParameterized3(struct Window *window, u32 fontId, struct String *str, u32 x, u32 y, u32 speed, u32 colors, u32 letterSpacing, u32 lineSpacing, u8 (*callback)(struct TextPrinterTemplate *, u16));
u16 AddTextPrinter(struct TextPrinterTemplate *printerTemplate, u32 speed, u8 (*callback)(struct TextPrinterTemplate *, u16));
void RunTextPrinter(SysTask *sysTask, struct TextPrinter *printer);
u32 RenderFont(struct TextPrinter *printer);
void GenerateFontHalfRowLookupTable(u8 fgColor, u8 bgColor, u8 shadowColor);
void DecompressGlyphTile(const u16 *src, u16 *dst);
void sub_0201C1A8(struct TextPrinter *printer);
u16 *sub_0201C1B0(void);
void sub_0201C1EC(struct TextPrinter *printer, u32 param1, u32 param2, u32 param3);
void sub_0201C238(struct TextPrinter *printer);

#endif // POKEDIAMOND_TEXT_H
