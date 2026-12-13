// WiFiEarth_LoadGraphics: the backgrounds, palettes and two windows of the Wi-Fi globe. Stands for arm9/overlays/77/asm/ov77_021D7FAC.s,
// with the overlay's own data struct. (The decomp's export read two of the four text colours past the end of its array.)
#include "applications/wifi_earth_data.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "message.h"
#include "string_gf.h"

s32 GfGfxLoader_LoadCharData(s32, s32, BgConfig *, s32, s32, s32, s32, enum HeapID);
s32 GfGfxLoader_LoadScrnData(s32, s32, BgConfig *, s32, s32, s32, s32, enum HeapID);
extern WindowTemplate ov77_021D8F30;
extern WindowTemplate ov77_021D8F40;
extern BgTemplate ov77_021D8F7C;
extern BgTemplate ov77_021D8F98;
u8 AddTextPrinterParameterized(Window *window, u32 fontID, const String *string, u32 xOffset, u32 yOffset, u32 renderDelay, TextPrinterCallback callback);
void AddWindow(BgConfig *bgConfig, Window *window, const WindowTemplate *template);
void BG_ClearCharDataRange(u8 bgLayer, u32 size, u32 offset, enum HeapID heapID);
void BG_LoadPlttData(u32 bgLayer, void *src, u32 size, int offset);
void BG_SetMaskColor(u8 bgLayer, u16 mask);
void BgClearTilemapBufferAndCommit(BgConfig *bgConfig, u8 bgLayer);
void DrawFrameAndWindow2(Window *window, int skipTransfer, u16 tile, u8 palette);
void FillWindowPixelRect(Window *window, u8 color, u16 x, u16 y, u16 width, u16 height);
void GfGfxLoader_GXLoadPal(enum NarcID narcID, u32 narcMemberIdx, enum PaletteLoadLocation loadLocation, u32 palOffset, u32 size, enum HeapID heapID);
void InitBgFromTemplate(BgConfig *bgConfig, u8 bgLayer, const BgTemplate *bgTemplate, u8 bgType);
void LoadFontPal0(enum PaletteLoadLocation palLocation, u32 palSlotOffset, enum HeapID heapID);
void LoadUserFrameGfx1(BgConfig *bgConfig, int bgLayer, u32 tileOffset, u32 palOffset, u8 standardWindowType, u32 heapID);
u16 Options_GetFrame(const Options *options);
void ReadMsgDataIntoString(const MessageLoader *loader, u32 entryID, String *string);
void String_Delete(String *string);
String *String_New(u32 size, u32 heapID);
void sub_0200CD68(BgConfig *bgConfig, u32 bgLayer, u32 tileOffset, u32 palOffset, u8 messageBoxFrame, u32 heapID);

void WiFiEarth_LoadGraphics(WiFiEarthData *earth) {
    u16 colors[4];
    String *text;

    InitBgFromTemplate(earth->bgConfig, 6, &ov77_021D8F7C, 0);
    BgClearTilemapBufferAndCommit(earth->bgConfig, 6);
    InitBgFromTemplate(earth->bgConfig, 7, &ov77_021D8F98, 0);
    GfGfxLoader_LoadCharData(0x81, 5, earth->bgConfig, 7, 0, 0, 0, earth->heapID);
    GfGfxLoader_GXLoadPal(NARC_INDEX_APPLICATION__WIFI_EARTH__WIFI_EARTH, 6, PAL_LOAD_SUB_BG, 0, 0x80, earth->heapID);
    GfGfxLoader_LoadScrnData(0x81, 7, earth->bgConfig, 7, 0, 0, 0, earth->heapID);
    sub_0200CD68(earth->bgConfig, 6, 0x1E2, 6, Options_GetFrame(earth->options), earth->heapID);
    LoadUserFrameGfx1(earth->bgConfig, 6, 0x1D9, 7, 0, earth->heapID);
    LoadFontPal0(PAL_LOAD_SUB_BG, 0x80, earth->heapID);
    BG_ClearCharDataRange(6, 0x20, 0, earth->heapID);
    BG_SetMaskColor(6, 0x4753);
    AddWindow(earth->bgConfig, &earth->messageWindow, &ov77_021D8F40);
    FillWindowPixelRect(&earth->messageWindow, 0xF, 0, 0, 0xD8, 0x20);
    DrawFrameAndWindow2(&earth->messageWindow, 0, 0x1E2, 6);
    earth->messageState = 0;
    InitBgFromTemplate(earth->bgConfig, 2, &ov77_021D8F7C, 0);
    BgClearTilemapBufferAndCommit(earth->bgConfig, 2);
    InitBgFromTemplate(earth->bgConfig, 3, &ov77_021D8F98, 0);
    GfGfxLoader_LoadCharData(0x81, 5, earth->bgConfig, 3, 0, 0, 0, earth->heapID);
    GfGfxLoader_GXLoadPal(NARC_INDEX_APPLICATION__WIFI_EARTH__WIFI_EARTH, 6, PAL_LOAD_MAIN_BG, 0, 0x80, earth->heapID);
    GfGfxLoader_LoadScrnData(0x81, 7, earth->bgConfig, 3, 0, 0, 0, earth->heapID);
    LoadUserFrameGfx1(earth->bgConfig, 2, 0x1D9, 7, 0, earth->heapID);
    LoadFontPal0(PAL_LOAD_MAIN_BG, 0x80, earth->heapID);
    BG_ClearCharDataRange(2, 0x20, 0, earth->heapID);
    BG_SetMaskColor(2, 0);
    text = String_New(0x10, earth->heapID);
    Font_InitManager(FONT_SUBSCREEN, earth->heapID);
    // the text's colours: four entries of palette 8 of the top screen's backgrounds
    colors[0] = 0x4E56;
    colors[1] = 0x3571;
    colors[2] = 0x208C;
    colors[3] = 0x7FFF;
    BG_LoadPlttData(2, &colors[0], 2, 0x82);
    BG_LoadPlttData(2, &colors[1], 2, 0x84);
    BG_LoadPlttData(2, &colors[2], 2, 0x86);
    BG_LoadPlttData(2, &colors[3], 2, 0x9E);
    AddWindow(earth->bgConfig, &earth->exitButtonWindow, &ov77_021D8F30);
    FillWindowPixelRect(&earth->exitButtonWindow, 0xF, 0, 0, 0xD8, 0x20);
    ReadMsgDataIntoString(earth->messageLoader, 0xC, text);
    AddTextPrinterParameterized(&earth->exitButtonWindow, 2, text, Font_CalcCenterAlignment(FONT_SUBSCREEN, text, 0, 0x30), 0, 0xFF, NULL);
    String_Delete(text);
    Font_Free(FONT_SUBSCREEN);
}
