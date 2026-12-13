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

Menu *Menu_MakeYesNoChoice(BgConfig *bgConfig, const WindowTemplate *winTemplate, u16 borderTileStart, u8 borderPalette, u32 heapID);

u32 Menu_ProcessInputAndHandleExit(Menu *menu, u32 heapID);

u32 Menu_ProcessExternalInputAndHandleExit(Menu *menu, u8 input, u32 heapID);

void Menu_DestroyForExit(Menu *menu, u32 heapID);

#include "res/fonts/arrow_cursor.4bpp.h"

void Window_DrawMenuCursor(Window *window, u32 x, u32 y);


#define NARC_MSGDATA_MSG_DP 26 // D/P narc index of msgdata/msg.narc
#define TEXT_BANK_MENU_ENTRIES_DP 321 // D/P bank of the menu entries (Yes/No)

Menu *CreateYesNoMenu(BgConfig *bgConfig, const WindowTemplate *winTemplate, u16 borderTileStart, u8 borderPalette, u8 cursorStart, u32 heapID)
{
    MenuTemplate menuTemplate;
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_MSGDATA_MSG_DP, TEXT_BANK_MENU_ENTRIES_DP, heapID);
    StringList *choices = StringList_New(2, heapID);

    StringList_AddFromMessageBank(choices, msgLoader, 41, 0);
    StringList_AddFromMessageBank(choices, msgLoader, 42, MENU_CANCEL);
    MessageLoader_Free(msgLoader);

    menuTemplate.choices = choices;
    menuTemplate.window = Window_New(heapID, 1);
    menuTemplate.fontID = FONT_SYSTEM;
    menuTemplate.xSize = 1;
    menuTemplate.ySize = 2;
    menuTemplate.lineSpacing = 0;
    menuTemplate.suppressCursor = FALSE;
    // D/P stores lineSpacing a second time here (no loopAround store)
    menuTemplate.lineSpacing = 0;

    Window_AddFromTemplate(bgConfig, menuTemplate.window, winTemplate);
    Window_DrawStandardFrame(menuTemplate.window, 1, borderTileStart, borderPalette);

    return Menu_NewAndCopyToVRAM(&menuTemplate, 8, 0, cursorStart, heapID, PAD_BUTTON_B);
}
