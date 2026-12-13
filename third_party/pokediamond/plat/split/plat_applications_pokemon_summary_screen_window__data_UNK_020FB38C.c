#include "applications/pokemon_summary_screen/window.h"

#include <nitro.h>
#include <string.h>

#include "generated/genders.h"
#include "generated/items.h"

#include "struct_defs/struct_02090800.h"

#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"

#include "bg_window.h"
#include "dexmode_checker.h"
#include "font.h"
#include "font_special_chars.h"
#include "heap.h"
#include "message.h"
#include "move_table.h"
#include "pokemon.h"
#include "render_window.h"
#include "ribbon.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "unk_02092494.h"
#include "unk_02094EDC.h"

#include "res/text/bank/pokemon_summary_screen.h"

// todo: consolidate this with more generic ones if this scheme is used elsewhere
enum SummaryTextAlignment {
    ALIGN_LEFT = 0,
    ALIGN_RIGHT,
    ALIGN_CENTER,
};

#define RIBBON_INDEX_TEXT_X 56

#define PP_TEXT_X 60
#define PP_TEXT_Y 16

void PrintStringToWindow(PokemonSummaryScreen *summaryScreen, Window *window, TextColor color, enum SummaryTextAlignment alignment);
void PrintTextToStaticWindow(PokemonSummaryScreen *summaryScreen, enum SummaryStaticWindow windowIndex, u32 entryID, TextColor color, enum SummaryTextAlignment alignment);
void PrintStaticWindows(PokemonSummaryScreen *summaryScreen);
void PrintMoveNameAndPP(PokemonSummaryScreen *summaryScreen, u32 moveIndex);
void DrawInfoPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawMemoPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawSkillsPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawConditionPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawBattleMovesPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawContestMovesPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawRibbonsPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawExitPageWindows(PokemonSummaryScreen *summaryScreen);

extern const WindowTemplate sStaticWindowTemplates[4096];

const WindowTemplate sExtraWindowTemplates_Info[] = {
    [SUMMARY_WINDOW_DEX_NUM] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 24,
        .tilemapTop = 5,
        .width = 6,
        .height = 2,
        .palette = 15,
        .baseTile = 0x23B,
    },
    [SUMMARY_WINDOW_SPECIES_NAME] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 23,
        .tilemapTop = 7,
        .width = 8,
        .height = 2,
        .palette = 15,
        .baseTile = 0x247,
    },
    [SUMMARY_WINDOW_OT_NAME] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 23,
        .tilemapTop = 11,
        .width = 8,
        .height = 2,
        .palette = 15,
        .baseTile = 0x257,
    },
    [SUMMARY_WINDOW_OT_ID] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 25,
        .tilemapTop = 13,
        .width = 4,
        .height = 2,
        .palette = 15,
        .baseTile = 0x267,
    },
    [SUMMARY_WINDOW_EXP] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 24,
        .tilemapTop = 17,
        .width = 6,
        .height = 2,
        .palette = 15,
        .baseTile = 0x271,
    },
    [SUMMARY_WINDOW_EXP_NEXT_LV] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 24,
        .tilemapTop = 21,
        .width = 6,
        .height = 2,
        .palette = 15,
        .baseTile = 0x27F,
    },
};

const WindowTemplate sExtraWindowTemplates_Memo[] = {
    [SUMMARY_WINDOW_MEMO] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 14,
        .tilemapTop = 5,
        .width = 17,
        .height = 18,
        .palette = 15,
        .baseTile = 0x23B,
    },
};

const WindowTemplate sExtraWindowTemplates_Skills[] = {
    [SUMMARY_WINDOW_HP] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 23,
        .tilemapTop = 4,
        .width = 7,
        .height = 2,
        .palette = 15,
        .baseTile = 0x23B,
    },
    [SUMMARY_WINDOW_ATTACK] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 25,
        .tilemapTop = 7,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x249,
    },
    [SUMMARY_WINDOW_DEFENSE] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 25,
        .tilemapTop = 9,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x24F,
    },
    [SUMMARY_WINDOW_SP_ATTACK] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 25,
        .tilemapTop = 11,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x255,
    },
    [SUMMARY_WINDOW_SP_DEFENSE] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 25,
        .tilemapTop = 13,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x25B,
    },
    [SUMMARY_WINDOW_SPEED] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 25,
        .tilemapTop = 15,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x261,
    },
    [SUMMARY_WINDOW_ABILITY] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 18,
        .width = 11,
        .height = 2,
        .palette = 15,
        .baseTile = 0x267,
    },
    [SUMMARY_WINDOW_ABILITY_DESCRIPTION] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 14,
        .tilemapTop = 20,
        .width = 18,
        .height = 4,
        .palette = 15,
        .baseTile = 0x27D,
    },
};

const WindowTemplate sExtraWindowTemplates_BattleMoves[] = {
    [SUMMARY_WINDOW_BATTLE_MOVE_1] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 4,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x23B,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_2] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 8,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x267,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_3] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 12,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x293,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_4] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 16,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x2BF,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_5] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 20,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x2EB,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_POWER] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 12,
        .tilemapTop = 10,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x317,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_ACCURACY] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 12,
        .tilemapTop = 12,
        .width = 3,
        .height = 2,
        .palette = 15,
        .baseTile = 0x31D,
    },
    [SUMMARY_WINDOW_BATTLE_MOVE_DESCRIPTION] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 1,
        .tilemapTop = 14,
        .width = 15,
        .height = 10,
        .palette = 15,
        .baseTile = 0x323,
    },
};

const WindowTemplate sExtraWindowTemplates_ContestMoves[] = {
    [SUMMARY_WINDOW_CONTEST_MOVE_1] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 4,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x23B,
    },
    [SUMMARY_WINDOW_CONTEST_MOVE_2] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 8,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x267,
    },
    [SUMMARY_WINDOW_CONTEST_MOVE_3] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 12,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x293,
    },
    [SUMMARY_WINDOW_CONTEST_MOVE_4] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 16,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x2BF,
    },
    [SUMMARY_WINDOW_CONTEST_MOVE_5] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 21,
        .tilemapTop = 20,
        .width = 11,
        .height = 4,
        .palette = 15,
        .baseTile = 0x2EB,
    },
    [SUMMARY_WINDOW_CONTEST_MOVE_DESCRIPTION] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 1,
        .tilemapTop = 18,
        .width = 15,
        .height = 6,
        .palette = 15,
        .baseTile = 0x317,
    },
};

const WindowTemplate sExtraWindowTemplates_Ribbons[] = {
    [SUMMARY_WINDOW_RIBBON_COUNT] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 26,
        .tilemapTop = 21,
        .width = 5,
        .height = 2,
        .palette = 15,
        .baseTile = 0x23B,
    },
    [SUMMARY_WINDOW_RIBBON_INDEX] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 24,
        .tilemapTop = 15,
        .width = 7,
        .height = 2,
        .palette = 15,
        .baseTile = 0x245,
    },
    [SUMMARY_WINDOW_RIBBON_NAME] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 1,
        .tilemapTop = 18,
        .width = 21,
        .height = 2,
        .palette = 15,
        .baseTile = 0x253,
    },
    [SUMMARY_WINDOW_RIBBON_DESCRIPTION] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 1,
        .tilemapTop = 20,
        .width = 30,
        .height = 4,
        .palette = 15,
        .baseTile = 0x27D,
    },
};

const WindowTemplate sExtraWindowTemplates_Condition[] = {
    [SUMMARY_WINDOW_POFFIN_BUTTON_PROMPT] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 26,
        .tilemapTop = 0,
        .width = 5,
        .height = 2,
        .palette = 15,
        .baseTile = 0x23B,
    },
    [SUMMARY_WINDOW_FAVORITE_FOOD] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 1,
        .tilemapTop = 20,
        .width = 12,
        .height = 4,
        .palette = 15,
        .baseTile = 0x24D,
    },
    [SUMMARY_WINDOW_POFFIN_FEED_MSG] = {
        .bgLayer = BG_LAYER_MAIN_1,
        .tilemapLeft = 2,
        .tilemapTop = 21,
        .width = 27,
        .height = 2,
        .palette = 14,
        .baseTile = 0x27D,
    },
};

void PokemonSummaryScreen_DrawStaticWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_AddExtraWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_RemoveExtraWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_RemoveWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintNicknameAndGender(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintLevel(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintItemName(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ClearAndPrintButtonPrompt(PokemonSummaryScreen *summaryScreen, u32 entryID);

BOOL DoesMonOTMatchPlayer(PokemonSummaryScreen *summaryScreen);

void PrintStringToWindow(PokemonSummaryScreen *summaryScreen, Window *window, TextColor color, enum SummaryTextAlignment alignment);

void PrintTextToStaticWindow(PokemonSummaryScreen *summaryScreen, enum SummaryStaticWindow windowIndex, u32 entryID, TextColor color, enum SummaryTextAlignment alignment);

void SetAndFormatNumberBuf(PokemonSummaryScreen *summaryScreen, u32 entryID, u32 number, u8 digits, u8 paddingMode);

void PrintCurrentAndMaxInfo(PokemonSummaryScreen *summaryScreen, u32 moveIndex, u32 slashEntryID, u32 curEntryID, u32 maxEntryID, u16 curValue, u16 maxValue, u8 digits, u8 xOffset, u8 yOffset);

void PrintStaticWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_DrawExtraWindows(PokemonSummaryScreen *summaryScreen);

void DrawInfoPageWindows(PokemonSummaryScreen *summaryScreen);

void PrintTrainerMemo(Window *window, Pokemon *mon, BOOL monOTMatches);

void DrawMemoPageWindows(PokemonSummaryScreen *summaryScreen);

void DrawSkillsPageWindows(PokemonSummaryScreen *summaryScreen);

void DrawConditionPageWindows(PokemonSummaryScreen *summaryScreen);

void DrawBattleMovesPageWindows(PokemonSummaryScreen *summaryScreen);

void DrawContestMovesPageWindows(PokemonSummaryScreen *summaryScreen);

void DrawRibbonsPageWindows(PokemonSummaryScreen *summaryScreen);

void DrawExitPageWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintRibbonIndexAndMax(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintRibbonNameAndDesc(PokemonSummaryScreen *summaryScreen);

void PrintMoveNameAndPP(PokemonSummaryScreen *summaryScreen, u32 moveIndex);

void PokemonSummaryScreen_PrintBattleMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);

void PokemonSummaryScreen_ClearBattleAttributeWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ShowMove5OrCancel(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_HideMoveCancelText(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SwapMoveNameAndPP(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintHMMovesCantBeForgotten(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintContestMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);

void PokemonSummaryScreen_ClearContestAttributeWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintPoffinFeedMsg(PokemonSummaryScreen *summaryScreen, enum SummaryPoffinFeedMsg msg);
