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

void PrintMessage(BattleRegulationMenu *menu, int entryID)
{
    if (Window_IsInUse(&menu->windowMsgBox) == FALSE) {
        Window_Init(&menu->windowMsgBox);
        FieldMessage_AddWindow(menu->fieldSystem->bgConfig, &menu->windowMsgBox, BG_LAYER_MAIN_3);
        FieldMessage_DrawWindow(&menu->windowMsgBox, SaveData_GetOptions(menu->fieldSystem->saveData));
    } else {
        FieldMessage_ClearWindow(&menu->windowMsgBox);
    }

    MessageLoader_GetString(menu->msgLoader, entryID, menu->fmtString);
    StringTemplate_Format(menu->strTemplate, menu->dstString, menu->fmtString);

    menu->printerID = FieldMessage_Print(&menu->windowMsgBox, menu->dstString, SaveData_GetOptions(menu->fieldSystem->saveData), 1);
}

void RemoveMsgBox(BattleRegulationMenu *menu, BOOL clear)
{
    if (clear) {
        Window_EraseMessageBox(&menu->windowMsgBox, FALSE);
        Window_ClearAndCopyToVRAM(&menu->windowMsgBox);
    }

    Window_Remove(&menu->windowMsgBox);
}

void GetBattleRegulationName(BattleRegulationMenu *menu, int index)
{
    BattleRegulation_GetNameByIndex(menu->fieldSystem->saveData, index, menu->regulationName, HEAP_ID_FIELD1);
    StringTemplate_SetString(menu->strTemplate, 0, menu->regulationName, 0, 1, GAME_LANGUAGE);
}

void ShowListMenuRegulations(BattleRegulationMenu *menu)
{
    ListMenuTemplate template;
    Window *window = &(menu->windowRegulations);
    BattleRegulation *battleRegulation = BattleRegulation_Load(menu->fieldSystem->saveData, 0);
    int count = 5;

    if (battleRegulation) {
        count++;
    }

    if (Window_IsInUse(window) == FALSE) {
        menu->strListRegulations = StringList_New(count + 2, HEAP_ID_FIELD1);

        Window_Add(menu->fieldSystem->bgConfig, window, BG_LAYER_MAIN_3, 1, 1, 16, (count + 2) * 2, 13, 1);
        Window_DrawStandardFrame(&menu->windowRegulations, 1, BASE_TILE_STANDARD_WINDOW_FRAME, 11);
        StringList_AddFromMessageBank(menu->strListRegulations, menu->msgLoader, PokemonCenter2FCommon_Text_NoRestrictions, 12);

        for (int i = 0; i < count; i++) {
            GetBattleRegulationName(menu, i);

            MessageLoader_GetString(menu->msgLoader, PokemonCenter2FCommon_Text_Cup, menu->regulationName);
            StringTemplate_Format(menu->strTemplate, menu->cupString, menu->regulationName);
            StringList_AddFromString(menu->strListRegulations, menu->cupString, i);
        }

        StringList_AddFromMessageBank(menu->strListRegulations, menu->msgLoader, PokemonCenter2FCommon_Text_Cancel, MENU_CANCEL);
    }

    template = sListMenuTemplate;
    template.count = count + 2;
    template.maxDisplay = count + 2;
    template.choices = menu->strListRegulations;
    template.window = &menu->windowRegulations;
    template.parent = menu;

    menu->listMenuRegulations = ListMenu_New(&template, 0, menu->cursorPosRegulations, HEAP_ID_FIELD1);
    Window_CopyToVRAM(&menu->windowRegulations);
}

void RemoveListMenuRegulations(BattleRegulationMenu *menu)
{
    if (menu->listMenuRegulations) {
        ListMenu_Free(menu->listMenuRegulations, NULL, NULL);
        Window_EraseStandardFrame(&menu->windowRegulations, TRUE);
        Bg_ScheduleTilemapTransfer(menu->windowRegulations.bgConfig, menu->windowRegulations.bgLayer);
        Window_Remove(&menu->windowRegulations);
        StringList_Free(menu->strListRegulations);

        menu->listMenuRegulations = NULL;
    }
}

int ProcessListMenuInputRegulations(BattleRegulationMenu *menu);

extern ConfirmMenuEntry sConfirmMenuEntries[3];

void ShowListMenuConfirm(BattleRegulationMenu *menu);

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
