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

void DecorationMenu_HandleInput(DecorationMenu *menu)
{
    u32 input = ListMenu_ProcessInput(menu->listMenu);

    DecorationMenu_UpdateCursorPos(menu);

    if (input == DECORATION_OPTION_CANCEL) {
        input = MENU_CANCEL;
    }

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        return;
    case MENU_CANCEL:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->lastInput = input;
        menu->state = DECORATION_MENU_STATE_OPTION_SELECTED;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    default:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->lastInput = input;
        menu->state = DECORATION_MENU_STATE_OPTION_SELECTED;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    }
}

void DecorationMenu_Clear(DecorationMenu *menu)
{
    UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetBaseDecorationTextPrinter());

    Window_EraseStandardFrame(&menu->secondaryWindow, TRUE);
    ListMenu_Free(menu->listMenu, menu->startListPos, menu->startCursorPos);
    Window_EraseStandardFrame(&menu->primaryWindow, TRUE);
    Bg_ScheduleTilemapTransfer(menu->primaryWindow.bgConfig, menu->primaryWindow.bgLayer);
    Window_Remove(&menu->primaryWindow);
    Window_Remove(&menu->secondaryWindow);
    StringList_Free(menu->menuOptions);
}

void DecorationGoodsMenu_ColorPlacedGoods(ListMenu *listMenu, u32 value, u8 unused)
{
    u8 isGoodNotPlaced = value & 0x1;

    if (isGoodNotPlaced) {
        ListMenu_SetAltTextColors(listMenu, 1, 15, 2);
    } else {
        ListMenu_SetAltTextColors(listMenu, 2, 15, 2);
    }
}

DecorationGoodsMenu *DecorationGoodsMenu_New(void)
{
    DecorationGoodsMenu *menu = Heap_Alloc(HEAP_ID_FIELD1, sizeof(DecorationGoodsMenu));
    return menu;
}

void DecorationGoodsMenu_Init(DecorationGoodsMenu *menu, FieldSystem *fieldSystem, u16 *startListPos, u16 *startCursorPos)
{
    menu->fieldSystem = fieldSystem;
    menu->state = DECORATION_GOODS_MENU_STATE_INIT;
    menu->scrollPrompts = NULL;
    menu->startListPos = startListPos;
    menu->startCursorPos = startCursorPos;

    LoadStandardWindowGraphics(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_UNDERGROUND, HEAP_ID_FIELD1);
}

void DecorationGoodsMenu_SetPlacedGoodData(DecorationGoodsMenu *menu, u8 currentPlacedGoods, u8 maxPlacedGoods)
{
    menu->currentPlacedGoods = currentPlacedGoods;
    menu->maxPlacedGoods = maxPlacedGoods;
}

void DecorationGoodsMenu_Free(DecorationGoodsMenu *menu)
{
    Heap_Free(menu);
}

const u32 DecorationGoodsMenu_GetLastInput(DecorationGoodsMenu *menu)
{
    return menu->lastInput;
}

BOOL DecorationGoodsMenu_Main(DecorationGoodsMenu *menu)
{
    switch (menu->state) {
    case DECORATION_GOODS_MENU_STATE_INIT:
        DecorationGoodsMenu_InitMenu(menu);
        break;
    case DECORATION_GOODS_MENU_STATE_MAIN:
        DecorationGoodsMenu_HandleInput(menu);
        break;
    case DECORATION_GOODS_MENU_STATE_OPTION_SELECTED:
        menu->state = DECORATION_GOODS_MENU_STATE_INIT;
        DecorationGoodsMenu_Clear(menu);
        return TRUE;
    }

    if (menu->scrollPrompts) {
        ScrollPrompts_UpdateAnim(menu->scrollPrompts);
    }

    return FALSE;
}

void DecorationGoodsMenu_HandleInput(DecorationGoodsMenu *menu)
{
    u32 input = UndergroundItemListMenu_ProcessInput(menu->itemListMenu);
    u32 trueInput = input >> 1;

    if (menu->goodsCount == trueInput) {
        trueInput = MENU_CANCEL;
    }

    u16 listPos, cursorPos;
    ListMenu_GetListAndCursorPos(menu->itemListMenu->listMenu, &listPos, &cursorPos);
    DecorationGoodsMenu_UpdateScrollPrompts(menu->scrollPrompts, listPos, ListMenu_GetAttribute(menu->itemListMenu->listMenu, LIST_MENU_COUNT), ListMenu_GetAttribute(menu->itemListMenu->listMenu, LIST_MENU_MAX_DISPLAY));

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        return;
    case MENU_CANCEL:
        menu->lastInput = MENU_CANCEL;
        menu->state = DECORATION_GOODS_MENU_STATE_OPTION_SELECTED;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    default:
        menu->lastInput = trueInput;
        menu->state = DECORATION_GOODS_MENU_STATE_OPTION_SELECTED;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    }
}

void DecorationGoodsMenu_PrintGoodDescription(ListMenu *listMenu, u32 value, u8 unused)
{
    Underground *underground = (Underground *)ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);
    u32 optionCount = ListMenu_GetAttribute(listMenu, LIST_MENU_COUNT);
    u32 index = value >> 1;

    int bankEntry;

    if (index == optionCount - 1) {
        bankEntry = UndergroundGoods_Text_ExitDescription;
    } else {
        bankEntry = UNDERGROUND_GOOD_DESCRIPTIONS_START + Underground_GetGoodAtSlotPC(underground, index) - 1;
    }

    UndergroundTextPrinter_PrintTextInstant(UndergroundMan_GetItemNameTextPrinter(), bankEntry, FALSE, NULL);
}

void DecorationGoodsMenu_InitMenu(DecorationGoodsMenu *menu);

void DecorationGoodsMenu_Clear(DecorationGoodsMenu *menu);

void DecorationGoodsMenu_UpdateScrollPrompts(ScrollPrompts *scrollPrompts, u16 listPos, u16 count, u16 maxDisplay);

void DecorationMenu_UpdateCursorPos(DecorationMenu *menu);
