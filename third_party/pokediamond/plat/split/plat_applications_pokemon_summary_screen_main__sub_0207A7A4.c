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

int HandleInput_RibbonSelect(PokemonSummaryScreen *summaryScreen)
{
    if (JOY_REPEAT(PAD_KEY_LEFT)) {
        ChangeSelectedRibbon(summaryScreen, -1);
        return SUMMARY_STATE_RIBBON_SELECT;
    }

    if (JOY_REPEAT(PAD_KEY_RIGHT)) {
        ChangeSelectedRibbon(summaryScreen, 1);
        return SUMMARY_STATE_RIBBON_SELECT;
    }

    if (JOY_REPEAT(PAD_KEY_UP)) {
        ChangeSelectedRibbon(summaryScreen, -1 * RIBBONS_PER_ROW);
        return SUMMARY_STATE_RIBBON_SELECT;
    }

    if (JOY_REPEAT(PAD_KEY_DOWN)) {
        ChangeSelectedRibbon(summaryScreen, RIBBONS_PER_ROW);
        return SUMMARY_STATE_RIBBON_SELECT;
    }

    if (JOY_NEW(PAD_BUTTON_B | PAD_BUTTON_A)) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        summaryScreen->pageState = PAGE_STATE_INITIAL;
        return SUMMARY_STATE_HIDE_RIBBON_INFO;
    }

    return SUMMARY_STATE_RIBBON_SELECT;
}

int HandleInput_Subscreen(PokemonSummaryScreen *summaryScreen)
{
    if (PokemonSummaryScreen_DrawSubscreenButtonAnim(summaryScreen) == TRUE) {
        return summaryScreen->pageState;
    }

    if (summaryScreen->buttonState == SUMMARY_BUTTON_STATE_SETUP_PAGE) {
        u8 page = PokemonSummaryScreen_GetSubscreenButtonPage(summaryScreen, summaryScreen->buttonCurrent);

        if (page == SUMMARY_PAGE_EXIT) {
            summaryScreen->subscreenExit = TRUE;
        }

        if (summaryScreen->monData.isEgg == TRUE) {
            if (page == SUMMARY_PAGE_MEMO || page == SUMMARY_PAGE_EXIT) {
                SetupPageFromSubscreenButton(summaryScreen, page);
            }
        } else {
            SetupPageFromSubscreenButton(summaryScreen, page);
        }
    }

    return SUMMARY_STATE_SUBSCREEN_INPUT;
}

int SetupPoffinFeedConditionPage(PokemonSummaryScreen *summaryScreen)
{
    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        BoxPokemon *boxMon;
        Pokemon *mon;

        if (summaryScreen->data->dataType == SUMMARY_DATA_BOX_MON) {
            boxMon = PokemonSummaryScreen_MonData(summaryScreen);
            mon = Pokemon_New(HEAP_ID_POKEMON_SUMMARY_SCREEN);
            Pokemon_FromBoxPokemon(boxMon, mon);
        } else {
            mon = PokemonSummaryScreen_MonData(summaryScreen);
        }

        PoffinCase_UpdateMonContestStats(summaryScreen->data->poffin, mon);

        summaryScreen->pageState = STAT_INCREASE_NONE;

        u8 monValue = summaryScreen->monData.cool;
        summaryScreen->monData.cool = Pokemon_GetValue(mon, MON_DATA_COOL, NULL);

        if (monValue != summaryScreen->monData.cool) {
            summaryScreen->pageState |= COOL_INCREASED;
        }

        monValue = summaryScreen->monData.beauty;
        summaryScreen->monData.beauty = Pokemon_GetValue(mon, MON_DATA_BEAUTY, NULL);

        if (monValue != summaryScreen->monData.beauty) {
            summaryScreen->pageState |= BEAUTY_INCREASED;
        }

        monValue = summaryScreen->monData.cute;
        summaryScreen->monData.cute = Pokemon_GetValue(mon, MON_DATA_CUTE, NULL);

        if (monValue != summaryScreen->monData.cute) {
            summaryScreen->pageState |= CUTE_INCREASED;
        }

        monValue = summaryScreen->monData.smart;
        summaryScreen->monData.smart = Pokemon_GetValue(mon, MON_DATA_SMART, NULL);

        if (monValue != summaryScreen->monData.smart) {
            summaryScreen->pageState |= SMART_INCREASED;
        }

        monValue = summaryScreen->monData.tough;
        summaryScreen->monData.tough = Pokemon_GetValue(mon, MON_DATA_TOUGH, NULL);

        if (monValue != summaryScreen->monData.tough) {
            summaryScreen->pageState |= TOUGH_INCREASED;
        }

        summaryScreen->monData.sheen = Pokemon_GetValue(mon, MON_DATA_SHEEN, NULL);

        if (summaryScreen->data->dataType == SUMMARY_DATA_BOX_MON) {
            Heap_Free(mon);
        }

        Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(14), HEAP_ID_POKEMON_SUMMARY_SCREEN);
        LoadMessageBoxGraphics(summaryScreen->bgConfig, BG_LAYER_MAIN_1, 1024 - (18 + 12), 13, Options_Frame(summaryScreen->data->options), HEAP_ID_POKEMON_SUMMARY_SCREEN);

        if (summaryScreen->pageState == STAT_INCREASE_NONE) {
            PokemonSummaryScreen_PrintPoffinFeedMsg(summaryScreen, SUMMARY_MSG_NOTHING_CHANGED);
            return SUMMARY_STATE_WAIT_FINISH_POFFIN_FEED;
        } else {
            PokemonSummaryScreen_InitMaxAndDeltaConditionRects(summaryScreen);
            PokemonSummaryScreen_InitSheenSprites(summaryScreen);
            PokemonSummaryScreen_UpdateConditionArrowSprites(summaryScreen);
            return SUMMARY_STATE_PRINT_CONTEST_STAT_MSGS;
        }
    }

    return SUMMARY_STATE_SETUP_POFFIN_FEED;
}

int PrintContestStatChangeMsgs(PokemonSummaryScreen *summaryScreen)
{
    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        for (u8 i = 0; i < CONTEST_TYPE_MAX; i++) {
            if (summaryScreen->pageState & (1 << i)) {
                PokemonSummaryScreen_PrintPoffinFeedMsg(summaryScreen, i);
                summaryScreen->pageState ^= (1 << i);

                if (summaryScreen->pageState == STAT_INCREASE_NONE) {
                    return SUMMARY_STATE_WAIT_FINISH_POFFIN_FEED;
                }
                break;
            }
        }
    }

    return SUMMARY_STATE_PRINT_CONTEST_STAT_MSGS;
}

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

u8 SetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen);

u8 HideBattleMoveInfo(PokemonSummaryScreen *summaryScreen);

u8 TryChangeSelectedMove(PokemonSummaryScreen *summaryScreen, s8 delta);

void UpdateMoveAttributes(PokemonSummaryScreen *summaryScreen);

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
