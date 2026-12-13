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

void PokemonSummaryScreen_PrintBattleMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move)
{
    Window_CopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_MOVE_CATEGORY]);
    Window_CopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_MOVE_POWER]);
    Window_CopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_MOVE_ACCURACY]);

    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_POWER], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_ACCURACY], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_DESCRIPTION], 0);

    u32 moveAttribute = MoveTable_LoadParam(move, MOVEATTRIBUTE_POWER);

    if (moveAttribute <= 1) {
        MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_ThreeDashes, summaryScreen->string);
    } else {
        SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_MovePowerTemplate, moveAttribute, 3, PADDING_MODE_SPACES);
    }

    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_POWER], SUMMARY_TEXT_BLACK, ALIGN_CENTER);

    moveAttribute = MoveTable_LoadParam(move, MOVEATTRIBUTE_ACCURACY);

    if (moveAttribute == 0) {
        MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_ThreeDashes, summaryScreen->string);
    } else {
        SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_MoveAccuracyTemplate, moveAttribute, 3, PADDING_MODE_SPACES);
    }

    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_ACCURACY], SUMMARY_TEXT_BLACK, ALIGN_CENTER);

    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x24b, HEAP_ID_POKEMON_SUMMARY_SCREEN);

    MessageLoader_GetString(msgLoader, move, summaryScreen->string);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_DESCRIPTION], SUMMARY_TEXT_BLACK, ALIGN_LEFT);
    MessageLoader_Free(msgLoader);

    Window_CopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_POWER]);
    Window_CopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_ACCURACY]);
    Window_CopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_BATTLE_MOVE_DESCRIPTION]);
}

void PokemonSummaryScreen_ClearBattleAttributeWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ShowMove5OrCancel(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_HideMoveCancelText(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SwapMoveNameAndPP(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintHMMovesCantBeForgotten(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintContestMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);

void PokemonSummaryScreen_ClearContestAttributeWindows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_PrintPoffinFeedMsg(PokemonSummaryScreen *summaryScreen, enum SummaryPoffinFeedMsg msg);
