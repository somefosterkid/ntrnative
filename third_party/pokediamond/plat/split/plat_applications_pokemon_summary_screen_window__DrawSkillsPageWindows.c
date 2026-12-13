#include "pch/global_pch.h"
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetNewString NewString_ReadMsgData
#define MessageLoader_GetString ReadMsgDataIntoString
#define MessageLoader_Init NewMsgDataFromNarc
#define PrintStringToWindow sub_0207D998
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetAbilityName BufferAbilityName
#define String_Free String_Delete
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_GetWidth GetWindowWidth
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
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

#define TEXT_BANK_ABILITY_DESCRIPTIONS_DP 554 // D/P msg bank NARC_msg_narc_0554_bin

void DrawSkillsPageWindows(PokemonSummaryScreen *summaryScreen)
{
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_SKILLS]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_HP]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_ATTACK]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_DEFENSE]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_SP_ATTACK]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_SP_DEFENSE]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_SPEED]);
    Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_ABILITY]);

    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_HP], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_ATTACK], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_DEFENSE], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_SP_ATTACK], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_SP_DEFENSE], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_SPEED], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_ABILITY], 0);
    Window_FillTilemap(&summaryScreen->extraWindows[SUMMARY_WINDOW_ABILITY_DESCRIPTION], 0);

    u32 hpWindowWidth = Window_GetWidth(&summaryScreen->extraWindows[SUMMARY_WINDOW_HP]) * 8;

    PrintCurrentAndMaxInfo(summaryScreen, 0, PokemonSummary_Text_Slash, PokemonSummary_Text_TemplateCurrentHp, PokemonSummary_Text_TemplateMaxHp, summaryScreen->monData.curHP, summaryScreen->monData.maxHP, 3, hpWindowWidth / 2, 0);
    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateAttack, summaryScreen->monData.attack, 3, PADDING_MODE_NONE);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_ATTACK], SUMMARY_TEXT_BLACK, ALIGN_RIGHT);
    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateDefense, summaryScreen->monData.defense, 3, PADDING_MODE_NONE);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_DEFENSE], SUMMARY_TEXT_BLACK, ALIGN_RIGHT);
    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateSpAttack, summaryScreen->monData.spAttack, 3, PADDING_MODE_NONE);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_SP_ATTACK], SUMMARY_TEXT_BLACK, ALIGN_RIGHT);
    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateSpDefense, summaryScreen->monData.spDefense, 3, PADDING_MODE_NONE);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_SP_DEFENSE], SUMMARY_TEXT_BLACK, ALIGN_RIGHT);
    SetAndFormatNumberBuf(summaryScreen, PokemonSummary_Text_TemplateSpeed, summaryScreen->monData.speed, 3, PADDING_MODE_NONE);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_SPEED], SUMMARY_TEXT_BLACK, ALIGN_RIGHT);

    StringTemplate_SetAbilityName(summaryScreen->strFormatter, 0, summaryScreen->monData.ability);
    String *buf = MessageLoader_GetNewString(summaryScreen->msgLoader, PokemonSummary_Text_TemplateAbility);
    StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->string, buf);
    String_Free(buf);

    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_ABILITY], SUMMARY_TEXT_BLACK, ALIGN_LEFT);
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_ABILITY_DESCRIPTIONS_DP, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    MessageLoader_GetString(msgLoader, summaryScreen->monData.ability, summaryScreen->string);
    MessageLoader_Free(msgLoader);
    PrintStringToWindow(summaryScreen, &summaryScreen->extraWindows[SUMMARY_WINDOW_ABILITY_DESCRIPTION], SUMMARY_TEXT_BLACK, ALIGN_LEFT);

    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_HP]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_ATTACK]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_DEFENSE]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_SP_ATTACK]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_SP_DEFENSE]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_SPEED]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_ABILITY]);
    Window_ScheduleCopyToVRAM(&summaryScreen->extraWindows[SUMMARY_WINDOW_ABILITY_DESCRIPTION]);
}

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
