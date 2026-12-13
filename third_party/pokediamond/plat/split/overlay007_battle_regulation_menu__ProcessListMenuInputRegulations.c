#include "pch/global_pch.h"
#define ListMenu_CalcTrueCursorPos ListMenuGetCurrentItemArrayId
#define ListMenu_GetListAndCursorPos ListMenuGetScrollAndRow
#define ListMenu_New ListMenuInit
#define Sound_PlayEffect PlaySE
#define StringList_AddFromMessageBank ListMenuItems_AppendFromMsgData
#define StringList_New ListMenuItems_New
#define Window_Add AddWindowParameterized
#define Window_CopyToVRAM CopyWindowToVram
#define Window_DrawStandardFrame DrawFrameAndWindow1
#define sConfirmMenuEntries ov06_022522E4
#define sListMenuTemplate ov06_0224F704
#include "overlay007/battle_regulation_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"

#include "field/field_system.h"

#include "battle_regulation.h"
#include "battle_regulation_validation.h"
#include "bg_window.h"
#include "field_message.h"
#include "field_task.h"
#include "font.h"
#include "heap.h"
#include "height_weight_data.h"
#include "list_menu.h"
#include "message.h"
#include "party.h"
#include "pokedex_heightweight.h"
#include "render_window.h"
#include "save_player.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/pokemon_center_2f_common.h"
#include "res/text/bank/unk_0353.h"

/* D/P field BG3 tile layout differs from Plat (no map transition dropdown): the message window base tile is 0x32D (Plat BASE_TILE_MESSAGE_WINDOW = 0x237) */
#define DP_BASE_TILE_MESSAGE_WINDOW 0x32D

typedef struct BattleRegulationMenu {
    ListMenu *listMenuRegulations;
    ListMenu *listMenuConfirm;
    StringList *strListRegulations;
    StringList *strListConfirm;
    FieldSystem *fieldSystem;
    String *fmtString;
    String *dstString;
    String *regulationName;
    String *cupString;
    Window windowRules;
    Window windowRegulations;
    Window windowConfirm;
    Window windowMsgBox;
    StringTemplate *strTemplate;
    MessageLoader *msgLoader;
    HeightWeightData *heighWeightData;
    u16 *result;
    int printerID;
    u16 cursorPosRegulations;
    u16 cursorPosConfirm;
    int state;
    u16 unk_80;
    u16 unk_82;
} BattleRegulationMenu;

typedef struct ConfirmMenuEntry {
    u32 bankEntry;
    u32 index;
} ConfirmMenuEntry;

extern const ListMenuTemplate sListMenuTemplate;

void PrintMessage(BattleRegulationMenu *menu, int entryID);

void RemoveMsgBox(BattleRegulationMenu *menu, BOOL clear);

void GetBattleRegulationName(BattleRegulationMenu *menu, int index);

void ShowListMenuRegulations(BattleRegulationMenu *menu);

void RemoveListMenuRegulations(BattleRegulationMenu *menu);

int ProcessListMenuInputRegulations(BattleRegulationMenu *menu)
{
    int input = ListMenu_ProcessInput(menu->listMenuRegulations);
    ListMenu_GetListAndCursorPos(menu->listMenuRegulations, NULL, &menu->cursorPosRegulations);

    u16 v1 = menu->unk_80;
    ListMenu_CalcTrueCursorPos(menu->listMenuRegulations, &menu->unk_80);

    if (v1 != menu->unk_80) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
    }

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        return 0;
    case 12:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->fieldSystem->battleRegulation = NULL;
        RemoveListMenuRegulations(menu);
        return 2;
    case MENU_CANCEL:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->fieldSystem->battleRegulation = NULL;
        RemoveListMenuRegulations(menu);
        return -1;
    default:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        menu->fieldSystem->battleRegulation = BattleRegulation_GetByIndex(menu->fieldSystem->saveData, input);
        break;
    }

    return 1;
}

extern ConfirmMenuEntry sConfirmMenuEntries[3];

void ShowListMenuConfirm(BattleRegulationMenu *menu)
{
    ListMenuTemplate template;
    int count = 3;
    int tilemapTop = 10;
    int width = 9;
    int tilemapLeft = 22;
    ConfirmMenuEntry *menuEntry = sConfirmMenuEntries;

    menu->strListConfirm = StringList_New(count, HEAP_ID_FIELD1);

    Window_Add(menu->fieldSystem->bgConfig, &menu->windowConfirm, BG_LAYER_MAIN_3, tilemapLeft, tilemapTop, width, count * 2, 13, DP_BASE_TILE_MESSAGE_WINDOW - width * count * 2);
    Window_DrawStandardFrame(&menu->windowConfirm, 1, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    for (int i = 0; i < count; i++) {
        StringList_AddFromMessageBank(menu->strListConfirm, menu->msgLoader, menuEntry->bankEntry, menuEntry->index);
        menuEntry++;
    }

    template = sListMenuTemplate;
    template.count = count;
    template.maxDisplay = count;
    template.choices = menu->strListConfirm;
    template.window = &menu->windowConfirm;
    template.parent = menu;

    menu->listMenuConfirm = ListMenu_New(&template, 0, menu->cursorPosConfirm, HEAP_ID_FIELD1);
    Window_CopyToVRAM(&menu->windowConfirm);
}

int ProcessListMenuInputConfirm(BattleRegulationMenu *menu);

#define RULES_COUNT 9

extern u8 sBattleRegulationRules[RULES_COUNT];

extern u8 sBattleRegulationValueMessages[RULES_COUNT];

void ShowBattleRegulationRules(BattleRegulationMenu *menu);

void RemoveRulesWindow(BattleRegulationMenu *menu);

BOOL HandleBattleRegulationValidationResult(BattleRegulationMenu *menu);

enum BattleRegulationMenuState {
    STATE_PRINT_WHICH_RULESET = 0,
    STATE_SHOW_LIST_MENU_REGULATIONS,
    STATE_HANDLE_INPUT_REGULATIONS,
    STATE_SHOW_LIST_MENU_CONFIRM,
    STATE_HANDLE_INPUT_CONFIRM,
    STATE_CHECK_VALID_TEAM,
    STATE_WAIT_MESSAGE_INVALID_TEAM,
    STATE_PRINT_RULES,
    STATE_RESHOW_MENU_AFTER_RULES,
    STATE_WAIT_RESHOW_CONFIRM_MENU,
    STATE_UNUSED,
    STATE_EXIT,
};

BOOL FieldTask_BattleRegulationMenu(FieldTask *task);

BattleRegulationMenu *NewBattleRegulationMenu(FieldSystem *fieldSystem);

void OpenBattleRegulationMenu(FieldTask *task, u16 *result);
