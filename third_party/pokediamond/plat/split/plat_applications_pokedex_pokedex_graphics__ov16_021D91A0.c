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

void FreePokemonSprite(PokedexGraphicData *pokedexGraphicData);

void InitSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID);

void PokedexGraphics_InitSpeciesLabelGraphics(PokedexSpeciesLabel *pokedexSpeciesLabel, SpriteResourceCollection **spriteResourceCollection, enum HeapID heapID, NARC *narc);

void FreeSpeciesLabelGraphics(PokedexGraphicData *pokedexGraphicData)
{
    PokedexSpeciesLabel *pokedexSpeciesLabel = &pokedexGraphicData->pokedexSpeciesLabel;

    SpriteTransfer_ResetCharTransfer(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT]);

    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_ANIM]);
}

void PokedexGraphics_FreeSpeciesLabelGraphics(PokedexSpeciesLabel *pokedexSpeciesLabel, SpriteResourceCollection **spriteResourceCollection)
{
    SpriteTransfer_ResetCharTransfer(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT]);

    SpriteResourceCollection_Remove(spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(spriteResourceCollection[SPRITE_RESOURCE_ANIM], pokedexSpeciesLabel->spriteResource[SPRITE_RESOURCE_ANIM]);
}

void InitSpeciesLabel(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID)
{
    SpriteResourcesHeader spriteResourcesHeader;
    SpriteListTemplate spriteListTemplate;

    SpriteResourcesHeader_Init(&spriteResourcesHeader, 3000, 3000, 3000, 3000, 0xffffffff, 0xffffffff, FALSE, 0, pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    spriteListTemplate.list = pokedexGraphicData->spriteList;
    spriteListTemplate.resourceData = &spriteResourcesHeader;
    spriteListTemplate.priority = 0;
    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteListTemplate.heapID = heapID;
    spriteListTemplate.position.x = 0;
    spriteListTemplate.position.y = 0;

    pokedexGraphicData->pokedexSpeciesLabel.nameTag = SpriteList_Add(&spriteListTemplate);

    Sprite_SetDrawFlag(pokedexGraphicData->pokedexSpeciesLabel.nameTag, FALSE);
    Sprite_SetPriority(pokedexGraphicData->pokedexSpeciesLabel.nameTag, 1);

    spriteListTemplate.position.x = 0;
    spriteListTemplate.position.y = 0;

    pokedexGraphicData->pokedexSpeciesLabel.caughtIcon = SpriteList_Add(&spriteListTemplate);

    Sprite_SetDrawFlag(pokedexGraphicData->pokedexSpeciesLabel.caughtIcon, FALSE);
    Sprite_SetAnim(pokedexGraphicData->pokedexSpeciesLabel.caughtIcon, 1);

    pokedexGraphicData->pokedexSpeciesLabel.textData = NULL;
    pokedexGraphicData->pokedexSpeciesLabel.species = SPECIES_NONE;
    pokedexGraphicData->pokedexSpeciesLabel.isNationalDex = FALSE;
}

void FreeSpeciesLabel(PokedexGraphicData *pokedexGraphicData)
{
    Sprite_Delete(pokedexGraphicData->pokedexSpeciesLabel.nameTag);
    pokedexGraphicData->pokedexSpeciesLabel.nameTag = NULL;

    Sprite_Delete(pokedexGraphicData->pokedexSpeciesLabel.caughtIcon);
    pokedexGraphicData->pokedexSpeciesLabel.caughtIcon = NULL;

    if (pokedexGraphicData->pokedexSpeciesLabel.textData) {
        PokedexTextManager_FreeTextData(pokedexGraphicData->pokedexSpeciesLabel.textData);
        pokedexGraphicData->pokedexSpeciesLabel.textData = NULL;
    }
}

void PokedexGraphics_NewSpeciesLabel(PokedexSpeciesLabel *pokedexSpeciesLabel, SpriteList *spriteList, SpriteResourceCollection **spriteResourceCollection, enum HeapID heapID, int headerPriority)
{
    SpriteResourcesHeader spriteResourcesHeader;
    SpriteListTemplate spriteListTemplate;

    SpriteResourcesHeader_Init(&spriteResourcesHeader, 3000, 3000, 3000, 3000, 0xffffffff, 0xffffffff, FALSE, headerPriority, spriteResourceCollection[SPRITE_RESOURCE_CHAR], spriteResourceCollection[SPRITE_RESOURCE_PLTT], spriteResourceCollection[SPRITE_RESOURCE_CELL], spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    spriteListTemplate.list = spriteList;
    spriteListTemplate.resourceData = &spriteResourcesHeader;
    spriteListTemplate.priority = 0;
    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteListTemplate.heapID = heapID;
    spriteListTemplate.position.x = 0;
    spriteListTemplate.position.y = 0;

    pokedexSpeciesLabel->nameTag = SpriteList_Add(&spriteListTemplate);

    Sprite_SetDrawFlag(pokedexSpeciesLabel->nameTag, FALSE);
    Sprite_SetPriority(pokedexSpeciesLabel->nameTag, 1);

    spriteListTemplate.position.x = 0;
    spriteListTemplate.position.y = 0;

    pokedexSpeciesLabel->caughtIcon = SpriteList_Add(&spriteListTemplate);

    Sprite_SetDrawFlag(pokedexSpeciesLabel->caughtIcon, FALSE);
    Sprite_SetAnim(pokedexSpeciesLabel->caughtIcon, 1);

    pokedexSpeciesLabel->textData = NULL;
    pokedexSpeciesLabel->species = SPECIES_NONE;
    pokedexSpeciesLabel->isNationalDex = FALSE;
}

void PokedexGraphics_FreeSpeciesLabel(PokedexSpeciesLabel *pokedexSpeciesLabel)
{
    Sprite_Delete(pokedexSpeciesLabel->nameTag);
    pokedexSpeciesLabel->nameTag = NULL;

    Sprite_Delete(pokedexSpeciesLabel->caughtIcon);
    pokedexSpeciesLabel->caughtIcon = NULL;

    if (pokedexSpeciesLabel->textData) {
        PokedexTextManager_FreeTextData(pokedexSpeciesLabel->textData);
        pokedexSpeciesLabel->textData = NULL;
    }
}

void PokedexGraphics_SetSpeciesLabelDraw(PokedexSpeciesLabel *pokedexSpeciesLabel, BOOL draw)
{
    if (pokedexSpeciesLabel->nameTag) {
        Sprite_SetDrawFlag(pokedexSpeciesLabel->nameTag, draw);
    }

    if (pokedexSpeciesLabel->caughtIcon) {
        Sprite_SetDrawFlag(pokedexSpeciesLabel->caughtIcon, draw);
    }

    if (pokedexSpeciesLabel->textData->fontOAM) {
        sub_020129D0(pokedexSpeciesLabel->textData->fontOAM, draw);
    }
}

void InitCursorGraphics(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID)
{
    PokedexCursorGraphics *pokedexCursorGraphics = &pokedexGraphicData->cursorGraphics;
    NARC *pokedexGraphicsNARC = PokedexGraphics_GetNARC(pokedexGraphicData);

    pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTilesFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexGraphicsNARC, cursor_NCGR_lz, TRUE, 12000, NNS_G2D_VRAM_TYPE_2DSUB, heapID);

    SpriteTransfer_RequestCharAtEnd(pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CHAR]);

    pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPaletteFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexGraphicsNARC, cursor_NCLR, FALSE, 12000, NNS_G2D_VRAM_TYPE_2DSUB, 1, heapID);

    SpriteTransfer_RequestPlttFreeSpace(pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResource_ReleaseData(pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_PLTT]);

    pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_AddFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexGraphicsNARC, cursor_cell_NCER_lz, TRUE, 12000, SPRITE_RESOURCE_CELL, heapID);
    pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_AddFrom(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], pokedexGraphicsNARC, cursor_anim_NANR_lz, TRUE, 12000, SPRITE_RESOURCE_ANIM, heapID);
}

void FreeCursorGraphics(PokedexGraphicData *pokedexGraphicData)
{
    PokedexCursorGraphics *pokedexCursorGraphics = &pokedexGraphicData->cursorGraphics;

    SpriteTransfer_ResetCharTransfer(pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_PLTT]);

    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], pokedexCursorGraphics->spriteResource[SPRITE_RESOURCE_ANIM]);
}

void InitCursor(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID)
{
    SpriteResourcesHeader resourceData;
    SpriteListTemplate spriteListTemplate;
    PokedexCursorGraphics *pokedexCursorGraphics = &pokedexGraphicData->cursorGraphics;

    SpriteResourcesHeader_Init(&resourceData, 12000, 12000, 12000, 12000, 0xffffffff, 0xffffffff, FALSE, 0, pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    spriteListTemplate.list = pokedexGraphicData->spriteList;
    spriteListTemplate.resourceData = &resourceData;
    spriteListTemplate.priority = 0;
    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    spriteListTemplate.heapID = heapID;
    spriteListTemplate.position.y = (192 << FX32_SHIFT) + (100 * FX32_ONE);
    spriteListTemplate.position.x = (100 * FX32_ONE);

    for (int cornerType = 0; cornerType < MAX_CORNER_TYPE; cornerType++) {
        pokedexCursorGraphics->sprite[cornerType] = SpriteList_Add(&spriteListTemplate);
        Sprite_SetAnim(pokedexCursorGraphics->sprite[cornerType], cornerType);
    }

    PokedexGraphics_SetDrawCursor(pokedexCursorGraphics, 0);
    StartCursorPulse(pokedexGraphicData);
    StartCursorTransform(pokedexGraphicData);
}

void FreeCursor(PokedexGraphicData *pokedexGraphicData)
{
    PokedexCursorGraphics *pokedexCursorGraphics = &pokedexGraphicData->cursorGraphics;

    EndCursorTransform(pokedexGraphicData);
    EndCursorPulse(pokedexGraphicData);

    for (int cornerType = 0; cornerType < MAX_CORNER_TYPE; cornerType++) {
        Sprite_Delete(pokedexCursorGraphics->sprite[cornerType]);
    }
}

void StartCursorPulse(PokedexGraphicData *pokedexGraphicData)
{
    pokedexGraphicData->cursorPulse = SysTask_Start(PulseCursor, &pokedexGraphicData->cursorGraphics, 1);
}

void EndCursorPulse(PokedexGraphicData *pokedexGraphicData)
{
    SysTask_Done(pokedexGraphicData->cursorPulse);
}

void PulseCursor(SysTask *sysTask, void *data)
{
    PokedexCursorGraphics *pokedexCursorGraphics = data;
    int scale;

    if (pokedexCursorGraphics->isStaticSize) {
        SetCursorSpritePos(pokedexCursorGraphics, pokedexCursorGraphics->x, pokedexCursorGraphics->y, pokedexCursorGraphics->width, pokedexCursorGraphics->height);
        return;
    }

    pokedexCursorGraphics->scale = (pokedexCursorGraphics->scale + 1) % (32 * 2);

    if (pokedexCursorGraphics->scale < 32) {
        scale = pokedexCursorGraphics->scale;
    } else {
        scale = (32 * 2) - (pokedexCursorGraphics->scale + 1);
    }

    fx32 size = FX_Mul(4 << FX32_SHIFT, scale << FX32_SHIFT);
    size = FX_Div(size, 32 << FX32_SHIFT);
    size >>= FX32_SHIFT;
    int width = pokedexCursorGraphics->width + size;
    int height = pokedexCursorGraphics->height + size;

    SetCursorSpritePos(pokedexCursorGraphics, pokedexCursorGraphics->x, pokedexCursorGraphics->y, width, height);
}

void SetCursorSpritePos(PokedexCursorGraphics *pokedexCursorGraphics, int x, int y, int width, int height)
{
    VecFx32 position;
    int cornerX, cornerY;

    for (int cornerType = 0; cornerType < MAX_CORNER_TYPE; cornerType++) {
        PokedexPanel_GetCursorCornerPos(cornerType, &cornerX, &cornerY, x, y, width, height);
        position.x = cornerX << FX32_SHIFT;
        position.y = (cornerY << FX32_SHIFT) + (192 << FX32_SHIFT);

        Sprite_SetPosition(pokedexCursorGraphics->sprite[cornerType], &position);
    }
}

void InsitigateCursorTransformation(PokedexGraphicData *pokedexGraphicData, int x, int y, int width, int height)
{
    PokedexCursorManager *cursorMan = &pokedexGraphicData->cursorMan;

    if ((cursorMan->x == x) && (cursorMan->y == y) && (cursorMan->width == width) && (cursorMan->height == height)) {
        return;
    }

    cursorMan->cursorGraphics = &pokedexGraphicData->cursorGraphics;

    PokedexGraphics_InitTransformation(&cursorMan->centerPoint, cursorMan->cursorGraphics->x, x, cursorMan->cursorGraphics->y, y, 3);
    PokedexGraphics_InitTransformation(&cursorMan->size, cursorMan->cursorGraphics->width, width, cursorMan->cursorGraphics->height, height, 3);

    cursorMan->x = x;
    cursorMan->y = y;
    cursorMan->width = width;
    cursorMan->height = height;
    cursorMan->isMoving = TRUE;
}

void TransformCursor(SysTask *sysTask, void *data)
{
    PokedexCursorManager *cursorMan = data;

    if (cursorMan->isMoving == FALSE) {
        return;
    }

    BOOL transformFinished = PokedexGraphics_TakeTransformStep(&cursorMan->centerPoint);
    PokedexGraphics_TakeTransformStep(&cursorMan->size);

    cursorMan->cursorGraphics->x = cursorMan->centerPoint.currentX;
    cursorMan->cursorGraphics->y = cursorMan->centerPoint.currentY;
    cursorMan->cursorGraphics->width = cursorMan->size.currentX;
    cursorMan->cursorGraphics->height = cursorMan->size.currentY;

    if (transformFinished == TRUE) {
        cursorMan->isMoving = FALSE;
    }
}

void StartCursorTransform(PokedexGraphicData *pokedexGraphicData)
{
    pokedexGraphicData->cursorTransorm = SysTask_Start(TransformCursor, &pokedexGraphicData->cursorMan, 0);
}

void EndCursorTransform(PokedexGraphicData *pokedexGraphicData)
{
    SysTask_Done(pokedexGraphicData->cursorTransorm);
    pokedexGraphicData->cursorTransorm = NULL;
}
