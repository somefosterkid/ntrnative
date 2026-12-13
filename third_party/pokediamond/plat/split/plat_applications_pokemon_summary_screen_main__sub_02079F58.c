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

static int PokemonSummaryScreen_Init(ApplicationManager *appMan, int *state);
static int PokemonSummaryScreen_Main(ApplicationManager *appMan, int *state);
int PokemonSummaryScreen_Exit(ApplicationManager *appMan, int *state);
static int WaitSummaryScreenTransition(PokemonSummaryScreen *summaryScreen);
static int HandleInput_Main(PokemonSummaryScreen *summaryScreen);
static int WaitSetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
static int WaitHideBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
static int WaitSetupContestMoveInfo(PokemonSummaryScreen *summaryScreen);
static int WaitHideContestMoveInfo(PokemonSummaryScreen *summaryScreen);
static int HandleInput_MoveDetails(PokemonSummaryScreen *summaryScreen);
static int HandleInput_MoveSwap(PokemonSummaryScreen *summaryScreen);
static int HandleInput_SelectMove(PokemonSummaryScreen *summaryScreen);
static int WaitForHMMsgInput(PokemonSummaryScreen *summaryScreen);
static int WaitSetupRibbonInfo(PokemonSummaryScreen *summaryScreen);
static int WaitHideRibbonInfo(PokemonSummaryScreen *summaryScreen);
static int HandleInput_RibbonSelect(PokemonSummaryScreen *summaryScreen);
static int HandleInput_Subscreen(PokemonSummaryScreen *summaryScreen);
static int SetupPoffinFeedConditionPage(PokemonSummaryScreen *summaryScreen);
static int PrintContestStatChangeMsgs(PokemonSummaryScreen *summaryScreen);
static int WaitForPoffinFeedMsgInput(PokemonSummaryScreen *dummy);
static u8 SummaryScreenTransitionOut(PokemonSummaryScreen *dummy);
static u8 ScreenTransitionIsDone(PokemonSummaryScreen *dummy);
void SetVRAMBanks(void);
void SetupBgs(BgConfig *bgConfig);
static void TeardownBgs(BgConfig *bgConfig);
static void LoadBgGraphics(PokemonSummaryScreen *summaryScreen, NARC *narc);
static void SetAlphaBlending(void);
void PokemonSummaryScreenVBlank(void *data);
static void InitializeStringsAndCopyOTName(PokemonSummaryScreen *summaryScreen);
static void FreeStrings(PokemonSummaryScreen *summaryScreen);
static void SetMonData(PokemonSummaryScreen *summaryScreen);
static void SetMonDataFromBoxMon(PokemonSummaryScreen *summaryScreen, BoxPokemon *boxMon, PokemonSummaryMonData *monData);
static void SetMonDataFromMon(PokemonSummaryScreen *summaryScreen, Pokemon *mon, PokemonSummaryMonData *monData);
static void SetupInitialPageGfx(PokemonSummaryScreen *summaryScreen);
static void PlayMonCry(PokemonSummaryScreen *summaryScreen);
static void SetupPageFromSubscreenButton(PokemonSummaryScreen *summaryScreen, u8 page);
static void ChangePage(PokemonSummaryScreen *summaryScreen, s8 delta);
static u8 CheckSubscreenPressAndSetButton(PokemonSummaryScreen *summaryScreen);
static void TryHideContestPages(PokemonSummaryScreen *summaryScreen);
static void LoadCurrentPageTilemap(PokemonSummaryScreen *summaryScreen);
static void DrawHealthBar(PokemonSummaryScreen *summaryScreen);
static void DrawExperienceProgressBar(PokemonSummaryScreen *summaryScreen);
static void ChangeSummaryMon(PokemonSummaryScreen *summaryScreen, s8 delta);
static s8 TryAdvanceSummaryMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
static s8 TryAdvanceMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
static s8 TryAdvancePartyMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
static s8 TryAdvanceBoxMonIndex(PokemonSummaryScreen *summaryScreen, s8 delta);
static u8 SetupBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
static u8 HideBattleMoveInfo(PokemonSummaryScreen *summaryScreen);
static u8 TryChangeSelectedMove(PokemonSummaryScreen *summaryScreen, s8 delta);
static void UpdateMoveAttributes(PokemonSummaryScreen *summaryScreen);
static void SwapSelectedMoves(PokemonSummaryScreen *summaryScreen);
static void SetupMoveInfoNoTransition(PokemonSummaryScreen *summaryScreen);
static void UpdateBattleMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);
static void UpdateContestMoveAttributes(PokemonSummaryScreen *summaryScreen, u32 move);
static void ClearMoveInfoWindows(PokemonSummaryScreen *summaryScreen);
static void SetupMoveInfoFromSubscreenButton(PokemonSummaryScreen *summaryScreen);
static u8 SetupContestMoveInfo(PokemonSummaryScreen *summaryScreen);
static u8 HideContestMoveInfo(PokemonSummaryScreen *summaryScreen);
static void UpdateAppealHearts(PokemonSummaryScreen *summaryScreen, u32 move);
static void DrawEmptyHearts(PokemonSummaryScreen *summaryScreen);
static u8 SetupRibbonInfo(PokemonSummaryScreen *summaryScreen);
static u8 HideRibbonInfo(PokemonSummaryScreen *summaryScreen);
static void ChangeSelectedRibbon(PokemonSummaryScreen *summaryScreen, s8 delta);
static int TryFeedPoffin(PokemonSummaryScreen *summaryScreen);

extern const ApplicationManagerTemplate gPokemonSummaryScreenApp;

BOOL PokemonSummaryScreen_ShowContestData(SaveData *saveData);

int PokemonSummaryScreen_Init(ApplicationManager *appMan, int *state);

int PokemonSummaryScreen_Main(ApplicationManager *appMan, int *state);

int PokemonSummaryScreen_Exit(ApplicationManager *appMan, int *state);

void PokemonSummaryScreenVBlank(void *data);

void SetVRAMBanks(void)
{
    GXBanks banks = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_B,
        GX_VRAM_TEXPLTT_01_FG
    };

    GXLayers_SetBanks(&banks);
}

void SetupBgs(BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = {
        .displayMode = GX_DISPMODE_GRAPHICS,
        .mainBgMode = GX_BGMODE_0,
        .subBgMode = GX_BGMODE_0,
        .bg0As2DOr3D = GX_BG0_AS_3D,
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgMain1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &bgMain1, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);

    BgTemplate bgMain2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x2000,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &bgMain2, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);
    Bg_ScheduleScroll(bgConfig, BG_LAYER_MAIN_2, BG_OFFSET_UPDATE_SET_X, 136);

    BgTemplate bgMain3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &bgMain3, BG_TYPE_STATIC);

    BgTemplate bgSub0 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &bgSub0, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    BgTemplate bgSub1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &bgSub1, BG_TYPE_STATIC);

    Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, 32, 0, HEAP_ID_POKEMON_SUMMARY_SCREEN);
}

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
