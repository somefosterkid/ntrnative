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

DecorationMenu *DecorationMenu_New(void)
{
    DecorationMenu *menu = Heap_Alloc(HEAP_ID_FIELD1, sizeof(DecorationMenu));
    return menu;
}

void DecorationMenu_Init(DecorationMenu *menu, FieldSystem *fieldSystem, u16 *startListPos, u16 *startCursorPos)
{
    menu->fieldSystem = fieldSystem;
    menu->state = DECORATION_MENU_STATE_INIT;
    menu->startListPos = startListPos;
    menu->startCursorPos = startCursorPos;
    menu->cursorPos = 0;

    LoadStandardWindowGraphics(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_UNDERGROUND, HEAP_ID_FIELD1);
}

void DecorationMenu_Free(DecorationMenu *menu)
{
    Heap_Free(menu);
}

const u32 DecorationMenu_GetLastInput(DecorationMenu *menu)
{
    return menu->lastInput;
}

BOOL DecorationMenu_Main(DecorationMenu *menu)
{
    switch (menu->state) {
    case DECORATION_MENU_STATE_INIT:
        DecorationMenu_InitMenu(menu);
        break;
    case DECORATION_MENU_STATE_MAIN:
        DecorationMenu_HandleInput(menu);
        break;
    case DECORATION_MENU_STATE_OPTION_SELECTED:
        menu->state = DECORATION_MENU_STATE_INIT;
        DecorationMenu_Clear(menu);
        return TRUE;
    }

    return FALSE;
}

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

void DecorationGoodsMenu_Clear(DecorationGoodsMenu *menu);

void DecorationGoodsMenu_UpdateScrollPrompts(ScrollPrompts *scrollPrompts, u16 listPos, u16 count, u16 maxDisplay);

void DecorationMenu_UpdateCursorPos(DecorationMenu *menu);
