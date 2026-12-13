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

void InitBackgrounds(BgConfig *bgConfig, enum HeapID heapID);

void FreeBackgrounds(BgConfig *bgConfig);

void InitWindow(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreeWindow(PokedexGraphicData *pokedexGraphicData);

void NewPokemonSprite(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void FreePokemonSprite(PokedexGraphicData *pokedexGraphicData)
{
    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        if (pokedexGraphicData->pokemonSprite[spriteIndex]) {
            PokemonSprite_Delete(pokedexGraphicData->pokemonSprite[spriteIndex]);
        }
    }

    PokemonSpriteManager_Free(pokedexGraphicData->spriteMan);
    SoftwareSpriteManager_Free(pokedexGraphicData->unk_164);
}

void InitSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID)
{
    PokedexSpeciesLabel *pokedexSpeciesLabel = &pokedexGraphicData->pokedexSpeciesLabel;
    NARC *pokedexGraphicsNARC = PokedexGraphics_GetNARC(pokedexGraphicData);

    pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTilesFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexGraphicsNARC, name_tag_NCGR_lz, TRUE, 3000, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEnd(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR]);

    pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPaletteFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexGraphicsNARC, buttons_NCLR, FALSE, 3000, NNS_G2D_VRAM_TYPE_2DMAIN, 1, heapID);

    SpriteTransfer_RequestPlttFreeSpace(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResource_ReleaseData(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT]);

    pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_AddFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexGraphicsNARC, name_tag_cell_NCER_lz, TRUE, 3000, SPRITE_RESOURCE_CELL, heapID);
    pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_AddFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], pokedexGraphicsNARC, name_tag_anim_NANR_lz, TRUE, 3000, SPRITE_RESOURCE_ANIM, heapID);
}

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
