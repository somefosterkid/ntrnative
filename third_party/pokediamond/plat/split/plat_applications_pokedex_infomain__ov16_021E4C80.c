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

// D/P cry player: no form argument
u32 sub_020056AC(u32 param0, u16 param1, s32 param2, s32 param3, enum HeapID heapID);

int UpdateData(PokedexDataManager *dataMan, void *data)
{
    InfoMainState *displayState = data;

    if (dataMan->exit == TRUE) {
        return TRUE;
    }

    if (dataMan->unchanged == TRUE) {
        return FALSE;
    }

    switch (dataMan->state) {
    case 0:
        if (displayState->playCry == TRUE) {
            // The pan, volume, and heapID parameters are unused by the sound system's code path, which is why their values are set to 0x1ff
            sub_020056AC(POKECRY_POKEDEX, PokedexSort_CurrentSpecies(displayState->sortData), 0x1ff, 0x1ff, 0x1ff);
            displayState->playCry = FALSE;
        }

        dataMan->state++;
        break;
    default:
        break;
    }

    return FALSE;
}
