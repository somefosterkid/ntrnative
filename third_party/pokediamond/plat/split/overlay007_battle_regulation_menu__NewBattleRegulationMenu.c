#include "pch/global_pch.h"
#define MessageLoader_Init NewMsgDataFromNarc
#define StringTemplate_Default MessageFormat_New
#define String_Init String_New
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

enum {
    DP_TEXT_BANK_POKEMON_CENTER_2F_COMMON = 207,
};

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

BOOL FieldTask_BattleRegulationMenu(FieldTask *task);

BattleRegulationMenu *NewBattleRegulationMenu(FieldSystem *fieldSystem)
{
    BattleRegulationMenu *menu = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(BattleRegulationMenu));

    MI_CpuClear8(menu, sizeof(BattleRegulationMenu));

    menu->state = 0;
    menu->fieldSystem = fieldSystem;
    menu->fieldSystem->battleRegulation = NULL;
    menu->strTemplate = StringTemplate_Default(HEAP_ID_FIELD1);
    menu->msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_POKEMON_CENTER_2F_COMMON, HEAP_ID_FIELD1);
    menu->fmtString = String_Init(180, HEAP_ID_FIELD1);
    menu->dstString = String_Init(180, HEAP_ID_FIELD1);
    menu->regulationName = String_Init(180, HEAP_ID_FIELD1);
    menu->cupString = String_Init(180, HEAP_ID_FIELD1);
    menu->heighWeightData = HeightWeightData_Load(HEAP_ID_FIELD2);

    return menu;
}

void OpenBattleRegulationMenu(FieldTask *task, u16 *result);
