#include "applications/pokemon_summary_screen/main.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle/condition.h"
#include "constants/contests.h"
#include "constants/flavor.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/species.h"

#include "applications/poffin_case/main.h"
#include "applications/pokemon_summary_screen/3d_anim.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/sprites.h"
#include "applications/pokemon_summary_screen/subscreen.h"
#include "applications/pokemon_summary_screen/window.h"

#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "ribbon.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_chatot.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "system_flags.h"
#include "touch_pad.h"
#include "trainer_info.h"
#include "unk_0208C098.h"
#include "unk_02094EDC.h"
#include "vars_flags.h"
#include "vram_transfer.h"

#include "constdata/const_020F410C.h"
#include "res/graphics/pokemon_summary_screen/pl_pst_gra.naix"
#include "res/text/bank/pokemon_summary_screen.h"

enum SummaryState {
    SUMMARY_STATE_TRANSITION_IN = 0,
    SUMMARY_STATE_WAIT_TRANSITION,
    SUMMARY_STATE_HANDLE_INPUT,
    SUMMARY_STATE_SETUP_BATTLE_MOVE_INFO,
    SUMMARY_STATE_HIDE_BATTLE_MOVE_INFO,
    SUMMARY_STATE_SETUP_CONTEST_MOVE_INFO,
    SUMMARY_STATE_HIDE_CONTEST_MOVE_INFO,
    SUMMARY_STATE_MOVE_DETAILS,
    SUMMARY_STATE_MOVE_SWAP,
    SUMMARY_STATE_SELECT_MOVE,
    SUMMARY_STATE_WAIT_HM_MSG_INPUT,
    SUMMARY_STATE_SETUP_RIBBON_INFO,
    SUMMARY_STATE_HIDE_RIBBON_INFO,
    SUMMARY_STATE_RIBBON_SELECT,
    SUMMARY_STATE_SUBSCREEN_INPUT,
    SUMMARY_STATE_SETUP_POFFIN_FEED,
    SUMMARY_STATE_PRINT_CONTEST_STAT_MSGS,
    SUMMARY_STATE_WAIT_FINISH_POFFIN_FEED,
    SUMMARY_STATE_TRANSITION_OUT,
    SUMMARY_STATE_WAIT_EXIT,
};

enum SummaryPageState {
    PAGE_STATE_INITIAL = 0,
    PAGE_STATE_SCROLLING,
    PAGE_STATE_SCROLL_FINISHED,
};

#define SUMMARY_STRING_LEN 128

// also used by pageState, specifically for the condition page
#define STAT_INCREASE_NONE 0
#define COOL_INCREASED     (1 << 0)
#define BEAUTY_INCREASED   (1 << 1)
#define CUTE_INCREASED     (1 << 2)
#define SMART_INCREASED    (1 << 3)
#define TOUGH_INCREASED    (1 << 4)

#define HEAP_ALLOCATION_SIZE 0x40000

#define SUMMARY_MOVE_NONE -1

#define EMPTY_HEART_BASE_TILE  0x12E
#define FILLED_HEART_BASE_TILE 0x12C
#define APPEAL_HEARTS_Y        47

#define HEALTHBAR_BASE_X           24
#define HEALTHBAR_Y                6
#define GREEN_HEALTHBAR_BASE_TILE  0xC0
#define YELLOW_HEALTHBAR_BASE_TILE 0xE0
#define RED_HEALTHBAR_BASE_TILE    0x100
#define HEALTHBAR_TILES_MAX        6
#define PALETTE_SLOT_10_MASK       0xA000

#define EXPBAR_BASE_X    23
#define EXPBAR_Y         23
#define EXPBAR_BASE_TILE 0xAC
#define EXPBAR_TILES_MAX 7

#define MOVE_INFO_SCROLL_INCREMENT 64

#define RIBBON_INFO_SCROLL_INCREMENT 16

int PokemonSummaryScreen_Init(ApplicationManager *appMan, int *state);
int PokemonSummaryScreen_Main(ApplicationManager *appMan, int *state);
int PokemonSummaryScreen_Exit(ApplicationManager *appMan, int *state);
int WaitSummaryScreenTransition(PokemonSummaryScreen *summaryScreen);
int HandleInput_Main(PokemonSummaryScreen *summaryScreen);
int WaitSetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
int WaitHideBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
int WaitSetupContestMoveInfo(PokemonSummaryScreen *summaryScreen);
int WaitHideContestMoveInfo(PokemonSummaryScreen *summaryScreen);
int HandleInput_MoveDetails(PokemonSummaryScreen *summaryScreen);
int HandleInput_MoveSwap(PokemonSummaryScreen *summaryScreen);
int HandleInput_SelectMove(PokemonSummaryScreen *summaryScreen);
int WaitForHMMsgInput(PokemonSummaryScreen *summaryScreen);
int WaitSetupRibbonInfo(PokemonSummaryScreen *summaryScreen);
int WaitHideRibbonInfo(PokemonSummaryScreen *summaryScreen);
int HandleInput_RibbonSelect(PokemonSummaryScreen *summaryScreen);
int HandleInput_Subscreen(PokemonSummaryScreen *summaryScreen);
int SetupPoffinFeedConditionPage(PokemonSummaryScreen *summaryScreen);
int PrintContestStatChangeMsgs(PokemonSummaryScreen *summaryScreen);
int WaitForPoffinFeedMsgInput(PokemonSummaryScreen *dummy);
u8 SummaryScreenTransitionOut(PokemonSummaryScreen *dummy);
u8 ScreenTransitionIsDone(PokemonSummaryScreen *dummy);
void SetVRAMBanks(void);
void SetupBgs(BgConfig *bgConfig);
void TeardownBgs(BgConfig *bgConfig);
void LoadBgGraphics(PokemonSummaryScreen *summaryScreen, NARC *narc);
void SetAlphaBlending(void);
void PokemonSummaryScreenVBlank(void *data);
void InitializeStringsAndCopyOTName(PokemonSummaryScreen *summaryScreen);
void FreeStrings(PokemonSummaryScreen *summaryScreen);
void SetMonData(PokemonSummaryScreen *summaryScreen);
void SetMonDataFromBoxMon(PokemonSummaryScreen *summaryScreen, BoxPokemon *boxMon, PokemonSummaryMonData *monData);
void SetMonDataFromMon(PokemonSummaryScreen *summaryScreen, Pokemon *mon, PokemonSummaryMonData *monData);
void SetupInitialPageGfx(PokemonSummaryScreen *summaryScreen);
void PlayMonCry(PokemonSummaryScreen *summaryScreen);
void SetupPageFromSubscreenButton(PokemonSummaryScreen *summaryScreen, u8 page);
void ChangePage(PokemonSummaryScreen *summaryScreen, s8 delta);
u8 CheckSubscreenPressAndSetButton(PokemonSummaryScreen *summaryScreen);
void TryHideContestPages(PokemonSummaryScreen *summaryScreen);
void LoadCurrentPageTilemap(PokemonSummaryScreen *summaryScreen);
void DrawHealthBar(PokemonSummaryScreen *summaryScreen);
void DrawExperienceProgressBar(PokemonSummaryScreen *summaryScreen);
void ChangeSummaryMon(PokemonSummaryScreen *summaryScreen, s8 delta);
s8 TryAdvanceSummaryMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
s8 TryAdvanceMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
s8 TryAdvancePartyMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
s8 TryAdvanceBoxMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
u8 SetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
u8 HideBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
u8 TryChangeSelectedMove(PokemonSummaryScreen *summaryScreen, s8 delta);
void UpdateMoveAttributes(PokemonSummaryScreen *summaryScreen);
void SwapSelectedMoves(PokemonSummaryScreen *summaryScreen);
void SetupMoveInfoNoTransition(PokemonSummaryScreen *summaryScreen);
void UpdateBattleMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);
void UpdateContestMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);
void ClearMoveInfoWindows(PokemonSummaryScreen *summaryScreen);
void SetupMoveInfoFromSubscreenButton(PokemonSummaryScreen *summaryScreen);
u8 SetupContestMoveInfo(PokemonSummaryScreen *summaryScreen);
u8 HideContestMoveInfo(PokemonSummaryScreen *summaryScreen);
void UpdateAppealHearts(PokemonSummaryScreen *summaryScreen, u32 move);
void DrawEmptyHearts(PokemonSummaryScreen *summaryScreen);
u8 SetupRibbonInfo(PokemonSummaryScreen *summaryScreen);
u8 HideRibbonInfo(PokemonSummaryScreen *summaryScreen);
void ChangeSelectedRibbon(PokemonSummaryScreen *summaryScreen, s8 delta);
int TryFeedPoffin(PokemonSummaryScreen *summaryScreen);

extern const ApplicationManagerTemplate gPokemonSummaryScreenApp;

BOOL PokemonSummaryScreen_ShowContestData(SaveData *saveData);

int PokemonSummaryScreen_Init(ApplicationManager *appMan, int *state);

int PokemonSummaryScreen_Main(ApplicationManager *appMan, int *state);

int PokemonSummaryScreen_Exit(ApplicationManager *appMan, int *state);

void PokemonSummaryScreenVBlank(void *data);

void SetVRAMBanks(void);

void SetupBgs(BgConfig *bgConfig);

void TeardownBgs(BgConfig *bgConfig);

void LoadBgGraphics(PokemonSummaryScreen *summaryScreen, NARC *narc);

void SetAlphaBlending(void);

void InitializeStringsAndCopyOTName(PokemonSummaryScreen *summaryScreen);

void FreeStrings(PokemonSummaryScreen *summaryScreen);

int WaitSummaryScreenTransition(PokemonSummaryScreen *summaryScreen);

int HandleInput_Main(PokemonSummaryScreen *summaryScreen);

int WaitSetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen);

int WaitHideBattleMoveInfo(PokemonSummaryScreen *summaryScreen);

int WaitSetupContestMoveInfo(PokemonSummaryScreen *summaryScreen);

int WaitHideContestMoveInfo(PokemonSummaryScreen *summaryScreen);

int HandleInput_MoveDetails(PokemonSummaryScreen *summaryScreen);

int HandleInput_MoveSwap(PokemonSummaryScreen *summaryScreen);

int HandleInput_SelectMove(PokemonSummaryScreen *summaryScreen);

int WaitForHMMsgInput(PokemonSummaryScreen *summaryScreen);

int WaitSetupRibbonInfo(PokemonSummaryScreen *summaryScreen);

int WaitHideRibbonInfo(PokemonSummaryScreen *summaryScreen);

int HandleInput_RibbonSelect(PokemonSummaryScreen *summaryScreen);

int HandleInput_Subscreen(PokemonSummaryScreen *summaryScreen);

int SetupPoffinFeedConditionPage(PokemonSummaryScreen *summaryScreen);

int PrintContestStatChangeMsgs(PokemonSummaryScreen *summaryScreen);

int WaitForPoffinFeedMsgInput(PokemonSummaryScreen *dummy);

u8 SummaryScreenTransitionOut(PokemonSummaryScreen *dummy);

u8 ScreenTransitionIsDone(PokemonSummaryScreen *dummy);

void SetMonData(PokemonSummaryScreen *summaryScreen);

void SetMonDataFromBoxMon(PokemonSummaryScreen *summaryScreen, BoxPokemon *boxMon, PokemonSummaryMonData *monData);

void SetMonDataFromMon(PokemonSummaryScreen *summaryScreen, Pokemon *mon, PokemonSummaryMonData *monData);

void PlayMonCry(PokemonSummaryScreen *summaryScreen);

void SetupInitialPageGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_FlagVisiblePages(PokemonSummary *summary, const u8 *pages);

void TryHideContestPages(PokemonSummaryScreen *summaryScreen);

u8 PokemonSummaryScreen_PageIsVisble(PokemonSummaryScreen *summaryScreen, u32 page);

u8 PokemonSummaryScreen_CountVisiblePages(PokemonSummaryScreen *summaryScreen);

void SetupPageFromSubscreenButton(PokemonSummaryScreen *summaryScreen, u8 page);

void ChangePage(PokemonSummaryScreen *summaryScreen, s8 delta);

u8 CheckSubscreenPressAndSetButton(PokemonSummaryScreen *summaryScreen);

void LoadCurrentPageTilemap(PokemonSummaryScreen *summaryScreen);

void DrawHealthBar(PokemonSummaryScreen *summaryScreen);

void DrawExperienceProgressBar(PokemonSummaryScreen *summaryScreen);

void ChangeSummaryMon(PokemonSummaryScreen *summaryScreen, s8 delta);

s8 TryAdvanceSummaryMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);

BOOL CanAdvanceToEgg(PokemonSummaryScreen *summaryScreen);

s8 TryAdvanceMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);

s8 TryAdvancePartyMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);

s8 TryAdvanceBoxMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);

void *PokemonSummaryScreen_MonData(PokemonSummaryScreen *summaryScreen);

u8 SetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen)
{
    switch (summaryScreen->pageState) {
    case PAGE_STATE_INITIAL:
        Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_X, 136);
        Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_Y, 0);
        PokemonSummaryScreen_UpdatePageArrows(summaryScreen, FALSE);
        Window_ClearAndScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_MON_LEVEL]);
        Window_ClearAndScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_ITEM]);
        Window_ClearAndScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_ITEM_NAME]);
        Window_ClearAndScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_BUTTON_PROMPT]);
        PokemonSummaryScreen_UpdateAButtonSprite(summaryScreen, NULL);

        summaryScreen->cursor = 0;
        summaryScreen->pageState = PAGE_STATE_SCROLLING;
        break;
    case PAGE_STATE_SCROLLING: {
        int xOffset = Bg_GetXOffset(summaryScreen->bgConfig, BG_LAYER_MAIN_2);

        if (xOffset <= MOVE_INFO_SCROLL_INCREMENT) {
            Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_X, 0);
            summaryScreen->pageState = PAGE_STATE_SCROLL_FINISHED;
        } else {
            Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SUB_X, MOVE_INFO_SCROLL_INCREMENT);
        }
    } break;
    case PAGE_STATE_SCROLL_FINISHED:
        PokemonSummaryScreen_ShowMove5OrCancel(summaryScreen);

        if (summaryScreen->data->mode != SUMMARY_MODE_LOCK_MOVES) {
            PokemonSummaryScreen_ClearAndPrintButtonPrompt(summaryScreen, PokemonSummary_Text_MoveSwitch);
            PokemonSummaryScreen_UpdateAButtonSprite(summaryScreen, &summaryScreen->staticWindows[SUMMARY_WINDOW_BUTTON_PROMPT]);
        }

        UpdateMoveAttributes(summaryScreen);
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], TRUE);
        PokemonSummaryScreen_ShowMonIcon(summaryScreen);

        if (summaryScreen->monData.type1 != summaryScreen->monData.type2) {
            Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_2], TRUE);
        }

        Sprite_SetDrawFlag(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_SELECTOR_1], TRUE);
        return TRUE;
    }

    return FALSE;
}

u8 HideBattleMoveInfo(PokemonSummaryScreen *summaryScreen)
{
    switch (summaryScreen->pageState) {
    case PAGE_STATE_INITIAL:
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], FALSE);
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_2], FALSE);
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_CATEGORY_ICON], FALSE);
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_ICON], FALSE);
        Sprite_SetDrawFlag(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_SELECTOR_1], FALSE);
        Window_ClearAndScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_BUTTON_PROMPT]);
        PokemonSummaryScreen_UpdateAButtonSprite(summaryScreen, NULL);
        PokemonSummaryScreen_HideMoveCancelText(summaryScreen);
        PokemonSummaryScreen_ClearBattleAttributeWindows(summaryScreen);
        summaryScreen->pageState = PAGE_STATE_SCROLLING;
        break;
    case PAGE_STATE_SCROLLING: {
        int xOffset = Bg_GetXOffset(summaryScreen->bgConfig, BG_LAYER_MAIN_2);

        if (xOffset >= MOVE_INFO_SCROLL_INCREMENT * 2) {
            Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_X, 136);
            summaryScreen->pageState = PAGE_STATE_SCROLL_FINISHED;
        } else {
            Bg_ScheduleScroll(summaryScreen->bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_ADD_X, MOVE_INFO_SCROLL_INCREMENT);
        }
    } break;
    case PAGE_STATE_SCROLL_FINISHED:
        Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_MON_LEVEL]);
        Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_LABEL_ITEM]);
        Window_ScheduleCopyToVRAM(&summaryScreen->staticWindows[SUMMARY_WINDOW_ITEM_NAME]);
        PokemonSummaryScreen_ClearAndPrintButtonPrompt(summaryScreen, PokemonSummary_Text_SelectBattleMoveInfo);
        PokemonSummaryScreen_UpdatePageArrows(summaryScreen, TRUE);
        PokemonSummaryScreen_UpdateAButtonSprite(summaryScreen, &summaryScreen->staticWindows[SUMMARY_WINDOW_BUTTON_PROMPT]);
        return TRUE;
    }

    return FALSE;
}

u8 TryChangeSelectedMove(PokemonSummaryScreen *summaryScreen, s8 delta)
{
    s8 moveIndex = summaryScreen->cursor;

    while (TRUE) {
        moveIndex += delta;

        if (moveIndex < 0) {
            moveIndex = LEARNED_MOVES_MAX;
        } else if (moveIndex == LEARNED_MOVES_MAX + 1) {
            moveIndex = 0;
        }

        if (summaryScreen->monData.moves[moveIndex] != 0 || moveIndex == LEARNED_MOVES_MAX) {
            break;
        }
    }

    if (moveIndex != summaryScreen->cursor) {
        summaryScreen->cursor = moveIndex;
        return TRUE;
    }

    return FALSE;
}

void UpdateMoveAttributes(PokemonSummaryScreen *summaryScreen)
{
    PokemonSummaryScreen_UpdateMoveSelectorPos(summaryScreen);

    if (summaryScreen->cursor == LEARNED_MOVES_MAX) {
        if (summaryScreen->data->move != MOVE_NONE) {
            if (summaryScreen->page == SUMMARY_PAGE_BATTLE_MOVES) {
                UpdateBattleMoveAttributes(summaryScreen, summaryScreen->data->move);
            } else {
                UpdateContestMoveAttributes(summaryScreen, summaryScreen->data->move);
            }
        } else {
            if (summaryScreen->page == SUMMARY_PAGE_BATTLE_MOVES) {
                UpdateBattleMoveAttributes(summaryScreen, SUMMARY_MOVE_NONE);
            } else {
                UpdateContestMoveAttributes(summaryScreen, SUMMARY_MOVE_NONE);
            }
        }
    } else {
        if (summaryScreen->page == SUMMARY_PAGE_BATTLE_MOVES) {
            UpdateBattleMoveAttributes(summaryScreen, summaryScreen->monData.moves[summaryScreen->cursor]);
        } else {
            UpdateContestMoveAttributes(summaryScreen, summaryScreen->monData.moves[summaryScreen->cursor]);
        }
    }
}

void UpdateBattleMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);

void UpdateContestMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);

void SwapSelectedMoves(PokemonSummaryScreen *summaryScreen);

void SetupMoveInfoNoTransition(PokemonSummaryScreen *summaryScreen);

u8 SetupContestMoveInfo(PokemonSummaryScreen *summaryScreen);

u8 HideContestMoveInfo(PokemonSummaryScreen *summaryScreen);

void DrawAppealHeart(PokemonSummaryScreen *summaryScreen, u16 baseTile, u8 heartIndex);

void DrawEmptyHearts(PokemonSummaryScreen *summaryScreen);

void UpdateAppealHearts(PokemonSummaryScreen *summaryScreen, u32 move);

void ClearMoveInfoWindows(PokemonSummaryScreen *summaryScreen);

// this function is never reached because the select move mode doesn't handle
// subscreen input
void SetupMoveInfoFromSubscreenButton(PokemonSummaryScreen *summaryScreen);

u8 SetupRibbonInfo(PokemonSummaryScreen *summaryScreen);

u8 HideRibbonInfo(PokemonSummaryScreen *summaryScreen);

void ChangeSelectedRibbon(PokemonSummaryScreen *summaryScreen, s8 delta);

u8 PokemonSummaryScreen_RibbonIDAt(PokemonSummaryScreen *summaryScreen, u8 col);

int TryFeedPoffin(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetPlayerProfile(PokemonSummary *summary, const TrainerInfo *trainerInfo);

u32 PokemonSummaryScreen_StatusIconChar(void);

u32 PokemonSummaryScreen_StatusIconPltt(void);

u32 PokemonSummaryScreen_StatusIconCell(void);

u32 PokemonSummaryScreen_StatusIconAnim(void);

u32 PokemonSummaryScreen_StatusIconAnimIdx(Pokemon *mon);
