#include "pch/global_pch.h"
#define Font_CalcStringWidth sub_02002E14
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetString ReadMsgDataIntoString
#define MessageLoader_Init NewMsgDataFromNarc
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetNumber BufferIntegerAsString
#define String_Free String_Delete
#define String_Init String_New
#define Text_AddPrinterWithParams AddTextPrinterParameterized
#define Window_Add AddWindowParameterized
#define Window_CopyToVRAM CopyWindowToVram
#define Window_DrawStandardFrame DrawFrameAndWindow1
#define Window_FillTilemap FillWindowPixelBuffer
#define sBattleRegulationRules ov06_022522CC
#define sBattleRegulationValueMessages ov06_022522D8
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

/* D/P: the Plat unk_0353 texts are D/P msg bank 314 (narc_0314), 14 entries earlier */
#undef TEXT_BANK_UNK_0353
#define TEXT_BANK_UNK_0353 314
#undef Unk0353_Text_StandardCup
#define Unk0353_Text_StandardCup 56
#undef Unk0353_Text_FancyCup
#define Unk0353_Text_FancyCup 57
#undef Unk0353_Text_LittleCup
#define Unk0353_Text_LittleCup 58
#undef Unk0353_Text_LightCup
#define Unk0353_Text_LightCup 59
#undef Unk0353_Text_DoubleCup
#define Unk0353_Text_DoubleCup 60
#undef Unk0353_Text_RuleNoOfPokemon
#define Unk0353_Text_RuleNoOfPokemon 61
#undef Unk0353_Text_RulePokemonLevel
#define Unk0353_Text_RulePokemonLevel 62
#undef Unk0353_Text_RuleTotalLevels
#define Unk0353_Text_RuleTotalLevels 63
#undef Unk0353_Text_RuleHeight
#define Unk0353_Text_RuleHeight 64
#undef Unk0353_Text_RuleWeight
#define Unk0353_Text_RuleWeight 65
#undef Unk0353_Text_RuleEvolvedPokemon
#define Unk0353_Text_RuleEvolvedPokemon 66
#undef Unk0353_Text_RuleSpecialPokemon
#define Unk0353_Text_RuleSpecialPokemon 67
#undef Unk0353_Text_RuleSamePokemon
#define Unk0353_Text_RuleSamePokemon 68
#undef Unk0353_Text_RuleSameItems
#define Unk0353_Text_RuleSameItems 69
#undef Unk0353_Text_ValueNoOfPokemon
#define Unk0353_Text_ValueNoOfPokemon 70
#undef Unk0353_Text_ValueMaxLevel
#define Unk0353_Text_ValueMaxLevel 71
#undef Unk0353_Text_ValueMaxTotalLevels
#define Unk0353_Text_ValueMaxTotalLevels 72
#undef Unk0353_Text_ValueMaxHeight
#define Unk0353_Text_ValueMaxHeight 73
#undef Unk0353_Text_ValueMinHeight
#define Unk0353_Text_ValueMinHeight 74
#undef Unk0353_Text_ValueMaxWeight
#define Unk0353_Text_ValueMaxWeight 75
#undef Unk0353_Text_ValueMinWeight
#define Unk0353_Text_ValueMinWeight 76
#undef Unk0353_Text_ValuePokemonPermitted
#define Unk0353_Text_ValuePokemonPermitted 77
#undef Unk0353_Text_ValuePokemonBanned
#define Unk0353_Text_ValuePokemonBanned 78
#undef Unk0353_Text_ValueItemsPermitted
#define Unk0353_Text_ValueItemsPermitted 79
#undef Unk0353_Text_ValueItemsBanned
#define Unk0353_Text_ValueItemsBanned 80
#undef Unk0353_Text_Cup
#define Unk0353_Text_Cup 81
#undef Unk0353_Text_NoRestrictions
#define Unk0353_Text_NoRestrictions 82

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

int ProcessListMenuInputRegulations(BattleRegulationMenu *menu);

extern ConfirmMenuEntry sConfirmMenuEntries[3];

void ShowListMenuConfirm(BattleRegulationMenu *menu);

int ProcessListMenuInputConfirm(BattleRegulationMenu *menu);

#define RULES_COUNT 9

extern u8 sBattleRegulationRules[RULES_COUNT];

extern u8 sBattleRegulationValueMessages[RULES_COUNT];

void ShowBattleRegulationRules(BattleRegulationMenu *menu)
{
    StringTemplate *strTemplate = menu->strTemplate;
    int i, ruleValue, valueMessage;
    const int yOffset = 16;
    const int xOffset = 2;
    const int lineHeight = 15;
    const int xOffsetCupName = 55;
    const int xRightSide = (24 * 8) - 1;

    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0353, HEAP_ID_FIELD1);
    String *fmtString = String_Init(180, HEAP_ID_FIELD1);
    String *dstString = String_Init(180, HEAP_ID_FIELD1);
    Window *window = &menu->windowRules;

    Window_Add(menu->fieldSystem->bgConfig, window, BG_LAYER_MAIN_3, 4, 2, 24, 19, 13, 1);
    Window_DrawStandardFrame(window, 1, BASE_TILE_STANDARD_WINDOW_FRAME, 11);
    Window_FillTilemap(window, 15);

    GetBattleRegulationName(menu, menu->cursorPosRegulations - 1);

    MessageLoader_GetString(msgLoader, Unk0353_Text_Cup, fmtString);
    StringTemplate_Format(strTemplate, dstString, fmtString);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, dstString, xOffset + xOffsetCupName, 0, TEXT_SPEED_NO_TRANSFER, NULL);

    for (i = 0; i < RULES_COUNT; i++) {
        MessageLoader_GetString(msgLoader, Unk0353_Text_RuleNoOfPokemon + i, fmtString);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, fmtString, xOffset, yOffset + lineHeight * i, TEXT_SPEED_NO_TRANSFER, NULL);
    }

    for (i = 0; i < RULES_COUNT; i++) {
        ruleValue = BattleRegulation_GetRuleValue(menu->fieldSystem->battleRegulation, sBattleRegulationRules[i]);
        valueMessage = sBattleRegulationValueMessages[i];

        switch (sBattleRegulationRules[i]) {
        case BATTLE_REGULATION_RULE_TEAM_SIZE:
            StringTemplate_SetNumber(strTemplate, 0, ruleValue, 1, 1, 1);
            break;
        case BATTLE_REGULATION_RULE_MAX_LEVEL:
            StringTemplate_SetNumber(strTemplate, 0, ruleValue, 3, 0, 1);
            break;
        case BATTLE_REGULATION_RULE_MAX_TOTAL_LEVEL:
            if (ruleValue == 0) {
                valueMessage = Unk0353_Text_NoRestrictions;
            } else {
                StringTemplate_SetNumber(strTemplate, 0, ruleValue, 3, 0, 1);
            }
            break;
        case BATTLE_REGULATION_RULE_HEIGHT_RESTRICT:
            ruleValue = (ruleValue >= 0) ? (((ruleValue * 10 * 1000) / 254 + 5) / 10) : -(((-ruleValue * 10 * 1000) / 254 + 5) / 10);

            StringTemplate_SetNumber(strTemplate, 0, abs(ruleValue / 12), 2, 0, 1);
            StringTemplate_SetNumber(strTemplate, 1, abs(ruleValue % 12), 2, 2, 1);

            if (ruleValue == 0) {
                valueMessage = Unk0353_Text_NoRestrictions;
            } else if (ruleValue > 0) {
                valueMessage++;
            }
            break;
        case BATTLE_REGULATION_RULE_WEIGHT_RESTRICT:
            ruleValue = (ruleValue >= 0) ? (((ruleValue * 220462) + 50000) / 100000) : -(((-ruleValue * 220462) + 50000) / 100000);
            StringTemplate_SetNumber(strTemplate, 0, abs(ruleValue), 3, 0, 1);

            if (ruleValue == 0) {
                valueMessage = Unk0353_Text_NoRestrictions;
            } else if (ruleValue > 0) {
                valueMessage++;
            }
            break;
        case BATTLE_REGULATION_RULE_EVOLUTION_RESTRICT:
        case BATTLE_REGULATION_RULE_SPECIAL_SPECIES_RESTRICT:
        case BATTLE_REGULATION_RULE_SPECIES_UNIQUE:
        case BATTLE_REGULATION_RULE_ITEM_UNIQUE:
            if (ruleValue == 0) {
                valueMessage++;
            }
            break;
        default:
            break;
        }

        MessageLoader_GetString(msgLoader, valueMessage, fmtString);
        StringTemplate_Format(strTemplate, dstString, fmtString);
        int valueWidth = Font_CalcStringWidth(FONT_SYSTEM, dstString, 0);
        int valueXOffset = xRightSide - valueWidth;

        Text_AddPrinterWithParams(window, FONT_SYSTEM, dstString, valueXOffset, yOffset + lineHeight * i, TEXT_SPEED_NO_TRANSFER, NULL);
    }

    String_Free(fmtString);
    String_Free(dstString);
    MessageLoader_Free(msgLoader);
    Window_CopyToVRAM(window);
}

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
