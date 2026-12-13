#include "applications/pokedex/pokedex_graphics.h"

#include <string.h>

#include "bg_window.h"
#include "font.h"
#include "gx_layers.h"
#include "pokemon.h"
#include "software_sprite.h"
#include "sprite_transfer.h"
#include "sys_task.h"
#include "unk_02012744.h"

#include "res/graphics/pokedex/zukan.naix"

void InitBackgrounds(BgConfig *bgConfig, enum HeapID heapID);
static void FreeBackgrounds(BgConfig *bgConfig);
static void InitWindow(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
static void FreeWindow(PokedexGraphicData *pokedexGraphicData);
static void NewPokemonSprite(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
static void FreePokemonSprite(PokedexGraphicData *pokedexGraphicData);
static void InitSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
static void FreeSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData);
static void InitSpeciesLabel(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
static void FreeSpeciesLabel(PokedexGraphicData *pokedexGraphicData);
static void InitCursorGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
static void FreeCursorGraphics(PokedexGraphicData *pokedexGraphicData);
static void InitCursor(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
static void FreeCursor(PokedexGraphicData *pokedexGraphicData);
static void StartCursorPulse(PokedexGraphicData *pokedexGraphicData);
static void EndCursorPulse(PokedexGraphicData *pokedexGraphicData);
static void PulseCursor(SysTask *sysTask, void *data);
static void SetCursorSpritePos(PokedexCursorGraphics *pokedexCursorGraphics, int x, int y, int width, int height);
static void StartCursorTransform(PokedexGraphicData *pokedexGraphicData);
static void EndCursorTransform(PokedexGraphicData *pokedexGraphicData);
static void InsitigateCursorTransformation(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height);
static void TransformCursor(SysTask *sysTask, void *data);

void PokedexGraphics_Init(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void PokedexGraphics_Free(PokedexGraphicData *pokedexGraphicData);

void PokemonGraphics_UpdateSprites(PokedexGraphicData *pokedexGraphicData);

void PokemonGraphics_UpdateCharAndPltt(PokedexGraphicData *pokedexGraphicData);

void PokemonGraphics_SetCharCenterXY(PokedexGraphicData *pokedexGraphicData, int x, int y);

PokemonSprite *PokemonGraphics_GetPokemonChar(const PokedexGraphicData *pokedexGraphicData);

void PokedexGraphics_SetPokemonCharHide(const PokedexGraphicData *pokedexGraphicData, BOOL unhidden);

void PokedexGraphics_LoadPokemonSprite(PokedexGraphicData *pokedexGraphicData, enum Species species, int gender, int face, int shiny, u8 form, u32 personality, int x, int y, int spriteIndex);

void PokemonGraphics_SetSpriteCenterXY(PokedexGraphicData *pokedexGraphicData, int x, int y, int spriteIndex);

void PokemonGraphics_GetSpriteCenterXY(PokedexGraphicData *pokedexGraphicData, int *x, int *y, int spriteIndex);

PokemonSprite *PokedexGraphics_GetPokemonSprite(const PokedexGraphicData *pokedexGraphicData, int spriteIndex);

void PokedexGraphics_SetPokemonSpriteHide(const PokedexGraphicData *pokedexGraphicData, BOOL unhidden, int spriteIndex);

Sprite *PokedexGraphics_GetNameTag(const PokedexGraphicData *pokedexGraphicData);

Sprite *PokedexGraphics_GetCaughtIcon(const PokedexGraphicData *pokedexGraphicData);

void PokedexGraphics_UpdatePokedexSpeciesLabel(PokedexGraphicData *pokedexGraphicData, PokedexDisplayBox *displayBox, int size, enum Species species, BOOL isNationalDex);

void PokedexGraphics_UpdateSpeciesLabel(PokedexSpeciesLabel *pokedexSpeciesLabel, PokedexDisplayBox *displayBox, int size, enum Species species, BOOL isNationalDex);

SpriteResource *PokedexGraphics_GetSpeciesLabelSpriteResource(const PokedexGraphicData *pokedexGraphicData, enum SpriteResourceType spriteResourceType);

void PokedexGraphics_SetSpeciesLabelGXOamMode(const PokedexGraphicData *pokedexGraphicData, GXOamMode mode);

void PokedexGraphics_SetSpeciesLabelPriority(const PokedexGraphicData *pokedexGraphicData, int priority);

void PokedexGraphics_SetPokedexSpeciesLabelDraw(const PokedexGraphicData *pokedexGraphicData, BOOL draw);

void PokedexGraphics_InitBlendTransition(PokedexBlendTransition *blendTransition, u8 numSteps, int startBackgroundBrightness, int endBackgroundBrightness, int startSpriteBrightness, int endSpriteBrightness, GXBlendPlaneMask plane1, GXBlendPlaneMask plane2, BOOL isSubscreen);

BOOL PokedexGraphics_TakeBlendTransitionStep(PokedexBlendTransition *blendTransition);

int PokedexGraphics_BlendSprites(PokedexBlendTransition *blendTransition);

int PokedexGraphics_BlendScreen(PokedexBlendTransition *blendTransition);

BOOL PokedexGraphics_BlendTransitionComplete(PokedexBlendTransition *blendTransition);

void PokedexGraphics_BlendPokemonChar(const PokedexGraphicData *pokedexGraphicData, PokedexBlendTransition *blendTransition);

void PokedexGraphics_BlendPokemonSprite(const PokedexGraphicData *pokedexGraphicData, PokedexBlendTransition *blendTransition, int spriteIndex);

void PokedexGraphics_CurrentButtonTransformation(const PokedexPanelData *pokedexPanelData, PokedexGraphicData *pokedexGraphicData);

void PokedexGraphics_TransformCursor(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height);

void PokedexGraphics_SetDrawCursor(PokedexCursorGraphics *pokedexCursorGraphics, BOOL draw);

BOOL PokedexGraphics_GetDrawCursor(PokedexCursorGraphics *pokedexCursorGraphics);

void PokedexGraphics_SetStaticCursorSize(PokedexCursorGraphics *pokedexCursorGraphics, BOOL isStaticSize);

void PokedexGraphics_GoToCurrentButton(const PokedexPanelData *pokedexPanelData, PokedexGraphicData *pokedexGraphicData);

void PokedexGraphics_SetCursorPosAndSize(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height);

void PokedexGraphics_InitTransformation(SpriteTransformation *spriteTransformation, int startX, int endX, int startY, int endY, int numSteps);

BOOL PokedexGraphics_TakeTransformStep(SpriteTransformation *spriteTransformation);

NARC *PokedexGraphics_GetNARC(PokedexGraphicData *pokedexGraphicData);

void *LoadGraphicsFile(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BOOL isCompressed, enum HeapID heapID);

u32 PokedexGraphics_LoadGraphicNarcCharacterData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BgConfig *bgConfig, u32 bgLayer, u32 tileStart, u32 size, BOOL isCompressed, enum HeapID heapID);

void PokedexGraphics_LoadGraphicNarcPaletteData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, enum PaletteLoadLocation loadLocation, u32 offset, u32 szByte, enum HeapID heapID);

void *PokedexGraphics_GetGraphicNarcTilemapData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BOOL isCompressed, NNSG2dScreenData **screenData, enum HeapID heapID);

void *PokedexGraphics_GetGraphicNarcPaletteData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, NNSG2dPaletteData **paletteData, enum HeapID heapID);

void *PokedexGraphics_GetGraphicNarcCharacterData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BOOL isCompressed, NNSG2dCharacterData **characterData, enum HeapID heapID);

void InitBackgrounds(BgConfig *bgConfig, enum HeapID heapID)
{
    BgTemplate bgT0 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0000,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = 0
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &bgT0, BG_TYPE_STATIC);
    Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, heapID);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);

    BgTemplate bgT1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0800,
        .charBase = GX_BG_CHARBASE_0x0c000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = 0
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &bgT1, BG_TYPE_STATIC);
    Bg_ClearTilesRange(BG_LAYER_MAIN_2, 32, 0, heapID);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);

    Bg_SetPriority(BG_LAYER_MAIN_0, 2);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);

    BgTemplate bgT2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x1000,
        .charBase = GX_BG_CHARBASE_0x14000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = 0
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &bgT2, BG_TYPE_STATIC);
    Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, heapID);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_3);

    BgTemplate bgT3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0000,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = 0
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &bgT3, BG_TYPE_STATIC);
    Bg_ClearTilesRange(BG_LAYER_SUB_1, 32, 0, heapID);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_1);

    BgTemplate bgT4 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x1000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = 0
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_2, &bgT4, BG_TYPE_STATIC);
    Bg_ClearTilesRange(BG_LAYER_SUB_2, 32, 0, heapID);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_2);

    BgTemplate bgT5 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x400,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0x0800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = 0
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_3, &bgT5, BG_TYPE_AFFINE);
    Bg_ClearTilesRange(BG_LAYER_SUB_3, 64, 0, heapID);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_3);
}

void FreeBackgrounds(BgConfig *bgConfig);

void InitWindow(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreeWindow(PokedexGraphicData *pokedexGraphicData);

void NewPokemonSprite(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreePokemonSprite(PokedexGraphicData *pokedexGraphicData);

void InitSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void PokedexGraphics_InitSpeciesLabelGraphics(PokedexSpeciesLabel *pokedexSpeciesLabel, SpriteResourceCollection **spriteResourceCollection, enum HeapID heapID, NARC *narc);

void FreeSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData);

void PokedexGraphics_FreeSpeciesLabelGraphics(PokedexSpeciesLabel *pokedexSpeciesLabel, SpriteResourceCollection **spriteResourceCollection);

void InitSpeciesLabel(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreeSpeciesLabel(PokedexGraphicData *pokedexGraphicData);

void PokedexGraphics_NewSpeciesLabel(PokedexSpeciesLabel *pokedexSpeciesLabel, SpriteList *spriteList, SpriteResourceCollection **spriteResourceCollection, enum HeapID heapID, int headerPriority);

void PokedexGraphics_FreeSpeciesLabel(PokedexSpeciesLabel *pokedexSpeciesLabel);

void PokedexGraphics_SetSpeciesLabelDraw(PokedexSpeciesLabel *pokedexSpeciesLabel, BOOL draw);

void InitCursorGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreeCursorGraphics(PokedexGraphicData *pokedexGraphicData);

void InitCursor(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreeCursor(PokedexGraphicData *pokedexGraphicData);

void StartCursorPulse(PokedexGraphicData *pokedexGraphicData);

void EndCursorPulse(PokedexGraphicData *pokedexGraphicData);

void PulseCursor(SysTask *sysTask, void *data);

void SetCursorSpritePos(PokedexCursorGraphics *pokedexCursorGraphics, int x, int y, int width, int height);

void InsitigateCursorTransformation(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height);

void TransformCursor(SysTask *sysTask, void *data);

void StartCursorTransform(PokedexGraphicData *pokedexGraphicData);

void EndCursorTransform(PokedexGraphicData *pokedexGraphicData);
