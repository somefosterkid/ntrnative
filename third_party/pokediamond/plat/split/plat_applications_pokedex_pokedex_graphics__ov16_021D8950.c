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
void FreeBackgrounds(BgConfig *bgConfig);
void InitWindow(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
void FreeWindow(PokedexGraphicData *pokedexGraphicData);
void NewPokemonSprite(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
void FreePokemonSprite(PokedexGraphicData *pokedexGraphicData);
void InitSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
void FreeSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData);
void InitSpeciesLabel(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
void FreeSpeciesLabel(PokedexGraphicData *pokedexGraphicData);
void InitCursorGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
void FreeCursorGraphics(PokedexGraphicData *pokedexGraphicData);
void InitCursor(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);
void FreeCursor(PokedexGraphicData *pokedexGraphicData);
void StartCursorPulse(PokedexGraphicData *pokedexGraphicData);
void EndCursorPulse(PokedexGraphicData *pokedexGraphicData);
void PulseCursor(SysTask *sysTask, void *data);
void SetCursorSpritePos(PokedexCursorGraphics *pokedexCursorGraphics, int x, int y, int width, int height);
void StartCursorTransform(PokedexGraphicData *pokedexGraphicData);
void EndCursorTransform(PokedexGraphicData *pokedexGraphicData);
void InsitigateCursorTransformation(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height);
void TransformCursor(SysTask *sysTask, void *data);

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

void PokedexGraphics_SetPokedexSpeciesLabelDraw(const PokedexGraphicData *pokedexGraphicData, BOOL draw)
{
    if (pokedexGraphicData->pokedexSpeciesLabel.nameTag) {
        Sprite_SetDrawFlag(pokedexGraphicData->pokedexSpeciesLabel.nameTag, draw);
    }

    if (pokedexGraphicData->pokedexSpeciesLabel.caughtIcon) {
        Sprite_SetDrawFlag(pokedexGraphicData->pokedexSpeciesLabel.caughtIcon, draw);
    }

    if (pokedexGraphicData->pokedexSpeciesLabel.textData->fontOAM) {
        sub_020129D0(pokedexGraphicData->pokedexSpeciesLabel.textData->fontOAM, draw);
    }
}

void PokedexGraphics_InitBlendTransition(PokedexBlendTransition *blendTransition, u8 numSteps, int startBackgroundBrightness, int endBackgroundBrightness, int startSpriteBrightness, int endSpriteBrightness, GXBlendPlaneMask plane1, GXBlendPlaneMask plane2, BOOL isSubscreen)
{
    blendTransition->isSubscreen = isSubscreen;
    blendTransition->plane1 = plane1;
    blendTransition->plane2 = plane2 | GX_BLEND_PLANEMASK_BD;
    blendTransition->startBackgroundBrightness = startBackgroundBrightness;
    blendTransition->deltaBackgroundBrightness = endBackgroundBrightness - startBackgroundBrightness;
    blendTransition->startSpriteBrightness = startSpriteBrightness;
    blendTransition->deltaSpriteBrightness = endSpriteBrightness - startSpriteBrightness;
    blendTransition->numSteps = numSteps;
    blendTransition->step = 0;
}

BOOL PokedexGraphics_TakeBlendTransitionStep(PokedexBlendTransition *blendTransition)
{
    if (PokedexGraphics_BlendTransitionComplete(blendTransition) == FALSE) {
        int ev1 = PokedexGraphics_BlendSprites(blendTransition);
        int brightness = PokedexGraphics_BlendScreen(blendTransition);

        if (blendTransition->isSubscreen == FALSE) {
            G2_SetBlendBrightnessExt(blendTransition->plane1, blendTransition->plane2, ev1, 0, brightness);
        } else {
            G2S_SetBlendBrightnessExt(blendTransition->plane1, blendTransition->plane2, ev1, 0, brightness);
        }

        blendTransition->step++;
    }

    return PokedexGraphics_BlendTransitionComplete(blendTransition);
}

int PokedexGraphics_BlendSprites(PokedexBlendTransition *blendTransition)
{
    fx32 spriteBrightness = FX_Mul(blendTransition->deltaSpriteBrightness << FX32_SHIFT, blendTransition->step << FX32_SHIFT);
    spriteBrightness = FX_Div(spriteBrightness, blendTransition->numSteps << FX32_SHIFT);

    return (spriteBrightness >> FX32_SHIFT) + blendTransition->startSpriteBrightness;
}

int PokedexGraphics_BlendScreen(PokedexBlendTransition *blendTransition)
{
    fx32 backgroundBrightness = FX_Mul(blendTransition->deltaBackgroundBrightness << FX32_SHIFT, blendTransition->step << FX32_SHIFT);
    backgroundBrightness = FX_Div(backgroundBrightness, blendTransition->numSteps << FX32_SHIFT);

    return (backgroundBrightness >> FX32_SHIFT) + blendTransition->startBackgroundBrightness;
}

BOOL PokedexGraphics_BlendTransitionComplete(PokedexBlendTransition *blendTransition)
{
    return blendTransition->step > blendTransition->numSteps;
}

void PokedexGraphics_BlendPokemonChar(const PokedexGraphicData *pokedexGraphicData, PokedexBlendTransition *blendTransition)
{
    int oppBackgroundBrightness = -PokedexGraphics_BlendScreen(blendTransition);
    PokemonSprite *pokemonSprite = PokemonGraphics_GetPokemonChar(pokedexGraphicData);

    PokemonSprite_StartFade(pokemonSprite, oppBackgroundBrightness, oppBackgroundBrightness, 0, 0);
}

void PokedexGraphics_BlendPokemonSprite(const PokedexGraphicData *pokedexGraphicData, PokedexBlendTransition *blendTransition, int spriteIndex)
{
    int oppBackgroundBrightness = -PokedexGraphics_BlendScreen(blendTransition);
    PokemonSprite *pokemonSprite = PokedexGraphics_GetPokemonSprite(pokedexGraphicData, spriteIndex);

    PokemonSprite_StartFade(pokemonSprite, oppBackgroundBrightness, oppBackgroundBrightness, 0, 0);
}

void PokedexGraphics_CurrentButtonTransformation(const PokedexPanelData *pokedexPanelData, PokedexGraphicData *pokedexGraphicData)
{
    int x, y, width, height;

    PokedexPanel_GetCurrentButtonXY(pokedexPanelData, &x, &y);
    PokedexPanel_GetCurrentButtonWidthHeight(pokedexPanelData, &width, &height);
    PokedexGraphics_TransformCursor(pokedexGraphicData, x, y, width, height);
}

void PokedexGraphics_TransformCursor(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height)
{
    InsitigateCursorTransformation(pokedexGraphicData, x, y, width, height);
}

void PokedexGraphics_SetDrawCursor(PokedexCursorGraphics *pokedexCursorGraphics, BOOL draw)
{
    for (int cornerType = 0; cornerType < MAX_CORNER_TYPE; cornerType++) {
        Sprite_SetDrawFlag(pokedexCursorGraphics->sprite[cornerType], draw);
    }
}

BOOL PokedexGraphics_GetDrawCursor(PokedexCursorGraphics *pokedexCursorGraphics)
{
    return Sprite_GetDrawFlag(pokedexCursorGraphics->sprite[CORNER_TYPE_TOP_LEFT]);
}

void PokedexGraphics_SetStaticCursorSize(PokedexCursorGraphics *pokedexCursorGraphics, BOOL isStaticSize)
{
    pokedexCursorGraphics->isStaticSize = isStaticSize;

    if (isStaticSize == FALSE) {
        pokedexCursorGraphics->scale = 0;
    }
}

void PokedexGraphics_GoToCurrentButton(const PokedexPanelData *pokedexPanelData, PokedexGraphicData *pokedexGraphicData)
{
    int x, y, width, height;

    PokedexPanel_GetCurrentButtonXY(pokedexPanelData, &x, &y);
    PokedexPanel_GetCurrentButtonWidthHeight(pokedexPanelData, &width, &height);
    PokedexGraphics_SetCursorPosAndSize(pokedexGraphicData, x, y, width, height);
}

void PokedexGraphics_SetCursorPosAndSize(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height)
{
    pokedexGraphicData->cursorGraphics.x = x;
    pokedexGraphicData->cursorGraphics.y = y;
    pokedexGraphicData->cursorGraphics.width = width;
    pokedexGraphicData->cursorGraphics.height = height;

    SetCursorSpritePos(&pokedexGraphicData->cursorGraphics, pokedexGraphicData->cursorGraphics.x, pokedexGraphicData->cursorGraphics.y, pokedexGraphicData->cursorGraphics.width, pokedexGraphicData->cursorGraphics.height);

    pokedexGraphicData->cursorMan.x = x;
    pokedexGraphicData->cursorMan.y = y;
    pokedexGraphicData->cursorMan.width = width;
    pokedexGraphicData->cursorMan.height = height;
    pokedexGraphicData->cursorMan.isMoving = FALSE;
}

void PokedexGraphics_InitTransformation(SpriteTransformation *spriteTransformation, int startX, int endX, int startY, int endY, int numSteps)
{
    spriteTransformation->currentX = startX;
    spriteTransformation->currentY = startY;
    spriteTransformation->startX = startX;
    spriteTransformation->startY = startY;
    spriteTransformation->deltaX = endX - startX;
    spriteTransformation->deltaY = endY - startY;
    spriteTransformation->numSteps = numSteps;
    spriteTransformation->step = 0;
}

BOOL PokedexGraphics_TakeTransformStep(SpriteTransformation *spriteTransformation)
{
    fx32 x = FX_Mul(spriteTransformation->deltaX << FX32_SHIFT, spriteTransformation->step << FX32_SHIFT);
    x = FX_Div(x, spriteTransformation->numSteps << FX32_SHIFT);
    fx32 y = FX_Mul(spriteTransformation->deltaY << FX32_SHIFT, spriteTransformation->step << FX32_SHIFT);
    y = FX_Div(y, spriteTransformation->numSteps << FX32_SHIFT);

    spriteTransformation->currentX = (x >> FX32_SHIFT) + spriteTransformation->startX;
    spriteTransformation->currentY = (y >> FX32_SHIFT) + spriteTransformation->startY;

    if (spriteTransformation->step + 1 <= spriteTransformation->numSteps) {
        spriteTransformation->step++;
        return FALSE;
    }

    spriteTransformation->step = spriteTransformation->numSteps;
    return TRUE;
}

NARC *PokedexGraphics_GetNARC(PokedexGraphicData *pokedexGraphicData)
{
    return pokedexGraphicData->pokedexGraphics;
}

void *LoadGraphicsFile(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BOOL isCompressed, enum HeapID heapID)
{
    void *graphicFile = NARC_AllocAndReadWholeMember(pokedexGraphicData->pokedexGraphics, memberIndex, heapID);

    if (graphicFile != NULL) {
        if (isCompressed) {
            void *uncompressedGraphicFile = Heap_Alloc(heapID, MI_GetUncompressedSize(graphicFile));

            if (uncompressedGraphicFile) {
                MI_UncompressLZ8(graphicFile, uncompressedGraphicFile);
                Heap_Free(graphicFile);
            }

            graphicFile = uncompressedGraphicFile;
        }
    }

    return graphicFile;
}

u32 PokedexGraphics_LoadGraphicNarcCharacterData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BgConfig *bgConfig, u32 bgLayer, u32 tileStart, u32 size, BOOL isCompressed, enum HeapID heapID)
{
    void *graphicFile = LoadGraphicsFile(pokedexGraphicData, memberIndex, isCompressed, heapID);

    if (graphicFile != NULL) {
        NNSG2dCharacterData *charData;

        if (NNS_G2dGetUnpackedBGCharacterData(graphicFile, &charData)) {
            if (size == 0) {
                size = charData->szByte;
            }

            Bg_LoadTiles(bgConfig, bgLayer, charData->pRawData, size, tileStart);
        }

        Heap_Free(graphicFile);
    }

    return size;
}

void PokedexGraphics_LoadGraphicNarcPaletteData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, enum PaletteLoadLocation loadLocation, u32 offset, u32 szByte, enum HeapID heapID);

void *PokedexGraphics_GetGraphicNarcTilemapData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BOOL isCompressed, NNSG2dScreenData **screenData, enum HeapID heapID);

void *PokedexGraphics_GetGraphicNarcPaletteData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, NNSG2dPaletteData **paletteData, enum HeapID heapID);

void *PokedexGraphics_GetGraphicNarcCharacterData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BOOL isCompressed, NNSG2dCharacterData **characterData, enum HeapID heapID);

void InitBackgrounds(BgConfig *bgConfig, enum HeapID heapID);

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
