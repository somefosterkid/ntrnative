#include "gts_application/screens/deposit.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/species.h"
#include "generated/gender_ratios.h"
#include "generated/species_data_params.h"

#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/select_pokemon.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "charcode_util.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "pokedex.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "wifi_history_save_data.h"

#include "res/text/bank/country_names.h"
#include "res/text/bank/gts.h"

typedef struct GTSLevelRangeMessage {
    int messageId;
    s16 level;
    s16 level2;
} GTSLevelRangeMessage;

void GTSDeposit_ShowBottomMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
void GTSDeposit_InitBgLayers(BgConfig *bgConfig);
static void GTSDeposit_FreeBgLayers(BgConfig *bgConfig);
static void GTSDeposit_LoadGraphics(GTSApplicationState *appState);
static void GTSDeposit_InitWindows(GTSApplicationState *appState);
static void GTSDeposit_RemoveWindows(GTSApplicationState *appState);
static void GTSDeposit_AllocState(GTSApplicationState *appState);
static void GTSDeposit_FreeState(GTSApplicationState *appState);
static int GTSDeposit_WaitFadeIn(GTSApplicationState *appState);
static int GTSDeposit_SetupCharpadWindows(GTSApplicationState *appState);
static int GTSDeposit_ShowCharpadMenu(GTSApplicationState *appState);
static int GTSDeposit_HandleCharpadInput(GTSApplicationState *appState);
static int GTSDeposit_ShowSpeciesMenu(GTSApplicationState *appState);
static int GTSDeposit_HandleSpeciesInput(GTSApplicationState *appState);
static int GTSDeposit_BeginExit(GTSApplicationState *appState);
static int GTSDeposit_WaitForText(GTSApplicationState *appState);
static void GTSDeposit_DrawOfferedPokemon(MessageLoader *gtsMessageLoader, StringTemplate *template, Window windows[], BoxPokemon *boxMon, GTSPokemonCriteria *criteria);
static int GTSDeposit_HandleGenderInput(GTSApplicationState *appState);
static int GTSDeposit_ShowGenderMenu(GTSApplicationState *appState);
static int GTSDeposit_ShowGenderPrompt(GTSApplicationState *appState);
static int GTSDeposit_ShowLevelPrompt(GTSApplicationState *appState);
static int GTSDeposit_HandleLevelInput(GTSApplicationState *appState);
static int GTSDeposit_ShowLevelMenu(GTSApplicationState *appState);
static int GTSDeposit_ShowConfirmationPrompt(GTSApplicationState *appState);
static int GTSDeposit_ShowConfirmationMenu(GTSApplicationState *appState);
static int GTSDeposit_HandleConfirmationInput(GTSApplicationState *appState);
static void GTSDeposit_FillDepositListing(GTSPokemonListing *listing, GTSApplicationState *appState);
static int GTSDeposit_BuildSeenSpeciesList(StringList **stringList, MessageLoader *speciesMessageLoader, MessageLoader *gtsMessageLoader, u16 *species, u8 *unused4, int unused5, int charpad, Pokedex *pokedex);
static TextColor GTSDeposit_GetGenderTextColor(int index, TextColor fallback);

extern int (*sDepositInstructions[])(GTSApplicationState *);

extern const u16 sCriteriaWindowPositions[6][2];

extern const GTSLevelRangeMessage gtsLevelPreferenceMessages[13];

extern const GTSLevelRangeMessage gtsLevelRangeMessages[12];

extern __attribute__((aligned(4))) const u16 gtsAvailableCountries[130];

extern const u32 gGTSAvailableCountryCount;

int GTSApplication_Deposit_Init(GTSApplicationState *appState, int unused);

int GTSApplication_Deposit_Main(GTSApplicationState *appState, int unused);

int GTSApplication_Deposit_Exit(GTSApplicationState *appState, int unused);

void GTSDeposit_ShowBottomMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);

void GTSDeposit_InitBgLayers(BgConfig *bgConfig)
{
    BgTemplate mainWindowTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &mainWindowTemplate, 0);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);

    BgTemplate mainBgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &mainBgTemplate, 0);

    BgTemplate mainBgOverlayTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &mainBgOverlayTemplate, 0);

    BgTemplate subWindowTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &subWindowTemplate, 0);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    BgTemplate subBgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &subBgTemplate, 0);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_62);
    Bg_ClearTilesRange(4, 32, 0, HEAP_ID_62);
}

void GTSDeposit_FreeBgLayers(BgConfig *bgConfig);

void GTSDeposit_LoadGraphics(GTSApplicationState *appState);

void GTSDeposit_InitWindows(GTSApplicationState *appState);

void GTSDeposit_RemoveWindows(GTSApplicationState *appState);

void GTSDeposit_AllocState(GTSApplicationState *appState);

void GTSDeposit_FreeState(GTSApplicationState *appState);

int GTSDeposit_WaitFadeIn(GTSApplicationState *appState);

int GTSDeposit_SetupCharpadWindows(GTSApplicationState *appState);

int GTSDeposit_ShowCharpadMenu(GTSApplicationState *appState);

int GTSDeposit_HandleCharpadInput(GTSApplicationState *appState);

int GTSDeposit_ShowSpeciesMenu(GTSApplicationState *appState);

int GTSDeposit_TryAutoSetGender(GTSPokemonRequirements *requirements, int genderRatio);

int GTSDeposit_HandleSpeciesInput(GTSApplicationState *appState);

int GTSDeposit_ShowGenderPrompt(GTSApplicationState *appState);

int GTSDeposit_ShowGenderMenu(GTSApplicationState *appState);

int GTSDeposit_HandleGenderInput(GTSApplicationState *appState);

int GTSDeposit_ShowLevelPrompt(GTSApplicationState *appState);

int GTSDeposit_ShowLevelMenu(GTSApplicationState *appState);

int GTSDeposit_HandleLevelInput(GTSApplicationState *appState);

int GTSDeposit_ShowConfirmationPrompt(GTSApplicationState *appState);

int GTSDeposit_ShowConfirmationMenu(GTSApplicationState *appState);

int GTSDeposit_HandleConfirmationInput(GTSApplicationState *appState);

int GTSDeposit_BeginExit(GTSApplicationState *appState);

int GTSDeposit_WaitForText(GTSApplicationState *appState);

extern TextColor sGenderTextColors[2];

void GTSDeposit_DrawSpeciesText(Window *window, MessageLoader *speciesMessageLoader, int messageId, int centered, int y, TextColor textColor);

void GTSDeposit_DrawCountryText(Window *window, MessageLoader *countryMessageLoader, MessageLoader *gtsMessageLoader, int messageId, int centered, int y, TextColor textColor);

TextColor GTSDeposit_GetGenderTextColor(int index, TextColor fallback);

extern const int gGTSGenderPreferenceMessages[4];

void GTSDeposit_DrawGenderText(Window *window, MessageLoader *gtsMessageLoader, int gender, int showIfEither, int y, int x, TextColor fallback);

void GTSDeposit_DrawLevelText(Window *window, MessageLoader *gtsMessageLoader, int messageIndex, int centered, int y, TextColor textColor, BOOL isRange, int x);

void GTSDeposit_DrawLevelTextAtOrigin(Window *window, MessageLoader *gtsMessageLoader, int messageIndex, int centered, int y, TextColor textColor, BOOL isRange);

void GTSDeposit_DrawWantedCriteria(MessageLoader *gtsMessageLoader, MessageLoader *speciesMessageLoader, StringTemplate *unused, Window windows[], int species, int gender, int levelRange);

void GTS_DrawWantedCriteria(MessageLoader *gtsMessageLoader, MessageLoader *speciesMessageLoader, StringTemplate *unused, Window windows[], int species, int gender, int levelRange);

void GTSDeposit_DrawOfferedPokemon(MessageLoader *gtsMessageLoader, StringTemplate *template, Window windows[], BoxPokemon *boxMon, GTSPokemonCriteria *criteria);

u16 *GTS_LoadAlphabeticalPokedex(enum HeapID heapID, int unused, int *pokedexLength);

u8 *GTS_LoadNationalDexLookup(enum HeapID heapID);

void GTS_FillListing(GTSPokemonListing *listing, GTSApplicationState *appState);

void GTSDeposit_FillDepositListing(GTSPokemonListing *listing, GTSApplicationState *appState);

extern const ListMenuTemplate sCharpadListMenuTemplate;

ListMenu *GTS_CreateCharpadMenu(GTSApplicationState *appState, StringList **stringList, Window *window, MessageLoader *gtsMessageLoader);

extern u16 sAlphabeticalSpeciesCharpadIndices[10];

int GTSDeposit_BuildSeenSpeciesList(StringList **stringList, MessageLoader *speciesMessageLoader, MessageLoader *gtsMessageLoader, u16 *species, u8 *unused1, int unused2, int charpad, Pokedex *pokedex);

ListMenu *GTS_CreateSpeciesMenu(GTSApplicationState *appState, StringList **stringList, Window *window, MessageLoader *gtsMessageLoader, MessageLoader *speciesMessageLoader, GTSSpeciesMenuState *appSubState, Pokedex *pokedex);

extern sGenderSelectionOptions[4][2];

ListMenu *GTS_CreateGenderMenu(StringList **stringList, Window *window, MessageLoader *gtsMessageLoader);

ListMenu *GTS_CreateLevelMenu(StringList **stringList, Window *window, MessageLoader *gtsMessageLoader, BOOL isRange);

void GTS_SetLevelRequirement(GTSPokemonRequirements *requirements, int levelIndex, BOOL isRange);

int GTS_FindLevelMessageIndex(int minLevel, int maxLevel, BOOL isRange);

ListMenu *GTS_CreateCountryMenu(StringList **stringList, Window *window, MessageLoader *countryMessageLoader, MessageLoader *gtsMessageLoader);

void GTS_SetSelectedCountry(GTSApplicationState *appState, int selectedCountryIndex);

u32 GTS_ProcessListMenuInput(ListMenu *menu, u16 *input);

void GTS_InitTabScrollState(GTSCharpadScrollState *state);

void GTS_SaveTabScrollState(GTSCharpadScrollState *state, int index, int cursorPos, int scrollPos);
