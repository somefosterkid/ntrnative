#ifndef POKEDIAMOND_UNK_02054590_H
#define POKEDIAMOND_UNK_02054590_H

#include "global.h"

#include "bg_window.h"
#include "options.h"
#include "string16.h"

void FieldMessage_LoadTextPalettes(enum GFPalLoadLocation location, u32 param1);
void FieldMessage_AddWindow(struct BgConfig *param0, struct Window *param1, u32 param2);
void FieldMessage_DrawWindow(struct Window *param0, struct Options *options);
void FieldMessage_ClearWindow(struct Window *param0);
u16 FieldMessage_Print(struct Window *window, struct String *str, struct Options *options, u8 param3);
u16 DrawFieldMessage(struct Window *window, struct String *str, u8 fontId, u32 speed, u8 a4, s32 a5);
u8 FieldMessage_FinishedPrinting(u8 textPrinterNumber);
void FieldMessage_AddSignpostWindow(struct BgConfig *param0, struct Window *param1, u32 param2, u32 param3);
void FieldMessage_LoadAndDrawSignpost(struct Window *param0, u32 param1, u16 param2);

#endif // POKEDIAMOND_UNK_02054590_H
