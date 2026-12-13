#include "underground/decoration_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"

#include "field/field_system.h"
#include "underground/item_list_menu.h"
#include "underground/manager.h"
#include "underground/text_printer.h"

#include "bg_window.h"
#include "heap.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "scroll_prompts.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "underground.h"

#include "res/text/bank/underground_base_decoration.h"
#include "res/text/bank/underground_goods.h"

#define UNDERGROUND_GOOD_DESCRIPTIONS_START UndergroundGoods_Text_CloseDescription

enum DecorationMenuState {
    DECORATION_MENU_STATE_INIT = 0,
    DECORATION_MENU_STATE_MAIN,
    DECORATION_MENU_STATE_OPTION_SELECTED,
};

enum DecorationGoodsMenuState {
    DECORATION_GOODS_MENU_STATE_INIT = 0,
    DECORATION_GOODS_MENU_STATE_MAIN,
    DECORATION_GOODS_MENU_STATE_OPTION_SELECTED,
};

void DecorationMenu_InitMenu(DecorationMenu *menu);
void DecorationMenu_HandleInput(DecorationMenu *menu);
void DecorationMenu_Clear(DecorationMenu *menu);
void DecorationGoodsMenu_InitMenu(DecorationGoodsMenu *menu);
void DecorationGoodsMenu_HandleInput(DecorationGoodsMenu *menu);
void DecorationGoodsMenu_Clear(DecorationGoodsMenu *menu);
void DecorationGoodsMenu_UpdateScrollPrompts(ScrollPrompts *scrollPrompts, u16 listPos, u16 count, u16 maxDisplay);
void DecorationMenu_UpdateCursorPos(DecorationMenu *menu);

extern const ListMenuTemplate sListMenuTemplate;

DecorationMenu *DecorationMenu_New(void);

void DecorationMenu_Init(DecorationMenu *menu, FieldSystem *fieldSystem, u16 *startListPos, u16 *startCursorPos);

void DecorationMenu_Free(DecorationMenu *menu);

const u32 DecorationMenu_GetLastInput(DecorationMenu *menu);

BOOL DecorationMenu_Main(DecorationMenu *menu);

void DecorationMenu_PrintOptionDescription(ListMenu *unused, u32 index, u8 unused2);

void DecorationMenu_InitMenu(DecorationMenu *menu);

void DecorationMenu_HandleInput(DecorationMenu *menu);

void DecorationMenu_Clear(DecorationMenu *menu);

void DecorationGoodsMenu_ColorPlacedGoods(ListMenu *listMenu, u32 value, u8 unused);

DecorationGoodsMenu *DecorationGoodsMenu_New(void);

void DecorationGoodsMenu_Init(DecorationGoodsMenu *menu, FieldSystem *fieldSystem, u16 *startListPos, u16 *startCursorPos);

void DecorationGoodsMenu_SetPlacedGoodData(DecorationGoodsMenu *menu, u8 currentPlacedGoods, u8 maxPlacedGoods);

void DecorationGoodsMenu_Free(DecorationGoodsMenu *menu);

const u32 DecorationGoodsMenu_GetLastInput(DecorationGoodsMenu *menu);

BOOL DecorationGoodsMenu_Main(DecorationGoodsMenu *menu);

void DecorationGoodsMenu_HandleInput(DecorationGoodsMenu *menu);

void DecorationGoodsMenu_PrintGoodDescription(ListMenu *listMenu, u32 value, u8 unused);

void DecorationGoodsMenu_InitMenu(DecorationGoodsMenu *menu);

void DecorationGoodsMenu_Clear(DecorationGoodsMenu *menu)
{
    UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetItemNameTextPrinter());
    Window_EraseStandardFrame(&menu->secondaryWindow, TRUE);
    UndergroundItemListMenu_Free(menu->itemListMenu, menu->startListPos, menu->startCursorPos);

    Window_EraseStandardFrame(&menu->primaryWindow, TRUE);
    Bg_ScheduleTilemapTransfer(menu->primaryWindow.bgConfig, menu->primaryWindow.bgLayer);
    Window_Remove(&menu->primaryWindow);
    Window_Remove(&menu->secondaryWindow);
    StringList_Free(menu->menuOptions);
    ScrollPrompts_Free(menu->scrollPrompts);
}

void DecorationGoodsMenu_UpdateScrollPrompts(ScrollPrompts *scrollPrompts, u16 listPos, u16 count, u16 maxDisplay)
{
    if (count <= maxDisplay) {
        return;
    }

    if (listPos != 0) {
        ScrollPrompts_SetDrawFlag(scrollPrompts, SCROLL_PROMPT_TOP_ARROW, TRUE);
    } else {
        ScrollPrompts_SetDrawFlag(scrollPrompts, SCROLL_PROMPT_TOP_ARROW, FALSE);
    }

    if (count != listPos + maxDisplay) {
        ScrollPrompts_SetDrawFlag(scrollPrompts, SCROLL_PROMPT_BOTTOM_ARROW, TRUE);
    } else {
        ScrollPrompts_SetDrawFlag(scrollPrompts, SCROLL_PROMPT_BOTTOM_ARROW, FALSE);
    }
}

void DecorationMenu_UpdateCursorPos(DecorationMenu *menu)
{
    u16 prevPos = menu->cursorPos;
    ListMenu_CalcTrueCursorPos(menu->listMenu, &menu->cursorPos);

    if (prevPos != menu->cursorPos) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
    }
}
