#include "menu.h"

#include "bg_window.h"
#include "colored_arrow.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_list.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/menu_entries.h"

BOOL TryMovingCursorAndPlaySound(Menu *menu, u8 direction, u16 sound);
u8 TryMovingCursor(Menu *menu, u8 direction);
u8 CalcMaxEntryWidth(Menu *menu);
void DrawWholeMenu(Menu *menu);
void DrawCursor(Menu *menu);
void CalcCursorDrawCoords(Menu *menu, u8 *outX, u8 *outY, u8 cursorPos);

Menu *Menu_New(const MenuTemplate *template, u8 xOffset, u8 yOffset, u8 cursorStart, u8 heapID, u32 cancelKeys);

Menu *Menu_NewAndCopyToVRAM(const MenuTemplate *template, u8 xOffset, u8 yOffset, u8 cursorStart, u8 heapID, u32 cancelKeys);

Menu *Menu_NewSimple(const MenuTemplate *template, u8 cursorStart, u8 heapID);

void Menu_Free(Menu *menu, u8 *outCursorPos);

u32 Menu_ProcessInput(Menu *menu);

u32 Menu_ProcessInputWithSound(Menu *menu, u16 sdatID);

u32 Menu_ProcessExternalInput(Menu *menu, u8 input);

u8 Menu_GetCursorPos(Menu *menu);

u8 Menu_GetLastAction(Menu *menu);

BOOL TryMovingCursorAndPlaySound(Menu *menu, u8 direction, u16 sound);

u8 TryMovingCursor(Menu *menu, u8 direction);

u8 CalcMaxEntryWidth(Menu *menu);

void DrawWholeMenu(Menu *menu);

void DrawCursor(Menu *menu);

void CalcCursorDrawCoords(Menu *menu, u8 *outX, u8 *outY, u8 cursorPos);

Menu *Menu_MakeYesNoChoiceWithCursorAt(BgConfig *bgConfig, const WindowTemplate *winTemplate, u16 borderTileStart, u8 borderPalette, u8 cursorStart, u32 heapID);

Menu *Menu_MakeYesNoChoice(BgConfig *bgConfig, const WindowTemplate *winTemplate, u16 borderTileStart, u8 borderPalette, u32 heapID)
{
    return Menu_MakeYesNoChoiceWithCursorAt(bgConfig, winTemplate, borderTileStart, borderPalette, 0, heapID);
}

u32 Menu_ProcessInputAndHandleExit(Menu *menu, u32 heapID)
{
    u32 result = Menu_ProcessInput(menu);
    if (result != MENU_NOTHING_CHOSEN) {
        Menu_DestroyForExit(menu, heapID);
    }

    return result;
}

u32 Menu_ProcessExternalInputAndHandleExit(Menu *menu, u8 input, u32 heapID)
{
    u32 result = Menu_ProcessExternalInput(menu, input);
    if (result != MENU_NOTHING_CHOSEN) {
        Menu_DestroyForExit(menu, heapID);
    }

    return result;
}

void Menu_DestroyForExit(Menu *menu, u32 heapID)
{
    Window_EraseStandardFrame(menu->template.window, 0);
    Window_Remove(menu->template.window);
    Heap_FreeExplicit(heapID, menu->template.window);
    StringList_Free(menu->template.choices);
    Menu_Free(menu, NULL);
}

#include "res/fonts/arrow_cursor.4bpp.h"

void Window_DrawMenuCursor(Window *window, u32 x, u32 y)
{
    Window_BlitBitmapRect(window, (void *)sArrowCursorBitmap, 0, 0, 8, 16, x, y, 8, 16);
}
