#ifndef POKEDIAMOND_FONT_H
#define POKEDIAMOND_FONT_H

#include "global.h"

#include "text.h"

struct UnkStruct_02002C14_sub {
    const char buf[0x80];
    u8 width;
    u8 height;
};

struct UnkStruct_02002C14 {
    struct UnkStruct_02002C14_sub unk00;
    void *unk84[4];
    struct FontData *unk94[4];
};

extern struct UnkStruct_02002C14 *UNK_02106FC8;

void sub_02002C14();
void Font_InitManager(u32 font_id, enum HeapID heapID);
void Font_UseImmediateGlyphAccess(s32 param0, enum HeapID heapID);
void Font_UseLazyGlyphAccess(s32 param0);
void Font_Free(int param0);
struct UnkStruct_02002C14_sub *sub_02002D94(u32 param0, u32 param1);
u32 FontFunc(u32 fontId, struct TextPrinter *printer);
u32 Font_CalcCharArrayWidth(u32 param0, u16 *str, u32 param2);
u32 sub_02002E14(u32 param0, struct String *str, u32 param2);
s32 GetFontAttribute(u8 fontId, s32 attr);
void LoadFontPal0(enum GFPalLoadLocation location, enum GFPalSlotOffset palSlotOffset, enum HeapID heapID);
void LoadFontPal1(enum GFPalLoadLocation location, enum GFPalSlotOffset palSlotOffset, enum HeapID heapID);
u32 FontID_String_GetWidthMultiline(u32 param0, struct String *str, u32 param2);
u32 Font_CalcCenterAlignment(u32 param0, struct String *str, u32 param2, u32 param3);
u32 sub_02002F58(const u16 *str);
u32 sub_02002F90(struct String *str);
s32 Font_CalcStringWidthWithCursorControl(u32 param0, struct String *str);

#endif // POKEDIAMOND_FONT_H
