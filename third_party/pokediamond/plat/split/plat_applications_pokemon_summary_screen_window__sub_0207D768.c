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
static void PrintTextToStaticWindow(PokemonSummaryScreen *summaryScreen, enum SummaryStaticWindow windowIndex, u32 entryID, TextColor color, enum SummaryTextAlignment alignment);
static void PrintStaticWindows(PokemonSummaryScreen *summaryScreen);
static void PrintMoveNameAndPP(PokemonSummaryScreen *summaryScreen, u32 moveIndex);
static void DrawInfoPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawMemoPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawSkillsPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawConditionPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawBattleMovesPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawContestMovesPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawRibbonsPageWindows(PokemonSummaryScreen *summaryScreen);
static void DrawExitPageWindows(PokemonSummaryScreen *summaryScreen);

extern const WindowTemplate sStaticWindowTemplates[];

extern const WindowTemplate sExtraWindowTemplates_Info[];

extern const WindowTemplate sExtraWindowTemplates_Memo[];

extern const WindowTemplate sExtraWindowTemplates_Skills[];

extern const WindowTemplate sExtraWindowTemplates_BattleMoves[];

extern const WindowTemplate sExtraWindowTemplates_ContestMoves[];

extern const WindowTemplate sExtraWindowTemplates_Ribbons[];

extern const WindowTemplate sExtraWindowTemplates_Condition[];

void PokemonSummaryScreen_DrawStaticWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_AddExtraWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_RemoveExtraWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_RemoveWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintNicknameAndGender(PokemonSummaryScreen *summaryScreen)
{
    Window *window = &summaryScreen->staticWindows[SUMMARY_WINDOW_MON_NICKNAME_GENDER];

    Window_FillTilemap(window, 0);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, summaryScreen->monData.nickname, 0, 0, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_WHITE, NULL);

    if (summaryScreen->monData.hideGender == FALSE) {
        if (summaryScreen->monData.gender == GENDER_MALE) {
            MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_MaleSymbol, summaryScreen->string);
            PrintStringToWindow(summaryScreen, window, SUMMARY_TEXT_BLUE, ALIGN_RIGHT);
        } else if (summaryScreen->monData.gender == GENDER_FEMALE) {
            MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_FemaleSymbol, summaryScreen->string);
            PrintStringToWindow(summaryScreen, window, SUMMARY_TEXT_RED, ALIGN_RIGHT);
        }
    }

    Window_ScheduleCopyToVRAM(window);
}

void PokemonSummaryScreen_PrintLevel(PokemonSummaryScreen *summaryScreen)
{
    Window *window = &summaryScreen->staticWindows[SUMMARY_WINDOW_MON_LEVEL];
    Window_FillTilemap(window, 0);

    String *buf;
    if (summaryScreen->monData.isEgg == FALSE) {
        FontSpecialChars_DrawPartyScreenLevelText(summaryScreen->unk_684, 1, window, 0, 5);

        buf = MessageLoader_GetNewString(summaryScreen->msgLoader, PokemonSummary_Text_TemplateMonLevel);

        StringTemplate_SetNumber(summaryScreen->strFormatter, 0, summaryScreen->monData.level, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->string, buf);
        String_Free(buf);
        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, summaryScreen->string, 16, 0, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLACK, NULL);
    }

    Window_ScheduleCopyToVRAM(window);
}

void PokemonSummaryScreen_PrintItemName(PokemonSummaryScreen *summaryScreen)
{
    String *buf;

    Window_FillTilemap(&summaryScreen->staticWindows[SUMMARY_WINDOW_ITEM_NAME], 0);

    if (summaryScreen->monData.heldItem != ITEM_NONE) {
        StringTemplate_SetItemName(summaryScreen->strFormatter, 0, summaryScreen->monData.heldItem);
        buf = MessageLoader_GetNewString(summaryScreen->msgLoader, PokemonSummary_Text_TemplateItemName);
        StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->string, buf);
        String_Free(buf);
    } else {
        MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_None, summaryScreen->string);
    }

    PrintStringToWindow(summaryScreen, &summaryScreen->staticWindows[SUMMARY_WINDOW_ITEM_NAME], SUMMARY_TEXT_BLACK, ALIGN_LEFT);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_ITEM]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_ITEM_NAME]);
}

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
