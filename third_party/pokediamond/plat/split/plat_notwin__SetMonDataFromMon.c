/* SetMonDataFromMon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (platauto), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "bg_window.h"
#include "constants/flavor.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "dp_mon_data.h"
#include "generated/pokemon_data_params.h"
#include "generated/ribbons.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "ribbon.h"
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
#include "dpcall/ReleaseMonLock.h"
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
void InitializeStringsAndCopyOTName(PokemonSummaryScreen *summaryScreen);
void FreeStrings(PokemonSummaryScreen *summaryScreen);
void SetMonData(PokemonSummaryScreen *summaryScreen);
void SetMonDataFromBoxMon(PokemonSummaryScreen *summaryScreen, BoxPokemon *boxMon, PokemonSummaryMonData *monData);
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

void SetMonDataFromMon(PokemonSummaryScreen *summaryScreen, Pokemon *mon, PokemonSummaryMonData *monData)
{
    BOOL reencrypt = Pokemon_EnterDecryptionContext(mon);
    monData->species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    BoxPokemon *boxMon = Pokemon_GetBoxPokemon(mon);

    MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_SpeciesNameTemplate, summaryScreen->string);
    StringTemplate_SetSpeciesName(summaryScreen->strFormatter, 0, boxMon);
    StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->monData.speciesName, summaryScreen->string);

    MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_NicknameTemplate, summaryScreen->string);
    StringTemplate_SetNickname(summaryScreen->strFormatter, 0, boxMon);
    StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->monData.nickname, summaryScreen->string);

    MessageLoader_GetString(summaryScreen->msgLoader, PokemonSummary_Text_OTNameTemplate, summaryScreen->string);
    StringTemplate_SetOTName(summaryScreen->strFormatter, 0, boxMon);
    StringTemplate_Format(summaryScreen->strFormatter, summaryScreen->monData.OTName, summaryScreen->string);

    monData->heldItem = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
    monData->level = Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL);
    monData->isEgg = Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL);

    if (Pokemon_GetValue(mon, MON_DATA_PRINT_GENDER, NULL) == TRUE && monData->isEgg == FALSE) {
        monData->hideGender = FALSE;
    } else {
        monData->hideGender = TRUE;
    }

    monData->gender = Pokemon_GetGender(mon);
    monData->caughtBall = Pokemon_GetValue(mon, MON_DATA_POKEBALL, NULL);
    monData->type1 = Pokemon_GetValue(mon, MON_DATA_TYPE_1, NULL);
    monData->type2 = Pokemon_GetValue(mon, MON_DATA_TYPE_2, NULL);
    monData->OTID = Pokemon_GetValue(mon, MON_DATA_OT_ID, NULL);
    monData->curExp = Pokemon_GetValue(mon, MON_DATA_EXPERIENCE, NULL);
    monData->OTGender = Pokemon_GetValue(mon, MON_DATA_OT_GENDER, NULL);
    monData->curLevelExp = Pokemon_GetSpeciesBaseExpAt(monData->species, monData->level);

    if (monData->level == MAX_POKEMON_LEVEL) {
        monData->nextLevelExp = monData->curLevelExp;
    } else {
        monData->nextLevelExp = Pokemon_GetSpeciesBaseExpAt(monData->species, monData->level + 1);
    }

    monData->curHP = Pokemon_GetValue(mon, MON_DATA_HP, NULL);
    monData->maxHP = Pokemon_GetValue(mon, MON_DATA_MAX_HP, NULL);
    monData->attack = Pokemon_GetValue(mon, MON_DATA_ATK, NULL);
    monData->defense = Pokemon_GetValue(mon, MON_DATA_DEF, NULL);
    monData->spAttack = Pokemon_GetValue(mon, MON_DATA_SP_ATK, NULL);
    monData->spDefense = Pokemon_GetValue(mon, MON_DATA_SP_DEF, NULL);
    monData->speed = Pokemon_GetValue(mon, MON_DATA_SPEED, NULL);
    monData->ability = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);
    monData->nature = Pokemon_GetNature(mon);

    u16 i;
    u8 maxPP;
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        monData->moves[i] = Pokemon_GetValue(mon, MON_DATA_MOVE1 + i, NULL);
        monData->curPP[i] = Pokemon_GetValue(mon, MON_DATA_MOVE1_PP + i, NULL);
        maxPP = Pokemon_GetValue(mon, MON_DATA_MOVE1_PP_UPS + i, NULL);
        monData->maxPP[i] = MoveTable_CalcMaxPP(monData->moves[i], maxPP);
    }

    monData->cool = Pokemon_GetValue(mon, MON_DATA_COOL, NULL);
    monData->beauty = Pokemon_GetValue(mon, MON_DATA_BEAUTY, NULL);
    monData->cute = Pokemon_GetValue(mon, MON_DATA_CUTE, NULL);
    monData->smart = Pokemon_GetValue(mon, MON_DATA_SMART, NULL);
    monData->tough = Pokemon_GetValue(mon, MON_DATA_TOUGH, NULL);
    monData->sheen = Pokemon_GetValue(mon, MON_DATA_SHEEN, NULL);
    monData->preferredFlavor = FLAVOR_MAX;

    for (i = 0; i < FLAVOR_MAX; i++) {
        if (Pokemon_GetFlavorAffinity(mon, i) == 1) {
            monData->preferredFlavor = i;
            break;
        }
    }

    monData->markings = Pokemon_GetValue(mon, MON_DATA_MARKINGS, NULL);
    monData->form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
    monData->status = PokemonSummaryScreen_StatusIconAnimIdx(mon);

    if (Pokemon_HasCuredPokerus(mon) == TRUE) {
        monData->pokerus = SUMMARY_POKERUS_CURED;
    } else if (Pokemon_InfectedWithPokerus(mon) == TRUE) {
        monData->pokerus = SUMMARY_POKERUS_INFECTED;

        if (monData->status == SUMMARY_CONDITION_NONE) {
            monData->status = SUMMARY_CONDITION_POKERUS;
        }
    } else {
        monData->pokerus = SUMMARY_POKERUS_NONE;
    }

    if (Pokemon_IsShiny(mon) == TRUE) {
        monData->isShiny = TRUE;
    } else {
        monData->isShiny = FALSE;
    }

    monData->ribbons[0] = 0;
    monData->ribbons[1] = 0;
    monData->ribbons[2] = 0;
    monData->ribbons[3] = 0;
    summaryScreen->ribbonMax = 0;

    for (i = 0; i < RIBBON_MAX; i++) {
        if (Pokemon_GetValue(mon, Ribbon_GetData(i, RIBBON_DATA_MON_DATA_PARAM), NULL) != 0) {
            monData->ribbons[i / 32] |= (1 << (i & 0x1F));
            summaryScreen->ribbonMax++;
        }
    }

    ReleaseMonLock(mon, reencrypt);
}
