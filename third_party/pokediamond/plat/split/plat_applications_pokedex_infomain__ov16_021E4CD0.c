#include "applications/pokedex/infomain.h"

#include <nitro.h>
#include <string.h>

#include "generated/pokemon_types.h"

#include "applications/pokedex/footprint.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_text.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/species_caught_status.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pokedex_data_index.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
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
#define STRING_BUFFER_SIZE                    64

enum InfoMainGraphicsSpriteIndex {
    INFOMAIN_SPRITE_FOOTPRINT = 0, // Footprint sprite
    INFOMAIN_SPRITE_TYPE_ICON_1 = 1, // Type icon sprite 1
    INFOMAIN_SPRITE_TYPE_ICON_2 = 2, // Type icon sprite 2
    INFOMAIN_SPRITE_MAX = 3, // Maximum number of sprites
};

typedef struct InfoMainGraphics {
    Sprite *footprintAndTypeSprites[INFOMAIN_SPRITE_MAX];
    Sprite *categoryBoxSprite;
    PokedexTextData *categoryTextData;
    SpriteResource *typeIconResources[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResource *footprintResources[MAX_SPRITE_RESOURCE_GEN4];
    SpriteTransformation transformPokemon;
    SpriteTransformation transformLabel;
} InfoMainGraphics;

InfoMainState *AllocateState(enum HeapID heapID, PokedexApp *pokedexApp);
PokedexGraphicData **AllocateGraphicsData(enum HeapID heapID, PokedexApp *pokedexApp);
void FreeState(InfoMainState *displayState);
void FreeGraphicsData(PokedexGraphicData **graphicsData);
int GetNumScreenStates(void);
int InitData(PokedexDataManager *dataMan, void *data);
int UpdateData(PokedexDataManager *dataMan, void *data);
int FinalizeData(PokedexDataManager *dataMan, void *data);
int InitGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int UpdateGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int FinalizeGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void InitBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);
BOOL UpdateBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);
void InitPositionBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);
BOOL UpdatePositionBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);
void InitPositionMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);
BOOL UpdatePositionMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);
void BlendPokemonSprite(PokedexGraphicData **graphicsData);
void SetXluMode(InfoMainGraphics *graphicsStruct);
void SetNormalMode(InfoMainGraphics *graphicsStruct);
void InitPokemonTransform(InfoMainGraphics *graphicsStruct, int posX, int posY, int numSteps);
BOOL UpdatePokemonTransform(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void InitLabelTransform(InfoMainGraphics *graphicsStruct);
BOOL UpdateLabelTransform(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void SetupGraphics(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, enum HeapID heapID);
void CleanupGraphics(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID);
void RenderAllText(PokedexGraphicData **graphicsData, const InfoMainState *displayState, enum HeapID heapID);
void RenderHeight(Window *window, enum HeapID heapID, int species, u32 textColor);
void RenderWeight(Window *window, enum HeapID heapID, int species, u32 textColor);
void RenderDexEntry(Window *window, enum HeapID heapID, int species, int entryOffset, u32 textColor);
void CreateFootprintSprite(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);
void DeleteFootprintSprite(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void LoadFootprintResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID, int footprintSpecies);
void UnloadFootprintResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void CreateFootprintSpriteFromResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);
void DeleteFootprintSpriteInstance(InfoMainGraphics *graphicsStruct);
void RenderEntryName(PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);
void ConfigureLabel(PokedexGraphicData **graphicsData);
void ShowPokemonSprite(PokedexGraphicData **graphicsData, const InfoMainState *displayState);
void HidePokemonSprite(PokedexGraphicData **graphicsData);
void LoadTypeIconResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);
void UnloadTypeIconResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
void CreateTypeIconSprites(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);
void DeleteTypeIconSprites(InfoMainGraphics *graphicsStruct);
void CreateCategoryBox(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);
void DeleteCategoryBox(InfoMainGraphics *graphicsStruct);

void InfoMain_InitScreen(PokedexScreenManager *screenManager, PokedexApp *pokedexApp, enum HeapID heapID);

void InfoMain_FreeScreen(PokedexScreenManager *screenManager);

// Compatibility stub for InfoMainForeign_SetDisplayPosition. Main screen doesn't support position animations.
BOOL InfoMain_SetDisplayPosition(InfoMainState *displayState, int unused);

BOOL InfoMain_SetEntryOffset(InfoMainState *displayState, int entryOffset);

InfoMainState *AllocateState(enum HeapID heapID, PokedexApp *pokedexApp);

PokedexGraphicData **AllocateGraphicsData(enum HeapID heapID, PokedexApp *pokedexApp);

void FreeState(InfoMainState *displayState);

void FreeGraphicsData(PokedexGraphicData **graphicsData);

int GetNumScreenStates(void);

int InitData(PokedexDataManager *dataMan, void *data);

int UpdateData(PokedexDataManager *dataMan, void *data);

int FinalizeData(PokedexDataManager *dataMan, void *data)
{
    Sound_StopPokemonCries(0);
    return TRUE;
}

int InitGraphics(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const InfoMainState *displayState = data;
    PokedexGraphicData **graphicsData = graphics;
    InfoMainGraphics *graphicsStruct = graphicsMan->pageGraphics;
    BOOL animationComplete;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(InfoMainGraphics));
        memset(graphicsMan->pageGraphics, 0, sizeof(InfoMainGraphics));
        graphicsMan->state++;
        break;
    case 1:
        SetupGraphics(graphicsStruct, graphicsData, displayState, graphicsMan->heapID);

        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            InitPositionBlendMode(graphicsStruct, graphicsData, displayState, TRUE);
            break;
        case ANIM_BLEND:
            InitBlendMode(graphicsStruct, graphicsData, displayState, TRUE);
            break;
        case ANIM_POSITION:
            InitPositionMode(graphicsStruct, graphicsData, displayState, TRUE);
            break;
        }

        graphicsMan->state++;
        break;
    case 2:
        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            animationComplete = UpdatePositionBlendMode(graphicsStruct, graphicsData, displayState, TRUE);
            break;
        case ANIM_BLEND:
            animationComplete = UpdateBlendMode(graphicsStruct, graphicsData, displayState, TRUE);
            break;
        case ANIM_POSITION:
            animationComplete = UpdatePositionMode(graphicsStruct, graphicsData, displayState, TRUE);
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
    const InfoMainState *displayState = data;
    PokedexGraphicData **graphicsData = graphics;
    InfoMainGraphics *graphicsStruct = graphicsMan->pageGraphics;
    BOOL animationComplete;

    switch (graphicsMan->state) {
    case 0:
        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            InitPositionBlendMode(graphicsStruct, graphicsData, displayState, FALSE);
            break;
        case ANIM_BLEND:
            InitBlendMode(graphicsStruct, graphicsData, displayState, FALSE);
            break;
        case ANIM_POSITION:
            InitPositionMode(graphicsStruct, graphicsData, displayState, FALSE);
            break;
        }

        graphicsMan->state++;
        break;
    case 1:
        switch (displayState->animationMode) {
        case ANIM_POSITION_BLEND:
            animationComplete = UpdatePositionBlendMode(graphicsStruct, graphicsData, displayState, FALSE);
            break;
        case ANIM_BLEND:
            animationComplete = UpdateBlendMode(graphicsStruct, graphicsData, displayState, FALSE);
            break;
        case ANIM_POSITION:
            animationComplete = UpdatePositionMode(graphicsStruct, graphicsData, displayState, FALSE);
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
        return TRUE;
    default:
        break;
    }

    return FALSE;
}

void SetupGraphics(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, enum HeapID heapID)
{
    RenderEntryName(graphicsData, displayState, heapID);
    ShowPokemonSprite(graphicsData, displayState);
    LoadTypeIconResources(graphicsStruct, graphicsData, heapID);
    CreateCategoryBox(graphicsStruct, graphicsData, displayState, heapID);
    LoadBackground(graphicsData, heapID);
    RenderAllText(graphicsData, displayState, heapID);

    if (PokedexSort_CurrentCaughtStatus(displayState->sortData) == CS_CAUGHT) {
        CreateFootprintSprite(graphicsStruct, graphicsData, displayState, heapID);
        CreateTypeIconSprites(graphicsStruct, graphicsData, displayState, heapID);
    }
}

void CleanupGraphics(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData)
{
    DeleteCategoryBox(graphicsStruct);

    Window_FillTilemap(&(*graphicsData)->window, 0);

    DeleteFootprintSprite(graphicsStruct, graphicsData);
    DeleteTypeIconSprites(graphicsStruct);
    UnloadTypeIconResources(graphicsStruct, graphicsData);

    Bg_ClearTilemap((*graphicsData)->bgConfig, BG_LAYER_MAIN_1);
}

void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID)
{
    void *tilemapData;
    NNSG2dScreenData *screenData;

    PokedexGraphics_LoadGraphicNarcCharacterData(*graphicsData, entry_main_NCGR_lz, (*graphicsData)->bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, heapID);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, info_main_NSCR_lz, TRUE, &screenData, heapID);
    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, BG_LAYER_MAIN_3, screenData->rawData, 0, 0, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, info_species_window_NSCR_lz, TRUE, &screenData, heapID);
    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, BG_LAYER_MAIN_3, screenData->rawData, 0, 3, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, info_footprint_window_NSCR_lz, TRUE, &screenData, heapID);
    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, BG_LAYER_MAIN_3, screenData->rawData, 12, 8, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);

    tilemapData = PokedexGraphics_GetGraphicNarcTilemapData(*graphicsData, info_entry_window_NSCR_lz, TRUE, &screenData, heapID);
    Bg_LoadToTilemapRect((*graphicsData)->bgConfig, BG_LAYER_MAIN_3, screenData->rawData, 0, 16, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemapData);
    Bg_ScheduleTilemapTransfer((*graphicsData)->bgConfig, BG_LAYER_MAIN_3);
}

void RenderAllText(PokedexGraphicData **graphicsData, const InfoMainState *displayState, enum HeapID heapID)
{
    int species = PokedexSort_CurrentSpecies(displayState->sortData);

    if (PokedexSort_CurrentCaughtStatus(displayState->sortData) != CS_CAUGHT) {
        species = SPECIES_NONE;
    }

    InfoMain_RenderHeightWeightEntry(&(*graphicsData)->window, species, heapID, displayState->entryOffset, TEXT_COLOR(2, 1, 0));
}

void InfoMain_RenderHeightWeightEntry(Window *window, int species, enum HeapID heapID, int entryOffset, u32 textColor);

void RenderHeight(Window *window, enum HeapID heapID, int species, u32 textColor);

void RenderWeight(Window *window, enum HeapID heapID, int species, u32 textColor);

void RenderDexEntry(Window *window, enum HeapID heapID, int species, int entryOffset, u32 textColor);

void CreateFootprintSprite(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);

void DeleteFootprintSprite(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void LoadFootprintResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID, int footprintSpecies);

void UnloadFootprintResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void CreateFootprintSpriteFromResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);

void DeleteFootprintSpriteInstance(InfoMainGraphics *graphicsStruct);

void RenderEntryName(PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);

void ConfigureLabel(PokedexGraphicData **graphicsData);

void ShowPokemonSprite(PokedexGraphicData **graphicsData, const InfoMainState *displayState);

void HidePokemonSprite(PokedexGraphicData **graphicsData);

void LoadTypeIconResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID);

void UnloadTypeIconResources(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void CreateTypeIconSprites(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);

// This maps the type to an animation ID used in the Pokedex graphics. See zukan.narc -> files type_icons_cell_NCER_lz, type_icons_anim_NANR_lz, type_icons_NCGR_lz
int PokedexGraphics_GetAnimIDfromType(int monType);

void DeleteTypeIconSprites(InfoMainGraphics *graphicsStruct);

void CreateCategoryBox(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, int heapID);

Window *InfoMain_CreateCategoryWindow(PokedexTextManager *textMan, enum Species species, enum HeapID heapID);

void DeleteCategoryBox(InfoMainGraphics *graphicsStruct);

void InitBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);

BOOL UpdateBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);

void InitPositionBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);

BOOL UpdatePositionBlendMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);

void InitPositionMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);

BOOL UpdatePositionMode(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const InfoMainState *displayState, BOOL isInitializing);

void SetXluMode(InfoMainGraphics *graphicsStruct);

void SetNormalMode(InfoMainGraphics *graphicsStruct);

void BlendPokemonSprite(PokedexGraphicData **graphicsData);

void InitPokemonTransform(InfoMainGraphics *graphicsStruct, int posX, int posY, int numSteps);

BOOL UpdatePokemonTransform(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);

void InitLabelTransform(InfoMainGraphics *graphicsStruct);

BOOL UpdateLabelTransform(InfoMainGraphics *graphicsStruct, PokedexGraphicData **graphicsData);
