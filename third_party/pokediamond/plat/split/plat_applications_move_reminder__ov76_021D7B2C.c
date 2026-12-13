#include "applications/move_reminder.h"

#include <nitro.h>
#include <string.h>

#include "constants/contests.h"
#include "constants/pokemon.h"
#include "generated/pokemon_types.h"

#include "applications/pokemon_summary_screen/main.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "move_reminder_data.h"
#include "move_table.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "type_icon.h"
#include "unk_0208C098.h"
#include "unk_02094EDC.h"
#include "vram_transfer.h"

#include "constdata/const_020F410C.h"
#include "res/text/bank/move_reminder.h"

enum {
    MOVE_REMINDER_WIN_LABEL_BATTLE_MOVES = 0,
    MOVE_REMINDER_WIN_LABEL_CONTEST_MOVES,
    MOVE_REMINDER_WIN_LABEL_CATEGORY,
    MOVE_REMINDER_WIN_LABEL_POWER,
    MOVE_REMINDER_WIN_LABEL_ACCURACY,
    MOVE_REMINDER_WIN_LABEL_PP,
    MOVE_REMINDER_WIN_LABEL_APPEAL_PTS,
    MOVE_REMINDER_WIN_MOVE_POWER,
    MOVE_REMINDER_WIN_MOVE_ACCURACY,
    MOVE_REMINDER_WIN_MOVE_PP,
    MOVE_REMINDER_WIN_MOVE_BATTLE_DESCRIPTION,
    MOVE_REMINDER_WIN_MOVE_CONTEST_DESCRIPTION,
    MOVE_REMINDER_WIN_MESSAGE_BOX,
    MOVE_REMINDER_WIN_MOVES_NAMES,
    MOVE_REMINDER_WIN_YES_NO_MENU,
    MAX_MOVE_REMINDER_WIN
};

enum {
    MOVE_REMINDER_SPRITE_SIDE_ARROW_LEFT = 0,
    MOVE_REMINDER_SPRITE_SIDE_ARROW_RIGHT,
    MOVE_REMINDER_SPRITE_SCROLL_ARROW_UP,
    MOVE_REMINDER_SPRITE_SCROLL_ARROW_DOWN,
    MOVE_REMINDER_SPRITE_MOVE_SELECTOR,
    MOVE_REMINDER_SPRITE_CATEGORY,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_0,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_1,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_2,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_3,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_4,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_5,
    MOVE_REMINDER_SPRITE_TYPE_MOVE_6,
    MAX_MOVE_REMINDER_SPRITE
};

typedef struct MoveReminderController {
    MoveReminderData *data;
    BgConfig *bgConfig;
    Window windows[MAX_MOVE_REMINDER_WIN];
    MessageLoader *messageLoader;
    StringTemplate *stringTemplate;
    String *string;
    ListMenu *listMenu;
    StringList *stringList;
    Menu *yesNoMenu;
    SpriteSystem *spriteSystem;
    SpriteManager *spriteManager;
    ManagedSprite *managedSprites[MAX_MOVE_REMINDER_SPRITE];
    PokemonSummary summary;
    ApplicationManager *appMan;
    int nextState;
    u8 numMoves;
    u8 textPrinterID;
    u8 yesNoCallback;
} MoveReminderController;

void MoveReminder_Setup(MoveReminderController *controller);
void MoveReminder_Free(MoveReminderController *controller);
void MoveReminder_VBlankCallback(void *data);
void MoveReminder_SetGXBanks(void);
void MoveReminder_InitBgs(BgConfig *bgConfig);
void MoveReminder_FreeBgs(BgConfig *bgConfig);
void MoveReminder_LoadBgResources(MoveReminderController *controller, NARC *narc);
void MoveReminder_InitWindows(MoveReminderController *controller);
void MoveReminder_FreeWindows(MoveReminderController *controller);
void MoveReminder_InitText(MoveReminderController *controller);
void MoveReminder_FreeText(MoveReminderController *controller);
int MoveReminder_State_Init(MoveReminderController *controller);
int MoveReminder_State_ProcessMainInput(MoveReminderController *controller);
int MoveReminder_State_PrintMessageBoxText(MoveReminderController *controller);
int MoveReminder_State_DrawYesNoMenu(MoveReminderController *controller);
int MoveReminder_State_ProcessYesNoInput(MoveReminderController *controller);
int MoveReminder_State_ReplaceOldMove(MoveReminderController *controller);
int MoveReminder_State_PlayFanfare(MoveReminderController *controller);
int MoveReminder_State_ConfirmSelection(MoveReminderController *controller);
int MoveReminder_State_FadeToExit(MoveReminderController *controller);
int MoveReminder_State_FadeToSummaryScreen(MoveReminderController *controller);
int MoveReminder_State_RunSummaryScreen(MoveReminderController *controller);
int MoveReminder_State_ProcessSummaryScreenInput(MoveReminderController *controller);
void MoveReminder_DrawText(MoveReminderController *controller, u32 windowID, u32 fontID, TextColor color, u32 align);
void MoveReminder_DrawMovesInfo(MoveReminderController *controller);
void MoveReminder_DrawLabelText(MoveReminderController *controller);
void MoveReminder_InitListMenu(MoveReminderController *controller);
void MoveReminder_FreeListMenu(MoveReminderController *controller);
void MoveReminder_ListMenuCursorCallback(ListMenu *menu, u32 move, u8 onInit);
void MoveReminder_ListMenuPrintCallback(ListMenu *menu, u32 move, u8 yOffset);
void MoveReminder_DrawBattleMovesText(MoveReminderController *controller, u32 move);
void MoveReminder_DrawContestMovesText(MoveReminderController *controller, u32 move);
void MoveReminder_DrawAppealPointHearts(MoveReminderController *controller, u16 move);
void MoveReminder_SetStringTemplate(MoveReminderController *controller, u32 str);
void MoveReminder_SetMessageBoxText(MoveReminderController *controller, u32 str);
BOOL MoveReminder_TextPrinterCallback(TextPrinterTemplate *printer, u16 param1);
u16 MoveReminder_GetSelectedMove(MoveReminderController *controller);
u16 MoveReminder_GetForgottenMove(MoveReminderController *controller);
u8 MoveReminder_GetEmptyMoveSlot(MoveReminderController *controller);
int MoveReminder_ShouldTeachMove_Yes(MoveReminderController *controller);
int MoveReminder_ShouldTeachMove_No(MoveReminderController *controller);
int MoveReminder_GiveUpTeachingMon_Yes(MoveReminderController *controller);
int MoveReminder_GiveUpTeachingMon_No(MoveReminderController *controller);
int MoveReminder_MoreThanFourMovesDelete_Yes(MoveReminderController *controller);
int MoveReminder_MoreThanFourMovesDelete_No(MoveReminderController *controller);
int MoveReminder_StopTryingToTeachMove_Yes(MoveReminderController *controller);
int MoveReminder_StopTryingToTeachMove_No(MoveReminderController *controller);
int MoveReminder_ForgetThisMove_Yes(MoveReminderController *controller);
int MoveReminder_ForgetThisMove_No(MoveReminderController *controller);
void MoveReminder_InitSprites(MoveReminderController *controller, NARC *narc);
void MoveReminder_FreeSpriteSystem(MoveReminderController *controller);
void MoveReminder_UpdateSpritesAnim(MoveReminderController *controller);
void MoveReminder_DrawTypeIcons(MoveReminderController *controller);
void MoveReminder_Scroll(MoveReminderController *controller, u16 prevListPos, u16 listPos);
void MoveReminder_DrawCategoryIcon(MoveReminderController *controller, u16 move);
void MoveReminder_DrawMoveSelector(MoveReminderController *controller, u8 cursorPos, u8 palette);
void MoveReminder_DrawSideArrows(MoveReminderController *controller, u8 draw);
void MoveReminder_DrawArrows(MoveReminderController *controller);
void MoveReminder_HideScrollArrows(MoveReminderController *controller);

extern const WindowTemplate sWindowTemplates[];

extern const ListMenuTemplate sListMenuTemplate;

enum {
    MOVE_REMINDER_STR_ASK_TEACH_WHICH_TO_MON = 0,
    MOVE_REMINDER_STR_ASK_SHOULD_TEACH_MOVE,
    MOVE_REMINDER_STR_ASK_GIVE_UP_TEACHING_MON,
    MOVE_REMINDER_STR_LEARNED_MOVE_NO_FANFARE,
    MOVE_REMINDER_STR_ASK_MORE_THAN_FOUR_MOVES,
    MOVE_REMINDER_STR_1_2_AND_POOF,
    MOVE_REMINDER_STR_LEARNED_MOVE_FANFARE,
    MOVE_REMINDER_STR_ASK_STOP_TRYING_TO_TEACH_MOVE,
    MOVE_REMINDER_STR_MON_DID_NOT_LEARN_MOVE,
    MOVE_REMINDER_STR_PAYMENT,
    MOVE_REMINDER_STR_ASK_FORGET_THIS_MOVE,
    MAX_MOVE_REMINDER_STR
};

extern const u32 sMessageEntryIDs[2][MAX_MOVE_REMINDER_STR];

enum {
    MOVE_REMINDER_YES_NO_SHOULD_TEACH_MOVE = 0,
    MOVE_REMINDER_YES_NO_GIVE_UP_TEACHING_MON,
    MOVE_REMINDER_YES_NO_MORE_THAN_FOUR_MOVES_DELETE,
    MOVE_REMINDER_YES_NO_STOP_TRYING_TO_TEACH_MOVE,
    MOVE_REMINDER_YES_NO_FORGET_THIS_MOVE,
};

static const struct {
    int (*yesCallback)(MoveReminderController *);
    int (*noCallback)(MoveReminderController *);
} sYesNoCallbacks[] = {
    { MoveReminder_ShouldTeachMove_Yes, MoveReminder_ShouldTeachMove_No },
    { MoveReminder_GiveUpTeachingMon_Yes, MoveReminder_GiveUpTeachingMon_No },
    { MoveReminder_MoreThanFourMovesDelete_Yes, MoveReminder_MoreThanFourMovesDelete_No },
    { MoveReminder_StopTryingToTeachMove_Yes, MoveReminder_StopTryingToTeachMove_No },
    { MoveReminder_ForgetThisMove_Yes, MoveReminder_ForgetThisMove_No },
};

extern const SpriteTemplate sSpriteTemplates[];

enum {
    ALIGN_LEFT = 0,
    ALIGN_RIGHT,
    ALIGN_CENTER,
};

enum {
    MOVE_REMINDER_STATE_INIT = 0,
    MOVE_REMINDER_STATE_PROCESS_MAIN_INPUT,
    MOVE_REMINDER_STATE_PRINT_MESSAGE_BOX_TEXT,
    MOVE_REMINDER_STATE_DRAW_YES_NO_MENU,
    MOVE_REMINDER_STATE_PROCESS_YES_NO_INPUT,
    MOVE_REMINDER_STATE_REPLACE_OLD_MOVE,
    MOVE_REMINDER_STATE_PLAY_FANFARE,
    MOVE_REMINDER_STATE_CONFIRM_SELECTION,
    MOVE_REMINDER_STATE_FADE_TO_EXIT,
    MOVE_REMINDER_STATE_EXIT,
    MOVE_REMINDER_STATE_FADE_TO_SUMMARY_SCREEN,
    MOVE_REMINDER_STATE_RUN_SUMMARY_SCREEN,
    MOVE_REMINDER_STATE_PROCESS_SUMMARY_SCREEN_INPUT,
};

BOOL MoveReminder_Init(ApplicationManager *appMan, int *state);

BOOL MoveReminder_Main(ApplicationManager *appMan, int *state);

BOOL MoveReminder_Exit(ApplicationManager *appMan, int *state);

void MoveReminder_Setup(MoveReminderController *controller);

void MoveReminder_Free(MoveReminderController *controller);

void MoveReminder_VBlankCallback(void *data);

void MoveReminder_SetGXBanks(void);

void MoveReminder_InitBgs(BgConfig *bgConfig);

void MoveReminder_FreeBgs(BgConfig *bgConfig);

void MoveReminder_LoadBgResources(MoveReminderController *controller, NARC *narc);

void MoveReminder_InitWindows(MoveReminderController *controller);

void MoveReminder_FreeWindows(MoveReminderController *controller);

void MoveReminder_InitText(MoveReminderController *controller);

void MoveReminder_FreeText(MoveReminderController *controller);

int MoveReminder_State_Init(MoveReminderController *controller);

int MoveReminder_State_ProcessMainInput(MoveReminderController *controller);

int MoveReminder_State_PrintMessageBoxText(MoveReminderController *controller);

int MoveReminder_State_DrawYesNoMenu(MoveReminderController *controller);

int MoveReminder_State_ProcessYesNoInput(MoveReminderController *controller);

int MoveReminder_State_ReplaceOldMove(MoveReminderController *controller)
{
    u32 value = MoveReminder_GetSelectedMove(controller);
    Pokemon_SetValue(controller->data->mon, MON_DATA_MOVE1 + controller->data->moveSlot, &value);

    value = 0;
    Pokemon_SetValue(controller->data->mon, MON_DATA_MOVE1_PP_UPS + controller->data->moveSlot, &value);

    value = MoveTable_CalcMaxPP(MoveReminder_GetSelectedMove(controller), 0);
    Pokemon_SetValue(controller->data->mon, MON_DATA_MOVE1_PP + controller->data->moveSlot, &value);

    controller->data->keepOldMove = FALSE;

    return MOVE_REMINDER_STATE_FADE_TO_EXIT;
}

int MoveReminder_State_PlayFanfare(MoveReminderController *controller)
{
    MoveReminder_SetMessageBoxText(controller, MOVE_REMINDER_STR_LEARNED_MOVE_FANFARE);
    controller->nextState = MOVE_REMINDER_STATE_REPLACE_OLD_MOVE;
    return MOVE_REMINDER_STATE_PRINT_MESSAGE_BOX_TEXT;
}

int MoveReminder_State_ConfirmSelection(MoveReminderController *controller)
{
    if (controller->data->moveSlot < LEARNED_MOVES_MAX) {
        MoveReminder_SetMessageBoxText(controller, MOVE_REMINDER_STR_ASK_FORGET_THIS_MOVE);
        controller->yesNoCallback = MOVE_REMINDER_YES_NO_FORGET_THIS_MOVE;
    } else {
        MoveReminder_SetMessageBoxText(controller, MOVE_REMINDER_STR_ASK_STOP_TRYING_TO_TEACH_MOVE);
        controller->yesNoCallback = MOVE_REMINDER_YES_NO_STOP_TRYING_TO_TEACH_MOVE;
    }

    controller->nextState = MOVE_REMINDER_STATE_DRAW_YES_NO_MENU;

    return MOVE_REMINDER_STATE_PRINT_MESSAGE_BOX_TEXT;
}

int MoveReminder_State_FadeToExit(MoveReminderController *controller)
{
    App_StartScreenFade(TRUE, HEAP_ID_MOVE_REMINDER);
    controller->nextState = MOVE_REMINDER_STATE_EXIT;
    return MOVE_REMINDER_STATE_INIT;
}

void MoveReminder_DrawMovesInfo(MoveReminderController *controller)
{
    u16 move = MoveReminder_GetSelectedMove(controller);

    if (controller->data->showingContest == 0) {
        Bg_ScheduleScroll(controller->bgConfig, BG_LAYER_MAIN_2, 0, 0);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_CONTEST_MOVES]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_APPEAL_PTS]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_CONTEST_DESCRIPTION]);
        Window_ScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_BATTLE_MOVES]);

        if (move != LEVEL_UP_MOVESET_TERMINATOR) {
            MoveReminder_DrawBattleMovesText(controller, move);
        } else {
            MoveReminder_DrawBattleMovesText(controller, MENU_CANCEL);
        }
    } else {
        Bg_ScheduleScroll(controller->bgConfig, BG_LAYER_MAIN_2, 0, 256);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_BATTLE_MOVES]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_CATEGORY]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_POWER]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_ACCURACY]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_PP]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_BATTLE_DESCRIPTION]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_POWER]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_ACCURACY]);
        Window_ClearAndScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_PP]);
        Window_ScheduleCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_CONTEST_MOVES]);

        if (move != LEVEL_UP_MOVESET_TERMINATOR) {
            MoveReminder_DrawContestMovesText(controller, move);
        } else {
            MoveReminder_DrawContestMovesText(controller, MENU_CANCEL);
        }

        ManagedSprite_SetDrawFlag(controller->managedSprites[MOVE_REMINDER_SPRITE_CATEGORY], FALSE);
    }

    MoveReminder_DrawTypeIcons(controller);
}

void MoveReminder_DrawText(MoveReminderController *controller, u32 windowID, u32 fontID, TextColor color, u32 align)
{
    u8 strWidth, winWidth;
    u8 xOffset;

    switch (align) {
    case ALIGN_LEFT:
        xOffset = 0;
        break;

    case ALIGN_RIGHT:
        strWidth = Font_CalcStringWidth(FONT_SYSTEM, controller->string, 0);
        winWidth = Window_GetWidth(&controller->windows[windowID]) * 8;
        xOffset = winWidth - strWidth;
        break;

    case ALIGN_CENTER:
        strWidth = Font_CalcStringWidth(FONT_SYSTEM, controller->string, 0);
        winWidth = Window_GetWidth(&controller->windows[windowID]) * 8;
        xOffset = (winWidth - strWidth) / 2;
        break;
    }

    Text_AddPrinterWithParamsAndColor(&controller->windows[windowID], fontID, controller->string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, color, NULL);
}

void MoveReminder_FormatNumber(MoveReminderController *controller, u32 entryID, u32 num, u8 maxDigits, u8 paddingMode)
{
    String *string = MessageLoader_GetNewString(controller->messageLoader, entryID);
    StringTemplate_SetNumber(controller->stringTemplate, 0, num, maxDigits, paddingMode, CHARSET_MODE_EN);
    StringTemplate_Format(controller->stringTemplate, controller->string, string);
    String_Free(string);
}

void MoveReminder_DrawLabelText(MoveReminderController *controller)
{
    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_BattleMoves, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_BATTLE_MOVES, FONT_SYSTEM, TEXT_COLOR(15, 14, 0), ALIGN_CENTER);

    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_ContestMoves, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_CONTEST_MOVES, FONT_SYSTEM, TEXT_COLOR(15, 14, 0), ALIGN_CENTER);

    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_Category, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_CATEGORY, FONT_SYSTEM, TEXT_COLOR(15, 14, 0), ALIGN_LEFT);

    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_Power, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_POWER, FONT_SYSTEM, TEXT_COLOR(15, 14, 0), ALIGN_LEFT);

    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_Accuracy, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_ACCURACY, FONT_SYSTEM, TEXT_COLOR(15, 14, 0), ALIGN_LEFT);

    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_Pp, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_PP, FONT_SYSTEM, TEXT_COLOR(1, 2, 0), ALIGN_LEFT);

    MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_AppealPts, controller->string);
    MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_LABEL_APPEAL_PTS, FONT_SYSTEM, TEXT_COLOR(15, 14, 0), ALIGN_CENTER);
}

u32 MoveReminder_GetNumMoves(MoveReminderController *controller)
{
    u32 i;

    for (i = 0; i < 256; i++) {
        if (controller->data->moves[i] == LEVEL_UP_MOVESET_TERMINATOR) {
            break;
        }
    }

    return i;
}

void MoveReminder_InitListMenu(MoveReminderController *controller);

void MoveReminder_FreeListMenu(MoveReminderController *controller);

void MoveReminder_ListMenuCursorCallback(ListMenu *menu, u32 move, u8 onInit);

void MoveReminder_ListMenuPrintCallback(ListMenu *menu, u32 index, u8 yOffset);

void MoveReminder_DrawBattleMovesText(MoveReminderController *controller, u32 move);

void MoveReminder_DrawContestMovesText(MoveReminderController *controller, u32 move);

void MoveReminder_DrawHeart(MoveReminderController *controller, u16 tile, u8 index);

void MoveReminder_DrawEmptyHearts(MoveReminderController *controller);

void MoveReminder_DrawAppealPointHearts(MoveReminderController *controller, u16 move);

void MoveReminder_SetStringTemplate(MoveReminderController *controller, u32 str);

u16 MoveReminder_GetSelectedMove(MoveReminderController *controller);

u16 MoveReminder_GetForgottenMove(MoveReminderController *controller);

void MoveReminder_SetMessageBoxText(MoveReminderController *controller, u32 str);

BOOL MoveReminder_TextPrinterCallback(TextPrinterTemplate *printer, u16 param1);

u8 MoveReminder_GetEmptyMoveSlot(MoveReminderController *controller);

int MoveReminder_ShouldTeachMove_Yes(MoveReminderController *controller);

int MoveReminder_ShouldTeachMove_No(MoveReminderController *controller);

int MoveReminder_GiveUpTeachingMon_Yes(MoveReminderController *controller);

int MoveReminder_GiveUpTeachingMon_No(MoveReminderController *controller);

int MoveReminder_MoreThanFourMovesDelete_Yes(MoveReminderController *controller);

int MoveReminder_MoreThanFourMovesDelete_No(MoveReminderController *controller);

int MoveReminder_StopTryingToTeachMove_Yes(MoveReminderController *controller);

int MoveReminder_StopTryingToTeachMove_No(MoveReminderController *controller);

int MoveReminder_ForgetThisMove_Yes(MoveReminderController *controller);

int MoveReminder_ForgetThisMove_No(MoveReminderController *controller);

void MoveReminder_InitSpriteSystem(MoveReminderController *controller);

void MoveReminder_FreeSpriteSystem(MoveReminderController *controller);

void MoveReminder_UpdateSpritesAnim(MoveReminderController *controller);

void MoveReminder_LoadSpriteResources(MoveReminderController *controller, NARC *narc);

void MoveReminder_DrawTypeIcon(MoveReminderController *controller, u16 move, u16 index);

void MoveReminder_DrawTypeIcons(MoveReminderController *controller);

void MoveReminder_Scroll(MoveReminderController *controller, u16 prevListPos, u16 listPos);

void MoveReminder_DrawCategoryIcon(MoveReminderController *controller, u16 move);

void MoveReminder_InitSprites(MoveReminderController *controller, NARC *narc);

void MoveReminder_DrawMoveSelector(MoveReminderController *controller, u8 cursorPos, u8 palette);

void MoveReminder_DrawSideArrows(MoveReminderController *controller, u8 draw);

void MoveReminder_DrawArrows(MoveReminderController *controller);

void MoveReminder_HideScrollArrows(MoveReminderController *controller);

int MoveReminder_State_FadeToSummaryScreen(MoveReminderController *controller);

int MoveReminder_State_RunSummaryScreen(MoveReminderController *controller);

int MoveReminder_State_ProcessSummaryScreenInput(MoveReminderController *controller);
