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

void PrintMessage(BattleRegulationMenu *menu, int entryID);

void RemoveMsgBox(BattleRegulationMenu *menu, BOOL clear);

void GetBattleRegulationName(BattleRegulationMenu *menu, int index);

void ShowListMenuRegulations(BattleRegulationMenu *menu);

void RemoveListMenuRegulations(BattleRegulationMenu *menu);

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

BOOL FieldTask_BattleRegulationMenu(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    BattleRegulationMenu *menu = FieldTask_GetEnv(task);
    int input;

    switch (menu->state) {
    case STATE_PRINT_WHICH_RULESET:
        PrintMessage(menu, PokemonCenter2FCommon_Text_WhichSetOfRules);
        menu->state++;
        break;
    case STATE_SHOW_LIST_MENU_REGULATIONS:
        if (FieldMessage_FinishedPrinting(menu->printerID)) {
            ShowListMenuRegulations(menu);
            menu->state++;
        }
        break;
    case STATE_HANDLE_INPUT_REGULATIONS:
        input = ProcessListMenuInputRegulations(menu);

        if (input == -1) {
            *menu->result = 2;
            menu->state = STATE_EXIT;
        } else if (input == 2) {
            *menu->result = 3;
            menu->state = STATE_EXIT;
        } else if (input == 1) {
            menu->state = STATE_SHOW_LIST_MENU_CONFIRM;
        }
        break;
    case STATE_SHOW_LIST_MENU_CONFIRM:
        ShowListMenuConfirm(menu);
        menu->state++;
        break;
    case STATE_HANDLE_INPUT_CONFIRM:
        input = ProcessListMenuInputConfirm(menu);

        if (input == -1) {
            menu->state = STATE_HANDLE_INPUT_REGULATIONS;
        } else if (input == 1) {
            menu->state = STATE_CHECK_VALID_TEAM;
        } else if (input == 2) {
            menu->state = STATE_PRINT_RULES;
        }
        break;
    case STATE_CHECK_VALID_TEAM:
        if (HandleBattleRegulationValidationResult(menu)) {
            *menu->result = 1;
            menu->state = STATE_EXIT;
        } else {
            menu->state = STATE_WAIT_MESSAGE_INVALID_TEAM;
        }
        break;
    case STATE_WAIT_MESSAGE_INVALID_TEAM:
        if (FieldMessage_FinishedPrinting(menu->printerID)) {
            if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
                menu->state = STATE_PRINT_WHICH_RULESET;
            }
        }
        break;
    case STATE_PRINT_RULES:
        RemoveMsgBox(menu, TRUE);
        ShowBattleRegulationRules(menu);
        menu->state++;
        break;
    case STATE_RESHOW_MENU_AFTER_RULES:
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
            RemoveRulesWindow(menu);
            PrintMessage(menu, PokemonCenter2FCommon_Text_WhichSetOfRules);
            ShowListMenuRegulations(menu);
            menu->state = STATE_WAIT_RESHOW_CONFIRM_MENU;
        }
        break;
    case STATE_WAIT_RESHOW_CONFIRM_MENU:
        if (FieldMessage_FinishedPrinting(menu->printerID)) {
            menu->state = STATE_SHOW_LIST_MENU_CONFIRM;
        }
        break;
    case STATE_UNUSED:
        break;
    case STATE_EXIT:
        RemoveListMenuRegulations(menu);
        RemoveMsgBox(menu, FALSE);
        StringTemplate_Free(menu->strTemplate);
        MessageLoader_Free(menu->msgLoader);
        String_Free(menu->fmtString);
        String_Free(menu->dstString);
        String_Free(menu->regulationName);
        String_Free(menu->cupString);
        HeightWeightData_Free(menu->heighWeightData);
        Heap_Free(menu);
        return TRUE;
    default:
        return TRUE;
    }

    return FALSE;
}

BattleRegulationMenu *NewBattleRegulationMenu(FieldSystem *fieldSystem);

void OpenBattleRegulationMenu(FieldTask *task, u16 *result);
