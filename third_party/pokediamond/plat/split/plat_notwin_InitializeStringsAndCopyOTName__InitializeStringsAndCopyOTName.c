#include "pch/global_pch.h"
#define FontSpecialChars_Init MessagePrinter_New
#define MessageLoader_Init NewMsgDataFromNarc
#define StringTemplate_Default MessageFormat_New
#define String_CopyChars CopyU16ArrayToString
#define String_Init String_New
/* InitializeStringsAndCopyOTName: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/string.h"
#include "font_special_chars.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/daycare.h"
#include "struct_defs/pokemon.h"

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
#define SUMMARY_STRING_LEN 128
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
enum SummaryPageState {
    PAGE_STATE_INITIAL = 0,
    PAGE_STATE_SCROLLING,
    PAGE_STATE_SCROLL_FINISHED,
};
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

void InitializeStringsAndCopyOTName(PokemonSummaryScreen *summaryScreen)
{
    summaryScreen->msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 404, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->ribbonLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 484, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->unk_684 = FontSpecialChars_Init(1, 2, 0, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->strFormatter = StringTemplate_Default(HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->monData.speciesName = String_Init(MON_NAME_LEN + 2, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->monData.nickname = String_Init(MON_NAME_LEN + 2, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->monData.OTName = String_Init(TRAINER_NAME_LEN + 1, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->string = String_Init(SUMMARY_STRING_LEN, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->moveNameLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 588, HEAP_ID_POKEMON_SUMMARY_SCREEN);
    summaryScreen->playerName = String_Init(TRAINER_NAME_LEN + 1, HEAP_ID_POKEMON_SUMMARY_SCREEN);

    if (summaryScreen->data->OTName != NULL) {
        String_CopyChars(summaryScreen->playerName, summaryScreen->data->OTName);
    }
}
