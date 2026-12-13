#include "pch/global_pch.h"
#define SaveData_GetParty SaveArray_Party_Get
#define Sound_PlayEffect PlaySE
#define StringTemplate_SetNumber BufferIntegerAsString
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

BOOL HandleBattleRegulationValidationResult(BattleRegulationMenu *menu)
{
    Party *party = SaveData_GetParty(menu->fieldSystem->saveData);
    enum BattleRegulationValidationResult result = BattleRegulation_SelectValidPokemon(menu->fieldSystem->battleRegulation, party, menu->heighWeightData);
    int ruleValue;

    switch (result) {
    case BATTLE_REGULATION_VALIDATION_RESULT_SUCCESS:
        return TRUE;
    case BATTLE_REGULATION_VALIDATION_RESULT_INVALID_TEAM_SIZE:
        Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);
        GetBattleRegulationName(menu, menu->cursorPosRegulations - 1);
        ruleValue = BattleRegulation_GetRuleValue(menu->fieldSystem->battleRegulation, BATTLE_REGULATION_RULE_TEAM_SIZE);
        StringTemplate_SetNumber(menu->strTemplate, 1, ruleValue, 1, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        PrintMessage(menu, PokemonCenter2FCommon_Text_NeedXPokemonForCup);
        break;
    default:
    case BATTLE_REGULATION_VALIDATION_RESULT_TOTAL_LEVEL_EXCEEDED:
        Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);
        GetBattleRegulationName(menu, menu->cursorPosRegulations - 1);
        ruleValue = BattleRegulation_GetRuleValue(menu->fieldSystem->battleRegulation, BATTLE_REGULATION_RULE_MAX_TOTAL_LEVEL);
        StringTemplate_SetNumber(menu->strTemplate, 1, ruleValue, 3, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        PrintMessage(menu, PokemonCenter2FCommon_Text_CantFormTeamWithLevelLimit);
        break;
    }

    return FALSE;
}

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
