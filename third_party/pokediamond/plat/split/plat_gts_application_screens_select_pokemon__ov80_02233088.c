#include "gts_application/screens/select_pokemon.h"

#include <dwc.h>
#include <nitro.h>

#include "generated/items.h"
#include "generated/species.h"

#include "global/utility.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/gts.h"

typedef struct PokemonIcon {
    int tileData;
    int paletteIndex;
    Sprite *sprite;
    u8 vramOffset[512]; // icon bytes
} PokemonIcon;

void GTSSelectMon_InitBgLayers(BgConfig *bgConfig);
void GTSSelectMon_FreeBgLayers(BgConfig *bgConfig);
void GTSSelectMon_LoadGraphics(GTSApplicationState *appState);
void GTSSelectMon_InitSprites(GTSApplicationState *appState);
void GTSSelectMon_FreeSprites(GTSApplicationState *appState);
void GTSSelectMon_InitWindows(GTSApplicationState *appState);
void GTSSelectMon_RemoveWindows(GTSApplicationState *appState);
void GTSSelectMon_AllocState(GTSApplicationState *appState);
void GTSSelectMon_FreeState(GTSApplicationState *appState);
int GTSSelectMon_WaitFadeIn(GTSApplicationState *appState);
int GTSSelectMon_HandleInput(GTSApplicationState *appState);
int GTSSelectMon_FadeAndExit(GTSApplicationState *appState);
int GTSSelectMon_CreateExitConfirmMenu(GTSApplicationState *appState);
int GTSSelectMon_HandleExitConfirm(GTSApplicationState *appState);
int GTSSelectMon_WaitForText(GTSApplicationState *appState);
int GTSSelectMon_WaitForTextAndEraseBox(GTSApplicationState *appState);
void GTSSelectMon_ShowMessage(GTSApplicationState *appState, int entryID, int renderDelay, int unused1, u16 unused2, int isConfirmWindow);
void GTSSelectMon_LoadPokemonIcon(int species, int form, int isEgg, int iconIndex, Sprite *sprite, NARC *narc, PokemonIcon *monIcon);
void GTSSelectMon_LoadBoxDisplay(GTSApplicationState *appState, int boxID);
int GTSSelectMon_CycleBoxId(int boxId, int boxCount, int direction);
void GTSSelectMon_HandleCursorInput(GTSApplicationState *appState);
int GTSSelectMon_CreatePokemonMenu(GTSApplicationState *appState);
int GTSSelectMon_HandlePokemonMenuInput(GTSApplicationState *appState);
int GTSSelectMon_CreateTradeMenu(GTSApplicationState *appState);
int GTSSelectMon_HandleTradeMenuInput(GTSApplicationState *appState);
int GTSSelectMon_HandleTradeConfirm(GTSApplicationState *appState);
int GTSSelectMon_CreateTradeConfirmMenu(GTSApplicationState *appState);
int GTSSelectMon_ShowBallCapsuleTradePrompt(GTSApplicationState *appState);
int GTSSelectMon_ShowBallCapsuleDepositPrompt(GTSApplicationState *appState);
int GTSSelectMon_CreateBallCapsuleTradeConfirmMenu(GTSApplicationState *appState);
int GTSSelectMon_HandleBallCapsuleTradeConfirm(GTSApplicationState *appState);
int GTSSelectMon_BoxMonMatchesRequirements(BoxPokemon *boxMon, GTSPokemonRequirements *requirements);
void GTSSelectMon_FillTradeListing(GTSPokemonListing *listing, GTSApplicationState *appState);
void GTSSelectMon_SetupSlot(BoxPokemon *boxMon, Sprite *iconSprite, Sprite *itemSprite, u16 *species, int iconIndex, NARC *narc, GTSPokemonCriteria *criteria, PokemonIcon *monIcon);
void *NARC_AllocAndUnpackBGCharacterData(NARC *narc, u32 memberIdx, NNSG2dCharacterData **charData, u32 heapID);
BOOL GTSApplication_SelectMon_MatchesRequirements(GTSPokemonCriteria *criteria, GTSPokemonRequirements *requirements);
void GTSApplication_SelectMon_DarkenNonMatchingMons(GTSPokemonCriteria *criteria, Sprite **unused, GTSPokemonRequirements *requirements, PokemonIcon *icons);
int GTSSelectMon_CanOfferPokemon(Party *party, PCBoxes *unused1, int boxID, int unused2);
int GTSSelectMon_GetSlotStatus(Party *party, PCBoxes *pcBoxes, int boxID, int slot);
int GTSSelectMon_InitiateTrade(GTSApplicationState *appState);
int BoxPokemon_HasUnusedRibbons(BoxPokemon *boxMon);
static BOOL BoxPokemon_FormNotInDP(BoxPokemon *boxMon);
static BOOL BoxPokemon_HeldItemNotInDP(BoxPokemon *boxMon);

extern int (*sGTSPokemonSelectScreenStates[])(GTSApplicationState *);

int GTSApplication_SelectMon_Init(GTSApplicationState *appState, int unused);

int GTSApplication_SelectMon_Main(GTSApplicationState *appState, int unused);

int GTSApplication_SelectMon_Exit(GTSApplicationState *appState, int unused);

void GTSSelectMon_InitBgLayers(BgConfig *bgConfig);

void GTSSelectMon_FreeBgLayers(BgConfig *bgConfig);

void GTSSelectMon_LoadGraphics(GTSApplicationState *appState);

extern const u16 sPokemonSlotPositions[32][2];

extern const u16 sBoxArrowPositions[2][2];

void GTSSelectMon_InitSprites(GTSApplicationState *appState);

void GTSSelectMon_FreeSprites(GTSApplicationState *appState);

void GTSSelectMon_InitWindows(GTSApplicationState *appState);

void GTSSelectMon_RemoveWindows(GTSApplicationState *appState);

void GTSSelectMon_AllocState(GTSApplicationState *appState);

void GTSSelectMon_FreeState(GTSApplicationState *appState);

int GTSSelectMon_WaitFadeIn(GTSApplicationState *appState);

extern const u8 sSlotNavigationTable[32][4];

int GTSSelectMon_HandleInput(GTSApplicationState *appState);

void GTSSelectMon_HandleCursorInput(GTSApplicationState *appState);

int GTSSelectMon_CycleBoxId(int boxId, int boxCount, int direction);

int GTSSelectMon_CreatePokemonMenu(GTSApplicationState *appState);

int GTSSelectMon_HandlePokemonMenuInput(GTSApplicationState *appState);

int GTSSelectMon_CreateTradeMenu(GTSApplicationState *appState);

int GTSSelectMon_HandleTradeMenuInput(GTSApplicationState *appState);

int GTSSelectMon_FadeAndExit(GTSApplicationState *appState);

int GTSSelectMon_CreateExitConfirmMenu(GTSApplicationState *appState);

int GTSSelectMon_HandleExitConfirm(GTSApplicationState *appState);

int GTSSelectMon_ShowBallCapsuleTradePrompt(GTSApplicationState *appState);

int GTSSelectMon_CreateTradeConfirmMenu(GTSApplicationState *appState);

int GTSSelectMon_HandleTradeConfirm(GTSApplicationState *appState);

int GTSSelectMon_InitiateTrade(GTSApplicationState *appState);

int GTSSelectMon_ShowBallCapsuleDepositPrompt(GTSApplicationState *appState);

int GTSSelectMon_CreateBallCapsuleTradeConfirmMenu(GTSApplicationState *appState);

int GTSSelectMon_HandleBallCapsuleTradeConfirm(GTSApplicationState *appState);

int GTSSelectMon_WaitForText(GTSApplicationState *appState);

int GTSSelectMon_WaitForTextAndEraseBox(GTSApplicationState *appState);

void GTSSelectMon_ShowMessage(GTSApplicationState *appState, int entryID, int renderDelay, int unused1, u16 unused2, int isConfirmWindow);

void *NARC_AllocAndUnpackBGCharacterData(NARC *narc, u32 memberIdx, NNSG2dCharacterData **charData, u32 heapID);

void GTSSelectMon_LoadPokemonIcon(int species, int form, int isEgg, int iconIndex, Sprite *sprite, NARC *narc, PokemonIcon *monIcon);

void GTSSelectMon_SetLevelCriteria(BoxPokemon *boxMon, GTSPokemonCriteria *criteria);

void GTSSelectMon_UploadMonIconsCallback(void *statePtr);

void GTSSelectMon_SetupSlot(BoxPokemon *boxMon, Sprite *iconSprite, Sprite *itemSprite, u16 *species, int iconIndex, NARC *narc, GTSPokemonCriteria *criteria, PokemonIcon *monIcon);

void GTSSelectMon_LoadBoxDisplay(GTSApplicationState *appState, int boxID);

BOOL GTSApplication_IsBoxIDParty(int boxID);

BoxPokemon *GTSApplication_GetSelectedBoxMon(Party *party, PCBoxes *pcBoxes, int boxID, int slot);

BOOL GTSSelectMon_CanOfferPokemon(Party *party, PCBoxes *unused1, int boxID, int unused2);

extern const u16 sUnusedRibbons[10];

int BoxPokemon_HasUnusedRibbons(BoxPokemon *boxMon);

BOOL BoxPokemon_FormNotInDP(BoxPokemon *boxMon);

BOOL BoxPokemon_HeldItemNotInDP(BoxPokemon *boxMon);

int GTSSelectMon_GetSlotStatus(Party *party, PCBoxes *pcBoxes, int boxID, int slot);

BOOL GTSApplication_SelectMon_MatchesRequirements(GTSPokemonCriteria *criteria, GTSPokemonRequirements *requirements)
{
    if (criteria->species != requirements->species) {
        return FALSE;
    }

    if (requirements->gender != 3) {
        if (requirements->gender != criteria->gender) {
            return FALSE;
        }
    }

    if (criteria->level == 0) {
        return FALSE;
    }

    if (requirements->level != 0) {
        if (requirements->level > criteria->level) {
            return FALSE;
        }
    }

    if (requirements->level2 != 0) {
        if (requirements->level2 < criteria->level) {
            return FALSE;
        }
    }

    return TRUE;
}

int GTSSelectMon_BoxMonMatchesRequirements(BoxPokemon *boxMon, GTSPokemonRequirements *requirements)
{
    GTSPokemonCriteria criteria;

    criteria.species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    criteria.gender = BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL) + 1;
    criteria.level = BoxPokemon_GetLevel(boxMon);

    return GTSApplication_SelectMon_MatchesRequirements(&criteria, requirements);
}

void GTSSelectMon_FillTradeListing(GTSPokemonListing *listing, GTSApplicationState *appState);

void GTSApplication_SelectMon_DarkenNonMatchingMons(GTSPokemonCriteria *criteria, Sprite **unused, GTSPokemonRequirements *requirements, PokemonIcon *icons);

BOOL Pokemon_IsHoldingMail(Pokemon *mon);
