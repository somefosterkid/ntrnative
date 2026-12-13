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
static void PrintMoveNameAndPP(PokemonSummaryScreen *summaryScreen, u32 moveIndex);
void DrawInfoPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawMemoPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawSkillsPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawConditionPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawBattleMovesPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawContestMovesPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawRibbonsPageWindows(PokemonSummaryScreen *summaryScreen);
void DrawExitPageWindows(PokemonSummaryScreen *summaryScreen);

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

BOOL DoesMonOTMatchPlayer(PokemonSummaryScreen *summaryScreen)
{
    if (summaryScreen->monData.OTID == summaryScreen->data->OTID
        && summaryScreen->monData.OTGender == summaryScreen->data->OTGender
        && String_Compare(summaryScreen->monData.OTName, summaryScreen->playerName) == 0) {
        return TRUE;
    }

    return FALSE;
}

void PrintStringToWindow(PokemonSummaryScreen *summaryScreen, Window *window, TextColor color, enum SummaryTextAlignment alignment)
{
    u8 strWidth, windowWidth, xOffset;

    switch (alignment) {
    case ALIGN_LEFT:
        xOffset = 0;
        break;
    case ALIGN_RIGHT:
        strWidth = Font_CalcStringWidth(FONT_SYSTEM, summaryScreen->string, 0);
        windowWidth = Window_GetWidth(window) * 8;
        xOffset = windowWidth - strWidth;
        break;
    case ALIGN_CENTER:
        strWidth = Font_CalcStringWidth(FONT_SYSTEM, summaryScreen->string, 0);
        windowWidth = Window_GetWidth(window) * 8;
        xOffset = (windowWidth - strWidth) / 2;
        break;
    }

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, summaryScreen->string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, color, NULL);
}

void PrintTextToStaticWindow(PokemonSummaryScreen *summaryScreen, enum SummaryStaticWindow windowIndex, u32 entryID, TextColor color, enum SummaryTextAlignment alignment)
{
    MessageLoader_GetString(summaryScreen->msgLoader, entryID, summaryScreen->string);
    PrintStringToWindow(summaryScreen, &summaryScreen->staticWindows[windowIndex], color, alignment);
}

void SetAndFormatNumberBuf(PokemonSummaryScreen *summaryScreen, u32 entryID, u32 number, u8 digits, u8 paddingMode)
{
    String *buf = MessageLoader_GetNewString(summaryScreen->msgLoader, entryID);
    StringTemplate_SetNumber(summaryScreen->strFormatter, 0, number, digits, paddingMode, CHARSET_MODE_EN);
    StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->string, buf);
    String_Free(buf);
}

void PrintCurrentAndMaxInfo(PokemonSummaryScreen *summaryScreen, u32 moveIndex, u32 slashEntryID, u32 curEntryID, u32 maxEntryID, u16 curValue, u16 maxValue, u8 digits, u8 xOffset, u8 yOffset)
{
    Window *window = &summaryScreen->extraWindows[moveIndex];

    MessageLoader_GetString(summaryScreen->msgLoader, slashEntryID, summaryScreen->string);
    u32 strWidth = Font_CalcStringWidth(FONT_SYSTEM, summaryScreen->string, 0);
    u16 curXOffset = xOffset - strWidth / 2;
    u16 maxXOffset = curXOffset + strWidth;

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, summaryScreen->string, curXOffset, yOffset, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLACK, NULL);
    SetAndFormatNumberBuf(summaryScreen, curEntryID, curValue, digits, PADDING_MODE_NONE);

    strWidth = Font_CalcStringWidth(FONT_SYSTEM, summaryScreen->string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, summaryScreen->string, curXOffset - strWidth, yOffset, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLACK, NULL);
    SetAndFormatNumberBuf(summaryScreen, maxEntryID, maxValue, digits, PADDING_MODE_NONE);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, summaryScreen->string, maxXOffset, yOffset, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLACK, NULL);
}

void PrintStaticWindows(PokemonSummaryScreen *summaryScreen)
{
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_INFO, PokemonSummary_Text_PageTitleInfo, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_MEMO, PokemonSummary_Text_PageTitleMemo, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_SKILLS, PokemonSummary_Text_PageTitleSkills, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_CONDITION, PokemonSummary_Text_PageTitleCondition, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_BATTLE_MOVES, PokemonSummary_Text_PageTitleBattleMoves, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_CONTEST_MOVES, PokemonSummary_Text_PageTitleContestMoves, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_ITEM, PokemonSummary_Text_LabelItem, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_DEX_NUM, PokemonSummary_Text_LabelDexNum, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_SPECIES_NAME, PokemonSummary_Text_LabelSpeciesName, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_TYPE, PokemonSummary_Text_LabelType, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_OT_NAME, PokemonSummary_Text_LabelOTName, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_OT_ID, PokemonSummary_Text_LabelOtId, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_EXP, PokemonSummary_Text_LabelExp, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_EXP_NEXT_LV, PokemonSummary_Text_LabelExpNextLv, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_HP, PokemonSummary_Text_LabelHp, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_ATTACK, PokemonSummary_Text_LabelAttack, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_DEFENSE, PokemonSummary_Text_LabelDefense, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_SP_ATTACK, PokemonSummary_Text_LabelSpAttack, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_SP_DEFENSE, PokemonSummary_Text_LabelSpDefense, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_SPEED, PokemonSummary_Text_LabelSpeed, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_ABILITY, PokemonSummary_Text_LabelAbility, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_SHEEN, PokemonSummary_Text_LabelSheen, SUMMARY_TEXT_WHITE, ALIGN_LEFT);

    MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_MoveCancel, summaryScreen->string);
    Text_AddPrinterWithParamsAndColor(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_MOVE_CANCEL], FONT_SYSTEM, summaryScreen->string, 0, 2, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_WHITE, NULL);

    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_MOVE_CATEGORY, PokemonSummary_Text_LabelMoveCategory, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_MOVE_POWER, PokemonSummary_Text_LabelMovePower, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_MOVE_ACCURACY, PokemonSummary_Text_LabelMoveAccuracy, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_CLOSE_WINDOW, PokemonSummary_Text_CloseWindow, SUMMARY_TEXT_WHITE, ALIGN_CENTER);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_APPEAL_POINTS, PokemonSummary_Text_LabelAppealPoints, SUMMARY_TEXT_BLACK, ALIGN_CENTER);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_RIBBON_COUNT, PokemonSummary_Text_LabelRibbonCount, SUMMARY_TEXT_BLACK, ALIGN_LEFT);
    PrintTextToStaticWindow(summaryScreen, SUMMARY_WINDOW_LABEL_RIBBONS, PokemonSummary_Text_PageTitleRibbons, SUMMARY_TEXT_WHITE, ALIGN_LEFT);
}

void PokemonSummaryScreen_DrawExtraWindows(PokemonSummaryScreen *summaryScreen)
{
    Bg_FillTilemapRect(summaryScreen->bgConfig, BG_LAYER_MAIN_1, 0, 0, 0, 32, 2, 16);
    Bg_FillTilemapRect(summaryScreen->bgConfig, BG_LAYER_MAIN_1, 0, 14, 2, 18, 22, 16);

    switch (summaryScreen->page) {
    case SUMMARY_PAGE_INFO:
        DrawInfoPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_MEMO:
        DrawMemoPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_SKILLS:
        DrawSkillsPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_CONDITION:
        DrawConditionPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_BATTLE_MOVES:
        DrawBattleMovesPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_CONTEST_MOVES:
        DrawContestMovesPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_RIBBONS:
        DrawRibbonsPageWindows(summaryScreen);
        break;
    case SUMMARY_PAGE_EXIT:
        DrawExitPageWindows(summaryScreen);
        break;
    }
}

void DrawInfoPageWindows(PokemonSummaryScreen *summaryScreen)
{
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_INFO]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_DEX_NUM]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_SPECIES_NAME]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_TYPE]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_OT_NAME]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_OT_ID]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_EXP]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_EXP_NEXT_LV]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_DUMMY_14]);

    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_DEX_NUM], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_SPECIES_NAME], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_OT_NAME], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_OT_ID], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_EXP], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_EXP_NEXT_LV], 0);

    u32 dexNum = GetDexNumber(summaryScreen->data->dexMode, summaryScreen->monData.species);

    if (dexNum != 0) {
        SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_DexNumberTemplate, dexNum, 3, PADDING_MODE_ZEROES);
    } else {
        MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_ThreeQuestionMarks, summaryScreen->string);
    }

    if (summaryScreen->monData.isShiny == FALSE) {
        PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_DEX_NUM], SUMMARY_TEXT_BLACK, ALIGN_CENTER);
    } else {
        PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_DEX_NUM], SUMMARY_TEXT_RED, ALIGN_CENTER);
    }

    u32 speciesWidth = Font_CalcStringWidth(FONT_SYSTEM, summaryScreen->monData.speciesName, 0);
    u32 speciesX = (summaryScreen->extraWindows[SUMMARY_WINDOW_SPECIES_NAME].width * 8 - speciesWidth) / 2;

    Text_AddPrinterWithParamsAndColor(&summaryScreen->extraWindows[SUMMARY_WINDOW_SPECIES_NAME], FONT_SYSTEM, summaryScreen->monData.speciesName, speciesX, 0, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLACK, NULL);

    u32 OTNameWidth = Font_CalcStringWidth(FONT_SYSTEM, summaryScreen->monData.OTName, 0);
    u32 OTNameX = (summaryScreen->extraWindows[SUMMARY_WINDOW_OT_NAME].width * 8 - OTNameWidth) / 2;

    if (summaryScreen->monData.OTGender == GENDER_MALE) {
        Text_AddPrinterWithParamsAndColor(&summaryScreen->extraWindows[SUMMARY_WINDOW_OT_NAME], FONT_SYSTEM, summaryScreen->monData.OTName, OTNameX, 0, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_BLUE, NULL);
    } else {
        Text_AddPrinterWithParamsAndColor(&summaryScreen->extraWindows[SUMMARY_WINDOW_OT_NAME], FONT_SYSTEM, summaryScreen->monData.OTName, OTNameX, 0, TEXT_SPEED_NO_TRANSFER, SUMMARY_TEXT_RED, NULL);
    }

    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateOtId, summaryScreen->monData.OTID & 0xFFFF, 5, PADDING_MODE_ZEROES);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_OT_ID], SUMMARY_TEXT_BLACK, ALIGN_CENTER);

    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateExp, summaryScreen->monData.curExp, 7, PADDING_MODE_SPACES);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_EXP], SUMMARY_TEXT_BLACK, ALIGN_CENTER);

    if (summaryScreen->monData.level < MAX_POKEMON_LEVEL) {
        SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateExpNextLv, summaryScreen->monData.nextLevelExp - summaryScreen->monData.curExp, 7, PADDING_MODE_SPACES);
    } else {
        SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateExpNextLv, 0, 7, PADDING_MODE_SPACES);
    }

    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_EXP_NEXT_LV], SUMMARY_TEXT_BLACK, ALIGN_CENTER);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_DEX_NUM]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_SPECIES_NAME]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_OT_NAME]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_OT_ID]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_EXP]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_EXP_NEXT_LV]);
}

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
