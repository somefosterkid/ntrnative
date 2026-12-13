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

void PokedexGraphics_Init(PokedexGraphicData *pokedexGraphicData, enum HeapID heapID)
{
    GraphicsModes graphicsModes;
    PokedexTextManagerTemplate textManTemplate;

    pokedexGraphicData->pokedexGraphics = NARC_ctor(NARC_INDEX_RESOURCE__ENG__ZUKAN__ZUKAN, heapID);
    pokedexGraphicData->bgConfig = BgConfig_New(heapID);

    graphicsModes.displayMode = GX_DISPMODE_GRAPHICS;
    graphicsModes.mainBgMode = GX_BGMODE_0;
    graphicsModes.subBgMode = GX_BGMODE_1;
    graphicsModes.bg0As2DOr3D = GX_BG0_AS_3D;

    SetAllGraphicsModes(&graphicsModes);

    InitBackgrounds(pokedexGraphicData->bgConfig, heapID);
    InitWindow(pokedexGraphicData, heapID);

    pokedexGraphicData->spriteList = SpriteList_InitRendering(128, &pokedexGraphicData->g2Renderer, heapID);
    pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_New(32, SPRITE_RESOURCE_CHAR, heapID);
    pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_New(32, SPRITE_RESOURCE_PLTT, heapID);
    pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_New(32, SPRITE_RESOURCE_CELL, heapID);
    pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_New(32, SPRITE_RESOURCE_ANIM, heapID);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    textManTemplate.spriteList = pokedexGraphicData->spriteList;
    textManTemplate.bgConfig = pokedexGraphicData->bgConfig;
    textManTemplate.numTextData = 16;
    textManTemplate.heapID = heapID;

    pokedexGraphicData->textMan = PokedexTextManager_New(&textManTemplate);

    Font_InitManager(FONT_SUBSCREEN, heapID);

    NewPokemonSprite(pokedexGraphicData, heapID);
    InitSpeciesLabelGraphics(pokedexGraphicData, heapID);
    InitSpeciesLabel(pokedexGraphicData, heapID);
    InitCursorGraphics(pokedexGraphicData, heapID);
    InitCursor(pokedexGraphicData, heapID);
}

void PokedexGraphics_Free(PokedexGraphicData *pokedexGraphicData)
{
    FreeSpeciesLabel(pokedexGraphicData);
    FreeSpeciesLabelGraphics(pokedexGraphicData);
    FreeCursor(pokedexGraphicData);
    FreeCursorGraphics(pokedexGraphicData);
    FreeWindow(pokedexGraphicData);
    FreeBackgrounds(pokedexGraphicData->bgConfig);

    Heap_Free(pokedexGraphicData->bgConfig);
    SpriteList_Delete(pokedexGraphicData->spriteList);
    SpriteResourceCollection_Delete(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Delete(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Delete(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Delete(pokedexGraphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM]);

    PokedexTextManager_Free(pokedexGraphicData->textMan);
    Font_Free(FONT_SUBSCREEN);
    FreePokemonSprite(pokedexGraphicData);
    NARC_dtor(pokedexGraphicData->pokedexGraphics);

    memset(pokedexGraphicData, 0, sizeof(PokedexGraphicData));
}

void PokemonGraphics_UpdateSprites(PokedexGraphicData *pokedexGraphicData)
{
    SpriteList_Update(pokedexGraphicData->spriteList);

    NNS_G2dSetupSoftwareSpriteCamera();

    PokemonSpriteManager_DrawSprites(pokedexGraphicData->spriteMan);
    SoftwareSpriteManager_DrawVisible(pokedexGraphicData->unk_164);
}

void PokemonGraphics_UpdateCharAndPltt(PokedexGraphicData *pokedexGraphicData)
{
    Bg_RunScheduledUpdates(pokedexGraphicData->bgConfig);
    PokemonSpriteManager_UpdateCharAndPltt(pokedexGraphicData->spriteMan);
}

void PokemonGraphics_SetCharCenterXY(PokedexGraphicData *pokedexGraphicData, int x, int y)
{
    PokemonGraphics_SetSpriteCenterXY(pokedexGraphicData, x, y, SPRITE_RESOURCE_CHAR);
}

PokemonSprite *PokemonGraphics_GetPokemonChar(const PokedexGraphicData *pokedexGraphicData)
{
    return PokedexGraphics_GetPokemonSprite(pokedexGraphicData, SPRITE_RESOURCE_CHAR);
}

void PokedexGraphics_SetPokemonCharHide(const PokedexGraphicData *pokedexGraphicData, BOOL unhidden)
{
    PokedexGraphics_SetPokemonSpriteHide(pokedexGraphicData, unhidden, SPRITE_RESOURCE_CHAR);
}

void PokedexGraphics_LoadPokemonSprite(PokedexGraphicData *pokedexGraphicData, enum Species species, int gender, int face, int shiny, u8 form, u32 personality, int x, int y, int spriteIndex)
{
    PokemonSpriteTemplate spriteTemplate;
    s16 yOffset;

    if (pokedexGraphicData->pokemonSprite[spriteIndex]) {
        PokemonSprite_Delete(pokedexGraphicData->pokemonSprite[spriteIndex]);
    }

    if (gender == -1) {
        gender = Pokemon_GetGenderOf(species, 0);
    }

    BuildPokemonSpriteTemplate(&spriteTemplate, species, gender, face, shiny, form, personality);

    if (face == 0) {
        yOffset = LoadPokemonSpriteYOffset(species, gender, face, form, personality);
        yOffset += 0;
    } else {
        yOffset = 0;
    }

    pokedexGraphicData->pokemonSprite[spriteIndex] = PokemonSpriteManager_CreateSprite(pokedexGraphicData->spriteMan, &spriteTemplate, x, y + yOffset, 0, 0, NULL, NULL);
}

void PokemonGraphics_SetSpriteCenterXY(PokedexGraphicData *pokedexGraphicData, int x, int y, int spriteIndex)
{
    PokemonSprite_SetAttribute(pokedexGraphicData->pokemonSprite[spriteIndex], MON_SPRITE_X_CENTER, x);
    PokemonSprite_SetAttribute(pokedexGraphicData->pokemonSprite[spriteIndex], MON_SPRITE_Y_CENTER, y);
}

void PokemonGraphics_GetSpriteCenterXY(PokedexGraphicData *pokedexGraphicData, int *x, int *y, int spriteIndex)
{
    *x = PokemonSprite_GetAttribute(pokedexGraphicData->pokemonSprite[spriteIndex], MON_SPRITE_X_CENTER);
    *y = PokemonSprite_GetAttribute(pokedexGraphicData->pokemonSprite[spriteIndex], MON_SPRITE_Y_CENTER);
}

PokemonSprite *PokedexGraphics_GetPokemonSprite(const PokedexGraphicData *pokedexGraphicData, int spriteIndex)
{
    return pokedexGraphicData->pokemonSprite[spriteIndex];
}

void PokedexGraphics_SetPokemonSpriteHide(const PokedexGraphicData *pokedexGraphicData, BOOL unhidden, int spriteIndex)
{
    if (pokedexGraphicData->pokemonSprite[spriteIndex] == NULL) {
        return;
    }

    if (unhidden == TRUE) {
        PokemonSprite_SetAttribute(pokedexGraphicData->pokemonSprite[spriteIndex], MON_SPRITE_HIDE, FALSE);
    } else {
        PokemonSprite_SetAttribute(pokedexGraphicData->pokemonSprite[spriteIndex], MON_SPRITE_HIDE, TRUE);
    }
}

Sprite *PokedexGraphics_GetNameTag(const PokedexGraphicData *pokedexGraphicData)
{
    GF_ASSERT(pokedexGraphicData->pokedexSpeciesLabel.nameTag);
    return pokedexGraphicData->pokedexSpeciesLabel.nameTag;
}

Sprite *PokedexGraphics_GetCaughtIcon(const PokedexGraphicData *pokedexGraphicData)
{
    GF_ASSERT(pokedexGraphicData->pokedexSpeciesLabel.caughtIcon);
    return pokedexGraphicData->pokedexSpeciesLabel.caughtIcon;
}

void PokedexGraphics_UpdatePokedexSpeciesLabel(PokedexGraphicData *pokedexGraphicData, PokedexDisplayBox *displayBox, int size, enum Species species, BOOL isNationalDex)
{
    PokedexGraphics_UpdateSpeciesLabel(&pokedexGraphicData->pokedexSpeciesLabel, displayBox, size, species, isNationalDex);
}

void PokedexGraphics_UpdateSpeciesLabel(PokedexSpeciesLabel *pokedexSpeciesLabel, PokedexDisplayBox *displayBox, int size, enum Species species, BOOL isNationalDex)
{
    if (species == pokedexSpeciesLabel->species && isNationalDex == pokedexSpeciesLabel->isNationalDex) {
        sub_020129D0(pokedexSpeciesLabel->textData->fontOAM, TRUE);
        return;
    } else {
        pokedexSpeciesLabel->species = species;
        pokedexSpeciesLabel->isNationalDex = isNationalDex;
    }

    if (pokedexSpeciesLabel->textData) {
        PokedexTextManager_FreeTextData(pokedexSpeciesLabel->textData);
    }

    if (size != 0) {
        pokedexSpeciesLabel->textData = PokedexTextManager_NextTextDataNew(displayBox, size);
    } else {
        pokedexSpeciesLabel->textData = PokedexTextManager_NextTextData(displayBox);
    }
}

SpriteResource *PokedexGraphics_GetSpeciesLabelSpriteResource(const PokedexGraphicData *pokedexGraphicData, enum SpriteResourceType spriteResourceType)
{
    GF_ASSERT(spriteResourceType <= 3);
    return pokedexGraphicData->pokedexSpeciesLabel.spriteResource[spriteResourceType];
}

void PokedexGraphics_SetSpeciesLabelGXOamMode(const PokedexGraphicData *pokedexGraphicData, GXOamMode mode)
{
    Sprite_SetExplicitOAMMode(pokedexGraphicData->pokedexSpeciesLabel.nameTag, mode);
    Sprite_SetExplicitOAMMode(pokedexGraphicData->pokedexSpeciesLabel.caughtIcon, mode);
    sub_02012AF0(pokedexGraphicData->pokedexSpeciesLabel.textData->fontOAM, mode);
}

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
