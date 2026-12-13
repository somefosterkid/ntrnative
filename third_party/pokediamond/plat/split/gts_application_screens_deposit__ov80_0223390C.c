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
void GTSDeposit_FreeBgLayers(BgConfig *bgConfig);
void GTSDeposit_LoadGraphics(GTSApplicationState *appState);
void ov80_02233500(GTSApplicationState *appState);
void ov80_022335E0(GTSApplicationState *appState);
void GTSDeposit_AllocState(GTSApplicationState *appState);
void GTSDeposit_FreeState(GTSApplicationState *appState);
int GTSDeposit_WaitFadeIn(GTSApplicationState *appState);
int GTSDeposit_SetupCharpadWindows(GTSApplicationState *appState);
int GTSDeposit_ShowCharpadMenu(GTSApplicationState *appState);
int GTSDeposit_HandleCharpadInput(GTSApplicationState *appState);
int GTSDeposit_ShowSpeciesMenu(GTSApplicationState *appState);
int ov80_0223390C(GTSApplicationState *appState);
int GTSDeposit_BeginExit(GTSApplicationState *appState);
int GTSDeposit_WaitForText(GTSApplicationState *appState);
void GTSDeposit_DrawOfferedPokemon(MessageLoader *gtsMessageLoader, StringTemplate *template, Window windows[], BoxPokemon *boxMon, GTSPokemonCriteria *criteria);
int GTSDeposit_HandleGenderInput(GTSApplicationState *appState);
int GTSDeposit_ShowGenderMenu(GTSApplicationState *appState);
int GTSDeposit_ShowGenderPrompt(GTSApplicationState *appState);
int GTSDeposit_ShowLevelPrompt(GTSApplicationState *appState);
int GTSDeposit_HandleLevelInput(GTSApplicationState *appState);
int GTSDeposit_ShowLevelMenu(GTSApplicationState *appState);
int GTSDeposit_ShowConfirmationPrompt(GTSApplicationState *appState);
int GTSDeposit_ShowConfirmationMenu(GTSApplicationState *appState);
int GTSDeposit_HandleConfirmationInput(GTSApplicationState *appState);
void GTSDeposit_FillDepositListing(GTSPokemonListing *listing, GTSApplicationState *appState);
int GTSDeposit_BuildSeenSpeciesList(StringList **stringList, MessageLoader *speciesMessageLoader, MessageLoader *gtsMessageLoader, u16 *species, u8 *unused4, int unused5, int charpad, Pokedex *pokedex);
TextColor GTSDeposit_GetGenderTextColor(int index, TextColor fallback);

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

void GTSDeposit_InitBgLayers(BgConfig *bgConfig);

void GTSDeposit_FreeBgLayers(BgConfig *bgConfig);

void GTSDeposit_LoadGraphics(GTSApplicationState *appState);

void ov80_02233500(GTSApplicationState *appState);

void ov80_022335E0(GTSApplicationState *appState);

void GTSDeposit_AllocState(GTSApplicationState *appState);

void GTSDeposit_FreeState(GTSApplicationState *appState);

int GTSDeposit_WaitFadeIn(GTSApplicationState *appState);

int GTSDeposit_SetupCharpadWindows(GTSApplicationState *appState);

int GTSDeposit_ShowCharpadMenu(GTSApplicationState *appState);

int GTSDeposit_HandleCharpadInput(GTSApplicationState *appState);

int GTSDeposit_ShowSpeciesMenu(GTSApplicationState *appState);

int GTSDeposit_TryAutoSetGender(GTSPokemonRequirements *requirements, int genderRatio);

int ov80_0223390C(GTSApplicationState *appState)
{
    u32 input;
    switch (input = GTS_ProcessListMenuInput(appState->activeListMenu, &appState->listMenuCursorIndex)) {
    case MENU_NOTHING_CHOSEN:
        break;
    case MENU_CANCEL:
        ListMenu_Free(appState->activeListMenu, &appState->speciesMenuState->speciesListScrollPos, &appState->speciesMenuState->speciesListCursorPos);
        StringList_Free(appState->menuStringList);
        Window_EraseStandardFrame(&appState->menuButtonWindows[1], 0);
        Window_Remove(&appState->menuButtonWindows[0]);
        Window_Remove(&appState->menuButtonWindows[1]);
        appState->currentScreenInstruction = GTSDEPOSIT_WAIT_FADE_IN;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        GTS_SaveTabScrollState(&appState->charpadScrollState, appState->speciesMenuState->charpadScrollPos + appState->speciesMenuState->charpadCursorPos, appState->speciesMenuState->speciesListScrollPos, appState->speciesMenuState->speciesListCursorPos);
        break;
    default:
        int gender;

        ListMenu_Free(appState->activeListMenu, &appState->speciesMenuState->speciesListScrollPos, &appState->speciesMenuState->speciesListCursorPos);
        StringList_Free(appState->menuStringList);
        Window_EraseStandardFrame(&appState->menuButtonWindows[0], 0);
        Window_EraseStandardFrame(&appState->menuButtonWindows[1], 0);
        Window_Remove(&appState->menuButtonWindows[0]);
        Window_Remove(&appState->menuButtonWindows[1]);
        appState->depositRequirements.species = input;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        appState->speciesMenuState->selectedSpeciesGenderRatio = SpeciesData_GetSpeciesValue(input, SPECIES_DATA_GENDER_RATIO);

        if (GTSDeposit_TryAutoSetGender(&appState->depositRequirements, appState->speciesMenuState->selectedSpeciesGenderRatio)) {
            appState->currentScreenInstruction = GTSDEPOSIT_SHOW_LEVEL_PROMPT;
            gender = appState->depositRequirements.gender;
        } else {
            appState->currentScreenInstruction = GTSDEPOSIT_SHOW_GENDER_PROMPT;
            gender = GENDER_NONE + 1;
        }

        GTSDeposit_DrawWantedCriteria(appState->gtsMessageLoader, appState->speciesMessageLoader, appState->stringTemplate, &appState->infoWindows[0], appState->depositRequirements.species, gender, -1);
        GTS_SaveTabScrollState(&appState->charpadScrollState, appState->speciesMenuState->charpadScrollPos + appState->speciesMenuState->charpadCursorPos, appState->speciesMenuState->speciesListScrollPos, appState->speciesMenuState->speciesListCursorPos);
        break;
    }

    return GTS_LOOP_STATE_MAIN;
}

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
