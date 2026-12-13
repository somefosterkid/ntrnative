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

static void MoveReminder_Setup(MoveReminderController *controller);
static void MoveReminder_Free(MoveReminderController *controller);
static void MoveReminder_VBlankCallback(void *data);
static void MoveReminder_SetGXBanks(void);
static void MoveReminder_InitBgs(BgConfig *bgConfig);
static void MoveReminder_FreeBgs(BgConfig *bgConfig);
static void MoveReminder_LoadBgResources(MoveReminderController *controller, NARC *narc);
static void MoveReminder_InitWindows(MoveReminderController *controller);
static void MoveReminder_FreeWindows(MoveReminderController *controller);
static void MoveReminder_InitText(MoveReminderController *controller);
static void MoveReminder_FreeText(MoveReminderController *controller);
static int MoveReminder_State_Init(MoveReminderController *controller);
static int MoveReminder_State_ProcessMainInput(MoveReminderController *controller);
static int MoveReminder_State_PrintMessageBoxText(MoveReminderController *controller);
static int MoveReminder_State_DrawYesNoMenu(MoveReminderController *controller);
static int MoveReminder_State_ProcessYesNoInput(MoveReminderController *controller);
static int MoveReminder_State_ReplaceOldMove(MoveReminderController *controller);
static int MoveReminder_State_PlayFanfare(MoveReminderController *controller);
static int MoveReminder_State_ConfirmSelection(MoveReminderController *controller);
static int MoveReminder_State_FadeToExit(MoveReminderController *controller);
static int MoveReminder_State_FadeToSummaryScreen(MoveReminderController *controller);
static int MoveReminder_State_RunSummaryScreen(MoveReminderController *controller);
static int MoveReminder_State_ProcessSummaryScreenInput(MoveReminderController *controller);
void MoveReminder_DrawText(MoveReminderController *controller, u32 windowID, u32 fontID, TextColor color, u32 align);
static void MoveReminder_DrawMovesInfo(MoveReminderController *controller);
static void MoveReminder_DrawLabelText(MoveReminderController *controller);
static void MoveReminder_InitListMenu(MoveReminderController *controller);
static void MoveReminder_FreeListMenu(MoveReminderController *controller);
static void MoveReminder_ListMenuCursorCallback(ListMenu *menu, u32 move, u8 onInit);
static void MoveReminder_ListMenuPrintCallback(ListMenu *menu, u32 move, u8 yOffset);
void MoveReminder_DrawBattleMovesText(MoveReminderController *controller, u32 move);
void MoveReminder_DrawContestMovesText(MoveReminderController *controller, u32 move);
void MoveReminder_DrawAppealPointHearts(MoveReminderController *controller, u16 move);
static void MoveReminder_SetStringTemplate(MoveReminderController *controller, u32 str);
static void MoveReminder_SetMessageBoxText(MoveReminderController *controller, u32 str);
static BOOL MoveReminder_TextPrinterCallback(TextPrinterTemplate *printer, u16 param1);
static u16 MoveReminder_GetSelectedMove(MoveReminderController *controller);
static u16 MoveReminder_GetForgottenMove(MoveReminderController *controller);
static u8 MoveReminder_GetEmptyMoveSlot(MoveReminderController *controller);
static int MoveReminder_ShouldTeachMove_Yes(MoveReminderController *controller);
static int MoveReminder_ShouldTeachMove_No(MoveReminderController *controller);
static int MoveReminder_GiveUpTeachingMon_Yes(MoveReminderController *controller);
static int MoveReminder_GiveUpTeachingMon_No(MoveReminderController *controller);
static int MoveReminder_MoreThanFourMovesDelete_Yes(MoveReminderController *controller);
static int MoveReminder_MoreThanFourMovesDelete_No(MoveReminderController *controller);
static int MoveReminder_StopTryingToTeachMove_Yes(MoveReminderController *controller);
static int MoveReminder_StopTryingToTeachMove_No(MoveReminderController *controller);
static int MoveReminder_ForgetThisMove_Yes(MoveReminderController *controller);
static int MoveReminder_ForgetThisMove_No(MoveReminderController *controller);
static void MoveReminder_InitSprites(MoveReminderController *controller, NARC *narc);
static void MoveReminder_FreeSpriteSystem(MoveReminderController *controller);
static void MoveReminder_UpdateSpritesAnim(MoveReminderController *controller);
static void MoveReminder_DrawTypeIcons(MoveReminderController *controller);
static void MoveReminder_Scroll(MoveReminderController *controller, u16 prevListPos, u16 listPos);
void MoveReminder_DrawCategoryIcon(MoveReminderController *controller, u16 move);
static void MoveReminder_DrawMoveSelector(MoveReminderController *controller, u8 cursorPos, u8 palette);
static void MoveReminder_DrawSideArrows(MoveReminderController *controller, u8 draw);
static void MoveReminder_DrawArrows(MoveReminderController *controller);
static void MoveReminder_HideScrollArrows(MoveReminderController *controller);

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

int MoveReminder_State_ReplaceOldMove(MoveReminderController *controller);

int MoveReminder_State_PlayFanfare(MoveReminderController *controller);

int MoveReminder_State_ConfirmSelection(MoveReminderController *controller);

int MoveReminder_State_FadeToExit(MoveReminderController *controller);

void MoveReminder_DrawMovesInfo(MoveReminderController *controller);

void MoveReminder_DrawText(MoveReminderController *controller, u32 windowID, u32 fontID, TextColor color, u32 align);

void MoveReminder_FormatNumber(MoveReminderController *controller, u32 entryID, u32 num, u8 maxDigits, u8 paddingMode);

void MoveReminder_DrawLabelText(MoveReminderController *controller);

u32 MoveReminder_GetNumMoves(MoveReminderController *controller);

void MoveReminder_InitListMenu(MoveReminderController *controller);

void MoveReminder_FreeListMenu(MoveReminderController *controller);

void MoveReminder_ListMenuCursorCallback(ListMenu *menu, u32 move, u8 onInit);

void MoveReminder_ListMenuPrintCallback(ListMenu *menu, u32 index, u8 yOffset);

void MoveReminder_DrawBattleMovesText(MoveReminderController *controller, u32 move)
{
    Window_FillTilemap(&controller->windows[MOVE_REMINDER_WIN_MOVE_BATTLE_DESCRIPTION], 0);
    Window_FillTilemap(&controller->windows[MOVE_REMINDER_WIN_MOVE_POWER], 0);
    Window_FillTilemap(&controller->windows[MOVE_REMINDER_WIN_MOVE_ACCURACY], 0);
    Window_FillTilemap(&controller->windows[MOVE_REMINDER_WIN_MOVE_PP], 0);
    ManagedSprite_SetDrawFlag(controller->managedSprites[MOVE_REMINDER_SPRITE_CATEGORY], FALSE);

    if (move != MENU_CANCEL) {
        u32 power = MoveTable_LoadParam(move, MOVEATTRIBUTE_POWER);
        if (power <= 1) {
            MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_Dashes, controller->string);
        } else {
            MoveReminder_FormatNumber(controller, MoveReminder_Text_PowerValue, power, 3, PADDING_MODE_SPACES);
        }
        MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_MOVE_POWER, FONT_SYSTEM, TEXT_COLOR(1, 2, 0), ALIGN_CENTER);

        u32 accuracy = MoveTable_LoadParam(move, MOVEATTRIBUTE_ACCURACY);
        if (accuracy == 0) {
            MessageLoader_GetString(controller->messageLoader, MoveReminder_Text_Dashes, controller->string);
        } else {
            MoveReminder_FormatNumber(controller, MoveReminder_Text_AccuracyValue, accuracy, 3, PADDING_MODE_SPACES);
        }
        MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_MOVE_ACCURACY, FONT_SYSTEM, TEXT_COLOR(1, 2, 0), ALIGN_CENTER);

        u32 pp = MoveTable_CalcMaxPP(move, 0);
        MoveReminder_FormatNumber(controller, MoveReminder_Text_PpValue, pp, 2, PADDING_MODE_NONE);
        MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_MOVE_PP, FONT_SYSTEM, TEXT_COLOR(1, 2, 0), ALIGN_CENTER);

        MessageLoader *moveDescLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x24b, HEAP_ID_MOVE_REMINDER);
        MessageLoader_GetString(moveDescLoader, move, controller->string);
        MoveReminder_DrawText(controller, MOVE_REMINDER_WIN_MOVE_BATTLE_DESCRIPTION, FONT_SYSTEM, TEXT_COLOR(1, 2, 0), ALIGN_LEFT);

        MessageLoader_Free(moveDescLoader);
        MoveReminder_DrawCategoryIcon(controller, move);
        ManagedSprite_SetDrawFlag(controller->managedSprites[MOVE_REMINDER_SPRITE_CATEGORY], TRUE);
        Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_CATEGORY]);
        Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_POWER]);
        Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_ACCURACY]);
        Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_PP]);
    } else {
        Window_ClearAndCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_CATEGORY]);
        Window_ClearAndCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_POWER]);
        Window_ClearAndCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_ACCURACY]);
        Window_ClearAndCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_PP]);
    }

    Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_BATTLE_DESCRIPTION]);
    Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_POWER]);
    Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_ACCURACY]);
    Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_PP]);
}

void MoveReminder_DrawContestMovesText(MoveReminderController *controller, u32 move)
{
    Window_FillTilemap(&controller->windows[MOVE_REMINDER_WIN_MOVE_CONTEST_DESCRIPTION], 0);

    if (move != MENU_CANCEL) {
        u32 entryID = sub_0208315C(MoveTable_LoadParam(move, MOVEATTRIBUTE_CONTEST_EFFECT));
        MessageLoader *moveDescLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0xc5, HEAP_ID_MOVE_REMINDER);

        MessageLoader_GetString(moveDescLoader, entryID, controller->string);
        Text_AddPrinterWithParamsAndColor(&controller->windows[MOVE_REMINDER_WIN_MOVE_CONTEST_DESCRIPTION], FONT_SYSTEM, controller->string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
        MessageLoader_Free(moveDescLoader);
        MoveReminder_DrawAppealPointHearts(controller, (u16)move);
        Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_APPEAL_PTS]);
    } else {
        MoveReminder_DrawAppealPointHearts(controller, LEVEL_UP_MOVESET_TERMINATOR);
        Window_ClearAndCopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_LABEL_APPEAL_PTS]);
    }

    Window_CopyToVRAM(&controller->windows[MOVE_REMINDER_WIN_MOVE_CONTEST_DESCRIPTION]);
}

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
