#include "applications/pokedex/infomain_foreign.h"

#include <nitro.h>
#include <string.h>

#include "constants/versions.h"

#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/species_caught_status.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"
#include "unk_02012744.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

#define POKEDEX_TYPE_ICON_BACKGROUND_BOX_CELL 0x11
#define POKEDEX_TYPE_ICON_RESOURCE_OFFSET     4000

typedef struct PokedexEntryDisplayState {
    int *displayWorkData; // Work data pointer set from ov21_021D138C
    PokedexSortData *sortData; // Pokemon sort/listing data
    int displayPositionX; // X coordinate for display position animation
    int displayPositionY; // Y coordinate for display position animation
    const PokedexScreenManager *screenManager; // Screen manager reference
    enum AnimationMode animationMode; // Display animation mode
    int languageID; // Language constant (JAPANESE, ENGLISH, FRENCH, GERMAN, ITALIAN, SPANISH)
    int entryOffset; // Dex entry offset (0 = current entry)
} PokedexEntryDisplayState;

typedef struct PokedexEntryDisplayGraphics {
    Sprite *displayedIconSprite;
    PokedexTextData *textData;
    SpriteResource *spriteResources[MAX_SPRITE_RESOURCE_GEN4];
    SpriteTransformation transformPokemon;
    SpriteTransformation transformLabel;
} PokedexEntryDisplayGraphics;

static PokedexEntryDisplayState *AllocateState(enum HeapID heapID, PokedexApp *pokedexApp);
static PokedexGraphicData **AllocateGraphicsData(enum HeapID heapID, PokedexApp *pokedexApp);
static void FreeState(PokedexEntryDisplayState *displayState);
static void FreeGraphicsData(PokedexGraphicData **graphicsData);
static int GetNumScreenStates(void);
static int InitData(PokedexDataManager *dataMan, void *data);
static int UpdateData(PokedexDataManager *dataMan, void *data);
static int FinalizeData(PokedexDataManager *dataMan, void *data);
static int InitGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int UpdateGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int FinalizeGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static void InitBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
static BOOL UpdateBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
static void InitPositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
static BOOL UpdatePositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
static void InitPositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
static BOOL UpdatePositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
static void BlendPokemonSprite(PokedexGraphicData **graphicsData);
static void SetXluMode(PokedexEntryDisplayGraphics *graphicsStruct);
static void SetNormalMode(PokedexEntryDisplayGraphics *graphicsStruct);
static void InitPokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, int posX, int posY, int numSteps);
static BOOL UpdatePokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
static void InitLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct);
static BOOL UpdateLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
static void SetupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);
static void CleanupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID);
void RenderAllText(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);
void RenderDexEntry(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID, int entryOffset);
int LanguageMessage(int languageID);
void RenderNameNumber(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);
void RenderCategory(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);
static void CreateCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID);
static void DeleteCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct);
static Window *CreateCategoryWindow(PokedexGraphicData **graphicsData, int species, int heapID);
static void LoadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);
static void UnloadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
static void RenderEntryName(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID);
static void ConfigureLabel(PokedexGraphicData **graphicsData);
static void ShowPokemonSprite(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState);
static void HidePokemonSprite(PokedexGraphicData **graphicsData);

void InfoMainForeign_InitScreen(PokedexScreenManager *screenManager, PokedexApp *pokedexApp, enum HeapID heapID);

void InfoMainForeign_FreeScreen(PokedexScreenManager *screenManager);

void InfoMainForeign_SetDisplayPosition(PokedexScreenManager *screenManager, int posX, int posY);

void InfoMainForeign_SetAnimationMode(PokedexScreenManager *screenManager, enum AnimationMode animationMode);

int InfoMainForeign_GetScreenStateCount(PokedexScreenManager *screenManager);

BOOL InfoMainForeign_SetEntryOffset(PokedexScreenManager *screenManager, int entryOffset);

void InfoMainForeign_SetLanguage(PokedexScreenManager *screenManager, int languageID);

PokedexEntryDisplayState *AllocateState(enum HeapID heapID, PokedexApp *pokedexApp);

PokedexGraphicData **AllocateGraphicsData(enum HeapID heapID, PokedexApp *pokedexApp);

void FreeState(PokedexEntryDisplayState *displayState);

void FreeGraphicsData(PokedexGraphicData **graphicsData);

int GetNumScreenStates(void);

int InitData(PokedexDataManager *dataMan, void *data);

int UpdateData(PokedexDataManager *dataMan, void *data);

int FinalizeData(PokedexDataManager *dataMan, void *data);

int InitGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int UpdateGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int FinalizeGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void SetupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);

void CleanupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID)
{
    void *tilemapData;
    NNSG2dScreenData *screenData;

    PokedexGraphics_LoadGraphicNarcCharacterData(*graphicsData, entry_main_NCGR_lz, (*graphicsData)->bgConfig, 3, 0, 0, TRUE, heapID);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, info_main_NSCR_lz, TRUE, &screenData, heapID);
    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, 3, screenData->rawData, 0, 0, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, info_species_window_NSCR_lz, TRUE, &screenData, heapID);

    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, 3, screenData->rawData, 0, 3, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, foreign_entry_window_NSCR_lz, TRUE, &screenData, heapID);

    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, 3, screenData->rawData, 0, 16, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, foreign_summary_window_NSCR_lz, TRUE, &screenData, heapID);

    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, 3, screenData->rawData, 14, 8, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);
    Bg_ScheduleTilemapTransfer((*graphicsData)->bgConfig, 3);
}

void RenderAllText(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID)
{
    String *text = String_Init(64, heapID);
    MessageLoader *pokedexMessageBank = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x266, heapID);
    enum Species species = PokedexSort_CurrentSpecies(displayState->sortData);

    if (PokedexSort_CurrentCaughtStatus(displayState->sortData) != CS_CAUGHT) {
        species = SPECIES_NONE;
        GF_ASSERT(FALSE);
    }

    int entryID = LanguageMessage(displayState->languageID);

    MessageLoader_GetString(pokedexMessageBank, entryID, text);

    int textWidth = Font_CalcMaxLineWidth(FONT_SYSTEM, text, 0);
    textWidth /= 2;

    Text_AddPrinterWithParamsAndColor(&(*graphicsData)->window, FONT_SYSTEM, text, 184 - textWidth, 72, TEXT_SPEED_INSTANT, TEXT_COLOR(2, 1, 0), NULL);
    String_Free(text);
    MessageLoader_Free(pokedexMessageBank);

    RenderDexEntry(graphicsData, heapID, species, displayState->languageID, displayState->entryOffset);
    RenderNameNumber(graphicsData, heapID, species, displayState->languageID);
    RenderCategory(graphicsData, heapID, species, displayState->languageID);
}

void RenderDexEntry(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID, int entryOffset);

void RenderEntryName(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID);

void ConfigureLabel(PokedexGraphicData **graphicsData);

void ShowPokemonSprite(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState);

void HidePokemonSprite(PokedexGraphicData **graphicsData);

void LoadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);

void UnloadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void CreateCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID);

Window *CreateCategoryWindow(PokedexGraphicData **graphicsData, int species, int heapID);

void DeleteCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct);

void InitBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);

BOOL UpdateBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);

void InitPositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);

BOOL UpdatePositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);

void InitPositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);

BOOL UpdatePositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);

void SetXluMode(PokedexEntryDisplayGraphics *graphicsStruct);

void SetNormalMode(PokedexEntryDisplayGraphics *graphicsStruct);

void BlendPokemonSprite(PokedexGraphicData **graphicsData);

void InitPokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, int posX, int posY, int numSteps);

BOOL UpdatePokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void InitLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct);

BOOL UpdateLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

int LanguageMessage(int languageID);

void RenderNameNumber(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);

void RenderCategory(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);
