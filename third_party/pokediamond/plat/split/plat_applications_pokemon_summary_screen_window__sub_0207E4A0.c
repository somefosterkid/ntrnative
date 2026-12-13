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
void DrawSkillsPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawConditionPageWindows(PokemonSummaryScreen *summaryScreen);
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

void DrawConditionPageWindows(PokemonSummaryScreen *summaryScreen)
{
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_CONDITION]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_SHEEN]);

    if (summaryScreen->data->mode != SUMMARY_MODE_FEED_POFFIN && summaryScreen->data->mode != SUMMARY_MODE_SHOW_CONDITION_CHANGE) {
        return;
    }

    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_FAVORITE_FOOD], 0);
    MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_FavoriteFood, summaryScreen->string);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_FAVORITE_FOOD], SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_LikesItSpicy + summaryScreen->monData.preferredFlavor, summaryScreen->string);
    Text_AddPrinterWithParamsAndColor(&summaryScreen->extraWindows[SUMMARY_WINDOW_FAVORITE_FOOD], FONT_SYSTEM, summaryScreen->string, 0, 16, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLACK, NULL);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_FAVORITE_FOOD]);

    if (summaryScreen->data->mode == SUMMARY_MODE_FEED_POFFIN) {
        Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_POFFIN_BUTTON_PROMPT], 0);
        MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_PoffinFeedOk, summaryScreen->string);
        PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_POFFIN_BUTTON_PROMPT], SUMMARY_TEXT_WHITE, ALIGN_LEFT);
        Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_POFFIN_BUTTON_PROMPT]);
        PokemonSummaryScreen_UpdateAButtonSprite(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_POFFIN_BUTTON_PROMPT]);
    }
}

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
