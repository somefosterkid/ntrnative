// SaveInfoWindow_PrintText: the save menu's window of place, name, badges, Pokedex and play time. Stands for
// arm9/overlays/05/asm/ov05_021E8410.s, with the window's own struct. Hand-written from the asm (the decomp's export lost the
// steps of both table pointers and never left its loop).
#include "overlay005/save_info_window.h"

#include "bg_window.h"
#include "font.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

u8 AddTextPrinterParameterized(Window *window, u32 fontID, const String *string, u32 xOffset, u32 yOffset, u32 renderDelay, TextPrinterCallback callback);
u8 GetFontAttribute(u8 font, int attribute);
String *NewString_ReadMsgData(const MessageLoader *loader, u32 entryID);
String *ReadMsgData_ExpandPlaceholders(StringTemplate *template, MessageLoader *loader, u32 entryID, u32 heapID);
void String_Delete(String *string);
u32 sub_02002E14(enum Font font, const String *string, u32 letterSpacing);

void SaveInfoWindow_PrintText(SaveInfoWindow *saveInfoWin)
{
    // the message entries of the four rows: the label (left) and the value (right-aligned). In the ROM the two tables lie
    // one after the other (ov05_021F78D4, and the word before ov05_021F78C4 on)
    static const u32 labels[] = { 1, 2, 3, 4 };
    static const u32 values[] = { 5, 6, 7, 8 };
    u32 y = 0;
    u32 lineHeight;
    u32 i;
    String *string;

    lineHeight = GetFontAttribute(0, 1);
    lineHeight += GetFontAttribute(0, 3);

    string = ReadMsgData_ExpandPlaceholders(saveInfoWin->strTemplate, saveInfoWin->msgLoader, 0, saveInfoWin->heapID);
    AddTextPrinterParameterized(saveInfoWin->window, 0, string, 0, 0, 0xFF, NULL);
    String_Delete(string);

    for (i = 0; i < 4; i++) {
        if (labels[i] == 3 && saveInfoWin->saveInfo.pokedexCount == 0) {
            continue;   // no Pokedex yet: no row for it
        }

        y += lineHeight;

        string = NewString_ReadMsgData(saveInfoWin->msgLoader, labels[i]);
        AddTextPrinterParameterized(saveInfoWin->window, 0, string, 0, y, 0xFF, NULL);
        String_Delete(string);

        string = ReadMsgData_ExpandPlaceholders(saveInfoWin->strTemplate, saveInfoWin->msgLoader, values[i], saveInfoWin->heapID);
        AddTextPrinterParameterized(saveInfoWin->window, 0, string, 0x68 - sub_02002E14(FONT_SYSTEM, string, GetFontAttribute(0, 2)), y, 0xFF, NULL);
        String_Delete(string);
    }
}
