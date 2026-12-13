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

void LoadBackground(PokedexGraphicData **graphicsData, enum HeapID heapID);

void RenderAllText(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, enum HeapID heapID);

void RenderDexEntry(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID, int entryOffset)
{
    String *entryText = PokedexText_DexEntry(species, languageID, entryOffset, heapID);
    u32 textWidth = Font_CalcMaxLineWidth(FONT_SYSTEM, entryText, 0);
    u32 xPos = (textWidth < 240) ? 128 - textWidth / 2 : 8;

    Text_AddPrinterWithParamsAndColor(&(*graphicsData)->window, FONT_SYSTEM, entryText, xPos, 136, TEXT_SPEED_INSTANT, TEXT_COLOR(2, 1, 0), NULL);
    PokedexText_Free(entryText);
}

void RenderEntryName(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID)
{
    PokedexMain_EntryNameNumber(*graphicsData, displayState->sortData, heapID, PokedexSort_CurrentStatusIndex(displayState->sortData), (172 * FX32_ONE), (32 * FX32_ONE));
    PokedexGraphics_SetSpeciesLabelPriority(*graphicsData, 0);
}

void ConfigureLabel(PokedexGraphicData **graphicsData)
{
    PokedexGraphics_SetPokedexSpeciesLabelDraw(*graphicsData, 0);
    PokedexGraphics_SetSpeciesLabelGXOamMode(*graphicsData, GX_OAM_MODE_NORMAL);
}

void ShowPokemonSprite(PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState)
{
    PokemonSprite *pokemonSprite = PokemonGraphics_GetPokemonChar(*graphicsData);
    enum Species species = PokedexSort_CurrentSpecies(displayState->sortData);

    PokedexMain_DisplayPokemonSprite(*graphicsData, displayState->sortData, species, 2, 48, 72);
    PokemonSprite_SetAttribute(pokemonSprite, MON_SPRITE_HIDE, 0);
}

void HidePokemonSprite(PokedexGraphicData **graphicsData)
{
    PokemonSprite *pokemonSprite = PokemonGraphics_GetPokemonChar(*graphicsData);

    PokemonSprite_SetAttribute(pokemonSprite, MON_SPRITE_HIDE, 1);
    PokemonSprite_ClearFade(pokemonSprite);
}

void LoadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, int heapID)
{
    PokedexGraphicData *pokedexGraphicData = *graphicsData;
    NARC *narc = PokedexGraphics_GetNARC(*graphicsData);

    graphicsStruct->spriteResources[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTilesFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], narc, type_icons_NCGR_lz, TRUE, type_icons_NCGR_lz + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEnd(graphicsStruct->spriteResources[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(graphicsStruct->spriteResources[SPRITE_RESOURCE_CHAR]);

    graphicsStruct->spriteResources[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPaletteFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], narc, type_icons_NCLR, FALSE, type_icons_NCLR + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, NNS_G2D_VRAM_TYPE_2DMAIN, 5, heapID);

    SpriteTransfer_RequestPlttFreeSpace(graphicsStruct->spriteResources[SPRITE_RESOURCE_PLTT]);
    SpriteResource_ReleaseData(graphicsStruct->spriteResources[SPRITE_RESOURCE_PLTT]);

    graphicsStruct->spriteResources[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_AddFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], narc, type_icons_cell_NCER_lz, TRUE, type_icons_cell_NCER_lz + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, SPRITE_RESOURCE_CELL, heapID);
    graphicsStruct->spriteResources[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_AddFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], narc, type_icons_anim_NANR_lz, TRUE, type_icons_anim_NANR_lz + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, SPRITE_RESOURCE_ANIM, heapID);
}

void UnloadTypeIconSprites(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData)
{
    PokedexGraphicData *pokedexGraphicData = *graphicsData;

    SpriteTransfer_ResetCharTransfer(graphicsStruct->spriteResources[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(graphicsStruct->spriteResources[SPRITE_RESOURCE_PLTT]);

    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], graphicsStruct->spriteResources[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], graphicsStruct->spriteResources[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], graphicsStruct->spriteResources[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], graphicsStruct->spriteResources[SPRITE_RESOURCE_ANIM]);
}

void CreateCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, int heapID)
{
    SpriteResourcesHeader spriteResourcesHeader;
    SpriteListTemplate spriteListTemplate;
    PokedexGraphicData *graphicData = *graphicsData;
    enum Species species = PokedexSort_CurrentSpecies(displayState->sortData);
    Window *categoryWindow;
    PokedexDisplayBox displayBox;
    SpriteResource *labelSpriteResource;

    SpriteResourcesHeader_Init(&spriteResourcesHeader, type_icons_NCGR_lz + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, type_icons_NCLR + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, type_icons_cell_NCER_lz + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, type_icons_anim_NANR_lz + POKEDEX_TYPE_ICON_RESOURCE_OFFSET, 0xffffffff, 0xffffffff, FALSE, 0, graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], graphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    spriteListTemplate.list = graphicData->spriteList;
    spriteListTemplate.resourceData = &spriteResourcesHeader;
    spriteListTemplate.priority = 32;
    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteListTemplate.heapID = heapID;
    spriteListTemplate.position.x = (192 * FX32_ONE);
    spriteListTemplate.position.y = (52 * FX32_ONE);

    graphicsStruct->displayedIconSprite = SpriteList_Add(&spriteListTemplate);

    Sprite_SetAnim(graphicsStruct->displayedIconSprite, POKEDEX_TYPE_ICON_BACKGROUND_BOX_CELL);

    if (PokedexSort_CurrentCaughtStatus(displayState->sortData) != CS_CAUGHT) {
        species = SPECIES_NONE;
    }

    categoryWindow = CreateCategoryWindow(graphicsData, species, heapID);
    labelSpriteResource = PokedexGraphics_GetSpeciesLabelSpriteResource(*graphicsData, 1);

    displayBox.textMan = (*graphicsData)->textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(labelSpriteResource, NULL);
    displayBox.sprite = graphicsStruct->displayedIconSprite;
    displayBox.x = -78;
    displayBox.y = -8;
    displayBox.spriteResourcePriority = 0;
    displayBox.spriteListPriority = 32 - 1;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    displayBox.heapID = heapID;
    displayBox.window = categoryWindow;

    graphicsStruct->textData = PokedexTextManager_NextTextData(&displayBox);

    PokedexTextManager_FreeWindow(categoryWindow);
}

Window *CreateCategoryWindow(PokedexGraphicData **graphicsData, int species, int heapID)
{
    Window *window = PokedexTextManager_NewWindow((*graphicsData)->textMan, 18, 2);
    String *categoryText = PokedexText_Category(species, GAME_LANGUAGE, heapID);

    {
        u32 textWidth = Font_CalcStringWidth(FONT_SUBSCREEN, categoryText, 0);
        u32 xOffset = (textWidth < 136) ? (136 - textWidth) / 2 : 0;
        PokedexTextManager_DisplayString((*graphicsData)->textMan, window, categoryText, xOffset, 0);
    }

    PokedexText_Free(categoryText);

    return window;
}

void DeleteCategoryBox(PokedexEntryDisplayGraphics *graphicsStruct)
{
    Sprite_Delete(graphicsStruct->displayedIconSprite);
    graphicsStruct->displayedIconSprite = NULL;
    PokedexTextManager_FreeTextData(graphicsStruct->textData);
}

void InitBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing)
{
    PokedexGraphics_SetSpeciesLabelGXOamMode(*graphicsData, GX_OAM_MODE_XLU);
    SetXluMode(graphicsStruct);

    if (ov21_021E2A54(displayState->screenManager)) {
        if (isInitializing) {
            PokedexGraphics_InitBlendTransition(&(*graphicsData)->blendMain, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0);
        } else {
            PokedexGraphics_InitBlendTransition(&(*graphicsData)->blendMain, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0);
        }
    }

    BlendPokemonSprite(graphicsData);
}

BOOL UpdateBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing)
{
    BOOL transitionComplete;

    if (ov21_021E2A54(displayState->screenManager)) {
        transitionComplete = PokedexGraphics_TakeBlendTransitionStep(&(*graphicsData)->blendMain);
    } else {
        transitionComplete = PokedexGraphics_BlendTransitionComplete(&(*graphicsData)->blendMain);
    }

    if (transitionComplete == TRUE) {
        if (isInitializing == TRUE) {
            SetNormalMode(graphicsStruct);
            PokedexGraphics_SetSpeciesLabelGXOamMode(*graphicsData, GX_OAM_MODE_NORMAL);
        } else {
            HidePokemonSprite(graphicsData);
            ConfigureLabel(graphicsData);
        }
    } else {
        BlendPokemonSprite(graphicsData);
    }

    return transitionComplete;
}

void InitPositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing)
{
    SetXluMode(graphicsStruct);

    if (isInitializing == FALSE) {
        InitPokemonTransform(graphicsStruct, displayState->displayPositionX, displayState->displayPositionY, 4);
        InitLabelTransform(graphicsStruct);
    }

    if (ov21_021E2A54(displayState->screenManager)) {
        if (isInitializing) {
            PokedexGraphics_InitBlendTransition(&(*graphicsData)->blendMain, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        } else {
            PokedexGraphics_InitBlendTransition(&(*graphicsData)->blendMain, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        }
    }
}

BOOL UpdatePositionBlendMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing)
{
    BOOL transitionsComplete[3];
    int i;

    if (isInitializing == FALSE) {
        transitionsComplete[0] = UpdatePokemonTransform(graphicsStruct, graphicsData);

        transitionsComplete[1] = UpdateLabelTransform(graphicsStruct, graphicsData);
    } else {
        transitionsComplete[0] = TRUE;
        transitionsComplete[1] = TRUE;
    }

    if (ov21_021E2A54(displayState->screenManager)) {
        transitionsComplete[2] = PokedexGraphics_TakeBlendTransitionStep(&(*graphicsData)->blendMain);
    } else {
        transitionsComplete[2] = PokedexGraphics_BlendTransitionComplete(&(*graphicsData)->blendMain);
    }

    for (i = 0; i < 3; i++) {
        if (transitionsComplete[i] == FALSE) {
            break;
        }
    }

    if (i == 3) {
        if (isInitializing == TRUE) {
            SetNormalMode(graphicsStruct);
        }

        return TRUE;
    }

    return FALSE;
}

void InitPositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing)
{
    SetXluMode(graphicsStruct);
    PokedexGraphics_SetSpeciesLabelGXOamMode(*graphicsData, GX_OAM_MODE_XLU);

    if (isInitializing == FALSE) {
        InitPokemonTransform(graphicsStruct, displayState->displayPositionX, displayState->displayPositionY, 1);
    }

    if (ov21_021E2A54(displayState->screenManager)) {
        if (isInitializing) {
            PokedexGraphics_InitBlendTransition(&(*graphicsData)->blendMain, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        } else {
            PokedexGraphics_InitBlendTransition(&(*graphicsData)->blendMain, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        }
    }
}

BOOL UpdatePositionMode(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData, const PokedexEntryDisplayState *displayState, BOOL isInitializing)
{
    BOOL transformComplete[2];
    int i;

    if (isInitializing == FALSE) {
        transformComplete[0] = UpdatePokemonTransform(graphicsStruct, graphicsData);
    } else {
        transformComplete[0] = TRUE;
    }

    if (ov21_021E2A54(displayState->screenManager)) {
        transformComplete[1] = PokedexGraphics_TakeBlendTransitionStep(&(*graphicsData)->blendMain);
    } else {
        transformComplete[1] = PokedexGraphics_BlendTransitionComplete(&(*graphicsData)->blendMain);
    }

    for (i = 0; i < 2; i++) {
        if (transformComplete[i] == FALSE) {
            break;
        }
    }

    if (i == 2) {
        if (isInitializing == TRUE) {
            SetNormalMode(graphicsStruct);
            PokedexGraphics_SetSpeciesLabelGXOamMode(*graphicsData, GX_OAM_MODE_NORMAL);
        } else {
            ConfigureLabel(graphicsData);
        }

        return TRUE;
    }

    return FALSE;
}

void SetXluMode(PokedexEntryDisplayGraphics *graphicsStruct)
{
    Sprite_SetExplicitOAMMode(graphicsStruct->displayedIconSprite, GX_OAM_MODE_XLU);
    sub_02012AF0(graphicsStruct->textData->fontOAM, GX_OAM_MODE_XLU);
}

void SetNormalMode(PokedexEntryDisplayGraphics *graphicsStruct)
{
    Sprite_SetExplicitOAMMode(graphicsStruct->displayedIconSprite, GX_OAM_MODE_NORMAL);
    sub_02012AF0(graphicsStruct->textData->fontOAM, GX_OAM_MODE_NORMAL);
}

void BlendPokemonSprite(PokedexGraphicData **graphicsData)
{
    PokedexGraphics_BlendPokemonChar(*graphicsData, &(*graphicsData)->blendMain);
}

void InitPokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, int posX, int posY, int numSteps)
{
    PokedexGraphics_InitTransformation(&graphicsStruct->transformPokemon, 48, posX, 72, posY, numSteps);
}

BOOL UpdatePokemonTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData)
{
    BOOL transformComplete = PokedexGraphics_TakeTransformStep(&graphicsStruct->transformPokemon);
    PokemonGraphics_SetCharCenterXY(*graphicsData, graphicsStruct->transformPokemon.currentX, graphicsStruct->transformPokemon.currentY);

    return transformComplete;
}

void InitLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct)
{
    PokedexGraphics_InitTransformation(&graphicsStruct->transformLabel, 172, 170, 32, 82, 4);
}

BOOL UpdateLabelTransform(PokedexEntryDisplayGraphics *graphicsStruct, PokedexGraphicData **graphicsData)
{
    BOOL transformComplete = PokedexGraphics_TakeTransformStep(&graphicsStruct->transformLabel);
    ov21_021D1848(*graphicsData, graphicsStruct->transformLabel.currentX, graphicsStruct->transformLabel.currentY);

    return transformComplete;
}

int LanguageMessage(int languageID);

void RenderNameNumber(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);

void RenderCategory(PokedexGraphicData **graphicsData, int heapID, enum Species species, int languageID);
