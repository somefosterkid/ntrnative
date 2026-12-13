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
void InitBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
BOOL UpdateBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
void InitPositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
BOOL UpdatePositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
void InitPositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
BOOL UpdatePositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing);
void BlendPokemonSprite(PokedexGraphicData **graphicsData);
void SetXluMode(PokedexEntryDisplayGraphics *graphicsStruct);
void SetNormalMode(PokedexEntryDisplayGraphics *graphicsStruct);
void InitPokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, int posX, int posY, int numSteps);
BOOL UpdatePokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void InitLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct);
BOOL UpdateLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void SetupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);
void CleanupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID);
void RenderAllText(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);
void RenderDexEntry(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID, int entryOffset);
int LanguageMessage(int languageID);
void RenderNameNumber(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);
void RenderCategory(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);
void CreateCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID);
void DeleteCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct);
Window *CreateCategoryWindow(PokedexGraphicData **graphicsData, int species, int heapID);
void LoadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);
void UnloadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void RenderEntryName(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID);
void ConfigureLabel(PokedexGraphicData **graphicsData);
void ShowPokemonSprite(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState);
void HidePokemonSprite(PokedexGraphicData **graphicsData);

void InfoMainForeign_InitScreen(PokedexScreenManager *screenManager, PokedexApp *pokedexApp, enum HeapID heapID);

void InfoMainForeign_FreeScreen(PokedexScreenManager *screenManager);

void InfoMainForeign_SetDisplayPosition(PokedexScreenManager *screenManager, int posX, int posY)
{
    // Set the display position coordinates for the type icon animation
    PokedexEntryDisplayState *displayState = screenManager->pageData;

    displayState->displayPositionX = posX;
    displayState->displayPositionY = posY;
}

void InfoMainForeign_SetAnimationMode(PokedexScreenManager *screenManager, enum AnimationMode animationMode)
{
    // Set which animation mode to use
    PokedexEntryDisplayState *displayState = screenManager->pageData;
    displayState->animationMode = animationMode;
}

int InfoMainForeign_GetScreenStateCount(PokedexScreenManager *screenManager)
{
    // Get the number of screen states (always returns 0 for this module)
    return 0;
}

BOOL InfoMainForeign_SetEntryOffset(PokedexScreenManager *screenManager, int entryOffset)
{
    // Set dex entry offset (0 = current entry)
    PokedexEntryDisplayState *displayState = screenManager->pageData;
    BOOL result = TRUE;

    if (entryOffset == 1) {
        entryOffset = 0;
        result = FALSE;
    }

    displayState->entryOffset = entryOffset;

    return result;
}

void InfoMainForeign_SetLanguage(PokedexScreenManager *screenManager, int languageID)
{
    // Set the language for text display in the type icon display
    PokedexEntryDisplayState *displayState = screenManager->pageData;

    displayState->languageID = languageID;
    displayState->entryOffset = 0;
}

PokedexEntryDisplayState *AllocateState(enum HeapID heapID, PokedexApp *pokedexApp)
{
    PokedexEntryDisplayState *displayState = Heap_Alloc(heapID, sizeof(PokedexEntryDisplayState));

    GF_ASSERT(displayState);
    memset(displayState, 0, sizeof(PokedexEntryDisplayState));

    displayState->displayWorkData = ov21_021D138C(pokedexApp);
    displayState->sortData = PokedexMain_GetSortData(pokedexApp);

    displayState->screenManager = ov21_021D1410(pokedexApp, 5);

    return displayState;
}

PokedexGraphicData **AllocateGraphicsData(enum HeapID heapID, PokedexApp *pokedexApp)
{
    PokedexGraphicData **graphicsData = Heap_Alloc(heapID, sizeof(PokedexGraphicData *));

    GF_ASSERT(graphicsData);
    memset(graphicsData, 0, sizeof(PokedexGraphicData *));

    *graphicsData = PokedexMain_GetGraphicData(pokedexApp);

    return graphicsData;
}

void FreeState(PokedexEntryDisplayState *displayState)
{
    GF_ASSERT(displayState);
    Heap_Free(displayState);
}

void FreeGraphicsData(PokedexGraphicData **graphicsData)
{
    GF_ASSERT(graphicsData);
    Heap_Free(graphicsData);
}

int GetNumScreenStates(void)
{
    return 0;
}

int InitData(PokedexDataManager *dataMan, void *data)
{
    return TRUE;
}

int UpdateData(PokedexDataManager *dataMan, void *data)
{
    if (dataMan->exit == TRUE) {
        return TRUE;
    }

    if (dataMan->unchanged == TRUE) {
        return FALSE;
    }

    return FALSE;
}

int FinalizeData(PokedexDataManager *dataMan, void *data)
{
    return TRUE;
}

int InitGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const PokedexEntryDisplayState *displayState = data;
    PokedexGraphicData **graphicsData = graphics;
    PokedexEntryDisplayGraphics *graphicsStruct = graphicsMan->pageGraphics;
    BOOL animationComplete;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(PokedexEntryDisplayGraphics));
        memset(graphicsMan->pageGraphics, 0, sizeof(PokedexEntryDisplayGraphics));
        graphicsMan->state++;
        break;
    case 1:
        SetupGraphics(graphicsStruct, graphicsData, displayState, graphicsMan->heapID);

        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            InitPositionBlendMode(graphicsStruct, graphicsData, displayState, 1);
            break;
        case ANIM_BLEND:
            InitBlendMode(graphicsStruct, graphicsData, displayState, 1);
            break;
        case ANIM_POSITION:
            InitPositionMode(graphicsStruct, graphicsData, displayState, 1);
            break;
        }

        graphicsMan->state++;
        break;

    case 2:
        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            animationComplete = UpdatePositionBlendMode(graphicsStruct, graphicsData, displayState, 1);
            break;
        case ANIM_BLEND:
            animationComplete = UpdateBlendMode(graphicsStruct, graphicsData, displayState, 1);
            break;
        case ANIM_POSITION:
            animationComplete = UpdatePositionMode(graphicsStruct, graphicsData, displayState, 1);
            break;
        }

        if (animationComplete) {
            graphicsMan->state++;
        }
        break;
    case 3:
        G2_BlendNone();
        return TRUE;
    default:
        break;
    }

    return FALSE;
}

int UpdateGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    return FALSE;
}

int FinalizeGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const PokedexEntryDisplayState *displayState = data;
    PokedexGraphicData **graphicsData = graphics;
    PokedexEntryDisplayGraphics *graphicsStruct = graphicsMan->pageGraphics;
    BOOL animationComplete;

    switch (graphicsMan->state) {
    case 0:
        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            InitPositionBlendMode(graphicsStruct, graphicsData, displayState, 0);
            break;
        case ANIM_BLEND:
            InitBlendMode(graphicsStruct, graphicsData, displayState, 0);
            break;
        case ANIM_POSITION:
            InitPositionMode(graphicsStruct, graphicsData, displayState, 0);
            break;
        }

        graphicsMan->state++;
        break;
    case 1:
        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            animationComplete = UpdatePositionBlendMode(graphicsStruct, graphicsData, displayState, 0);
            break;
        case ANIM_BLEND:
            animationComplete = UpdateBlendMode(graphicsStruct, graphicsData, displayState, 0);
            break;
        case ANIM_POSITION:
            animationComplete = UpdatePositionMode(graphicsStruct, graphicsData, displayState, 0);
            break;
        }

        if (animationComplete) {
            graphicsMan->state++;
        }
        break;
    case 2:
        CleanupGraphics(graphicsStruct, graphicsData);
        graphicsMan->state++;
        break;

    case 3:
        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->state++;
        break;
    case 4:
        return 1;
    default:
        break;
    }

    return 0;
}

void SetupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID)
{
    RenderEntryName(graphicsData, displayState, heapID);
    ShowPokemonSprite(graphicsData, displayState);
    LoadTypeIconSprites(graphicsStruct, graphicsData, heapID);
    CreateCategoryBox(graphicsStruct, graphicsData, displayState, heapID);
    LoadBackground(graphicsData, heapID);
    RenderAllText(graphicsData, displayState, heapID);
}

void CleanupGraphics(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData)
{
    DeleteCategoryBox(graphicsStruct);
    Window_FillTilemap(&(*graphicsData)->window, 0);

    UnloadTypeIconSprites(graphicsStruct, graphicsData);
    Bg_ClearTilemap((*graphicsData)->bgConfig, BG_LAYER_MAIN_1);
}

void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID);

void RenderAllText(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);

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
