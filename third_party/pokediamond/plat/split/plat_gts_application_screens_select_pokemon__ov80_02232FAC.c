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

BOOL GTSApplication_IsBoxIDParty(int boxID)
{
    return boxID == MAX_PC_BOXES;
}

BoxPokemon *GTSApplication_GetSelectedBoxMon(Party *party, PCBoxes *pcBoxes, int boxID, int slot)
{
    if (GTSApplication_IsBoxIDParty(boxID)) {
        if (slot > (Party_GetCurrentCount(party) - 1)) {
            return NULL;
        }

        return Pokemon_GetBoxPokemon(Party_GetPokemonBySlotIndex(party, slot));
    }

    return PCBoxes_GetBoxMonAt(pcBoxes, boxID, slot);
}

BOOL GTSSelectMon_CanOfferPokemon(Party *party, PCBoxes *unused1, int boxID, int unused2)
{
    if (GTSApplication_IsBoxIDParty(boxID)) {
        if (Party_GetCurrentCount(party) < 2) { // BUG? includes eggs, so a party of [valid mon, egg] passes the < 2 guard. The last non-egg PokÃ©mon can be deposited, leaving only an egg.
            return FALSE;
        }
    }

    return TRUE;
}

extern const u16 sUnusedRibbons[10];

int BoxPokemon_HasUnusedRibbons(BoxPokemon *boxMon)
{
    int count = 0;
    int reencrypt = BoxPokemon_EnterDecryptionContext(boxMon);

    for (int i = 0; i < SNELEMS(sUnusedRibbons); i++) {
        count += BoxPokemon_GetValue(boxMon, sUnusedRibbons[i], NULL);
    }

    BoxPokemon_ExitDecryptionContext(boxMon, reencrypt);

    if (count) {
        return TRUE;
    }

    return FALSE;
}

BOOL BoxPokemon_FormNotInDP(BoxPokemon *boxMon);

BOOL BoxPokemon_HeldItemNotInDP(BoxPokemon *boxMon);

int GTSSelectMon_GetSlotStatus(Party *party, PCBoxes *pcBoxes, int boxID, int slot);

BOOL GTSApplication_SelectMon_MatchesRequirements(GTSPokemonCriteria *criteria, GTSPokemonRequirements *requirements);

int GTSSelectMon_BoxMonMatchesRequirements(BoxPokemon *boxMon, GTSPokemonRequirements *requirements);

void GTSSelectMon_FillTradeListing(GTSPokemonListing *listing, GTSApplicationState *appState);

void GTSApplication_SelectMon_DarkenNonMatchingMons(GTSPokemonCriteria *criteria, Sprite **unused, GTSPokemonRequirements *requirements, PokemonIcon *icons);

BOOL Pokemon_IsHoldingMail(Pokemon *mon);
