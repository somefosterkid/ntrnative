#include "applications/pokedex/formmain.h"

#include <nitro.h>
#include <string.h>

#include "generated/gender_ratios.h"

#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "unk_02012744.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

/*
 * Pokedex Forms Page Main Screen
 */

// constants used in this file
#define FORMMAIN_GRAPHIC_ID 14000
#define TRANSITION_FRAMES   16
#define ARROW_X             248
#define ARROW_Y             96
#define TEXT_WIDTH          16
#define TEXT_HEIGHT         2
#define FRONT_SPRITE_X      76
#define SPRITE_X_GAP        104
#define SPRITE_Y            88

enum FormCategory {
    FORMCATEGORY_GENDER = 0,
    FORMCATEGORY_MALE_ONLY,
    FORMCATEGORY_FEMALE_ONLY,
    FORMCATEGORY_GENDERLESS,
    FORMCATEGORY_SHELLOS,
    FORMCATEGORY_GASTRODON,
    FORMCATEGORY_BURMY,
    FORMCATEGORY_WORMADAM,
    FORMCATEGORY_UNOWN,
    FORMCATEGORY_DEOXYS,
    FORMCATEGORY_SHAYMIN,
    FORMCATEGORY_GIRATINA,
    FORMCATEGORY_ROTOM,
};

typedef struct FormMainData {
    int *unk_00;
    PokedexSortData *sortData;
    const PokedexScreenManager *mainScreen;
    enum FormCategory formCategory;
    int numFormsSeen;
    int formIndex;
} FormMainData;

typedef struct FormMainGraphics {
    PokedexGraphicData *graphicData;
    BOOL boxMoving;
    BOOL boxStationary;
} FormMainGraphics;

typedef struct FormDisplayBox {
    Sprite *boxSprite[NUM_VISIBLE_SPRITES];
    SpriteResource *spriteResource[NUM_VISIBLE_SPRITES];
    PokedexTextData *textData[2];
    SpriteTransformation formBoxTransformation[NUM_VISIBLE_SPRITES];
    int deltaY[NUM_VISIBLE_SPRITES];
    int boxIndex;
    Sprite *arrowSprite;
    int arrowTimer;
    BOOL arrowInvisible;
    enum FormCategory formCategory;
    int formIndex;
} FormDisplayBox;

static inline int SwapSpriteIndex(int boxIndex, int spriteIndex);
FormMainData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp);
FormMainGraphics *LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp);
void FreeFormMainData(FormMainData *formMainData);
void FreeFormMainGraphics(FormMainGraphics *formMainGraphics);
int NumStates(void);
int NextFormIndex(int formCategory, int formIndex, int formDelta, int numFormsSeen);
BOOL FormMainDataEnter(PokedexDataManager *dataMan, void *data);
BOOL FormMainDataUpdate(PokedexDataManager *dataMan, void *data);
BOOL FormMainDataExit(PokedexDataManager *dataMan, void *data);
BOOL FormMainGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL FormMainGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL FormMainGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void InitBlendTransition(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, BOOL isEntering);
BOOL AdvanceBlendTransition(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, BOOL isEntering);
void BlendPokemonSprite(FormMainGraphics *formMainGraphics);
void SetSpriteOAMModesXLU(FormDisplayBox *formDisplayBox);
void SetSpriteOAMModesNormal(FormDisplayBox *formDisplayBox);
void InitBoxTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);
BOOL AdvanceBoxTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);
void InitBoxResourceTypeTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, int xOffset, int yOffset, int spriteIndex);
BOOL BoxTransformStep(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, int spriteIndex);
int SpeciesFormCategory(enum Species species, const FormMainData *formMainData);
int NumberFormsSeen(enum Species species, const FormMainData *formMainData);
int SpeciesGenderFormCategory(enum Species species, const FormMainData *formMainData);
void LoadGraphics(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID);
void FreeGraphics(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);
void LoadBackgroundTilemaps(FormMainGraphics *formMainGraphics, enum HeapID heapID);
void LoadBoxSpriteResources(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, enum HeapID heapID);
void FreeBoxSpriteResources(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);
void AnimateSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID);
void FreeSprites(FormDisplayBox *formDisplayBox);
void DisplaySpecies(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData);
void DisplayNextFormSprite(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData);
void DisplayPokemonSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formCategory, int formIndex, int spriteIndex);
void DisplaySpeciesSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void DisplayBurmySprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void DisplayWormadamSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void DisplayShellosSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void DisplayGastrodonSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void DisplayUnownSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void DisplayDeoxysSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
static void DisplayShayminSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
static void DisplayGiratinaSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
static void DisplayRotomSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);
void SpriteEndXY(int spriteIndex, int *x, int *y);
void HidePokemonSprite(FormMainGraphics *formMainGraphics);
void LoadBoxText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex);
void DisplayNextFormText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex);
void DisplayFormText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex, int spriteIndex, int textIndex);
int SpeciesGenderMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int SpeciesMaleMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int SpeciesFemaleMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int BlankMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int BurmyFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int WormadamFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int ShellosFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int GastrodonFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
int UnownFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
static int DeoxysFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
static int ShayminFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
static int GiratinaFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);
static int RotomFormMessage(FormMainGraphics *parformMainGraphicsam0, const FormMainData *formMainData, int formIndex);
int FormMessageID(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formCategory, int formIndex);
void FreeTextData(FormDisplayBox *formDisplayBox);
void ResetArrow(FormDisplayBox *formDisplayBox);
void AdvanceArrow(FormDisplayBox *formDisplayBox);

void FormMain_Init(PokedexScreenManager *screenMan, PokedexApp *pokedexApp, enum HeapID heapID);

void FormMain_Free(PokedexScreenManager *screenMan);

BOOL FormMain_NextForm(PokedexScreenManager *screenMan, int formDelta);

FormMainData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp);

FormMainGraphics *LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp);

void FreeFormMainData(FormMainData *formMainData);

void FreeFormMainGraphics(FormMainGraphics *formMainGraphics);

int NumStates(void);

static inline int CalcNextFormIndex(int formIndex, int numFormsSeen, int formDelta)
{
    int newFormIndex;

    if (formDelta > 0) {
        if (formIndex + formDelta < numFormsSeen) {
            newFormIndex = formIndex + formDelta;
        } else {
            newFormIndex = 0;
        }
    } else {
        if (formIndex + formDelta >= 0) {
            newFormIndex = formDelta;
        } else {
            newFormIndex = numFormsSeen - 1;
        }
    }

    return newFormIndex;
}

int NextFormIndex(int formCategory, int formIndex, int formDelta, int numFormsSeen);

BOOL FormMainDataEnter(PokedexDataManager *dataMan, void *data);

BOOL FormMainDataUpdate(PokedexDataManager *dataMan, void *data);

BOOL FormMainDataExit(PokedexDataManager *dataMan, void *data);

BOOL FormMainGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

BOOL FormMainGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

BOOL FormMainGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void LoadGraphics(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID);

void FreeGraphics(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);

void LoadBackgroundTilemaps(FormMainGraphics *formMainGraphics, enum HeapID heapID);

void DisplaySpecies(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData);

void DisplayNextFormSprite(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData);

void DisplayPokemonSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formCategory, int formIndex, int spriteIndex);

void HidePokemonSprite(FormMainGraphics *formMainGraphics)
{
    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        PokedexGraphics_SetPokemonSpriteHide(formMainGraphics->graphicData, FALSE, spriteIndex);
    }
}

void LoadBoxSpriteResources(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, enum HeapID heapID)
{
    PokedexGraphicData *graphicData = formMainGraphics->graphicData;
    NARC *narc = PokedexGraphics_GetNARC(formMainGraphics->graphicData);

    formDisplayBox->spriteResource[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTilesFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], narc, form_display_box_NCGR_lz, TRUE, form_display_box_NCGR_lz + FORMMAIN_GRAPHIC_ID, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEnd(formDisplayBox->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(formDisplayBox->spriteResource[SPRITE_RESOURCE_CHAR]);

    formDisplayBox->spriteResource[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPaletteFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], narc, form_display_box_NCLR, FALSE, form_display_box_NCLR + FORMMAIN_GRAPHIC_ID, NNS_G2D_VRAM_TYPE_2DMAIN, 1, heapID);

    SpriteTransfer_RequestPlttFreeSpace(formDisplayBox->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResource_ReleaseData(formDisplayBox->spriteResource[SPRITE_RESOURCE_PLTT]);

    formDisplayBox->spriteResource[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_AddFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], narc, form_display_box_cell_NCER_lz, TRUE, form_display_box_cell_NCER_lz + FORMMAIN_GRAPHIC_ID, SPRITE_RESOURCE_CELL, heapID);
    formDisplayBox->spriteResource[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_AddFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], narc, form_display_box_anim_NANR_lz, TRUE, form_display_box_anim_NANR_lz + FORMMAIN_GRAPHIC_ID, SPRITE_RESOURCE_ANIM, heapID);
}

void FreeBoxSpriteResources(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics)
{
    PokedexGraphicData *graphicData = formMainGraphics->graphicData;

    SpriteTransfer_ResetCharTransfer(formDisplayBox->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(formDisplayBox->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], formDisplayBox->spriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], formDisplayBox->spriteResource[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], formDisplayBox->spriteResource[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], formDisplayBox->spriteResource[SPRITE_RESOURCE_ANIM]);
}

void AnimateSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID)
{
    SpriteResourcesHeader spriteResourcesHeader;
    SpriteListTemplate spriteListTemplate;
    PokedexGraphicData *graphicData = formMainGraphics->graphicData;
    int x, y;

    SpriteResourcesHeader_Init(&spriteResourcesHeader, form_display_box_NCGR_lz + FORMMAIN_GRAPHIC_ID, form_display_box_NCLR + FORMMAIN_GRAPHIC_ID, form_display_box_cell_NCER_lz + FORMMAIN_GRAPHIC_ID, form_display_box_anim_NANR_lz + FORMMAIN_GRAPHIC_ID, 0xffffffff, 0xffffffff, FALSE, 3, graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], graphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    spriteListTemplate.list = graphicData->spriteList;
    spriteListTemplate.resourceData = &spriteResourcesHeader;
    spriteListTemplate.priority = 32;
    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteListTemplate.heapID = heapID;
    spriteListTemplate.position.x = 0;
    spriteListTemplate.position.y = 0;

    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        SpriteEndXY(spriteIndex, &x, &y);
        spriteListTemplate.position.x = x << FX32_SHIFT;
        spriteListTemplate.position.y = (y + 8) << FX32_SHIFT;

        formDisplayBox->boxSprite[spriteIndex] = SpriteList_Add(&spriteListTemplate);

        if (spriteIndex % 2 == 0) {
            Sprite_SetAnim(formDisplayBox->boxSprite[spriteIndex], 0);
        } else {
            Sprite_SetAnim(formDisplayBox->boxSprite[spriteIndex], 2);
        }
    }

    spriteListTemplate.position.x = ARROW_X << FX32_SHIFT;
    spriteListTemplate.position.y = ARROW_Y << FX32_SHIFT;
    spriteListTemplate.priority = 0;

    formDisplayBox->arrowSprite = SpriteList_Add(&spriteListTemplate);

    Sprite_SetAnim(formDisplayBox->arrowSprite, 1);
    Sprite_SetAnimateFlag(formDisplayBox->arrowSprite, 1);
    Sprite_SetExplicitPriority(formDisplayBox->arrowSprite, 0);

    if (formMainData->numFormsSeen <= 1) {
        Sprite_SetDrawFlag(formDisplayBox->arrowSprite, FALSE);
    }
}

void FreeSprites(FormDisplayBox *formDisplayBox)
{
    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        Sprite_Delete(formDisplayBox->boxSprite[spriteIndex]);
    }

    Sprite_Delete(formDisplayBox->arrowSprite);
}

void InitBlendTransition(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, BOOL isEntering)
{
    SetSpriteOAMModesXLU(formDisplayBox);

    if (ov21_021E2A54(formMainData->mainScreen)) {
        if (isEntering) {
            PokedexGraphics_InitBlendTransition(&formMainGraphics->graphicData->blendMain, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0);
        } else {
            PokedexGraphics_InitBlendTransition(&formMainGraphics->graphicData->blendMain, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0);
        }
    }

    BlendPokemonSprite(formMainGraphics);
}

BOOL AdvanceBlendTransition(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, BOOL isEntering)
{
    BOOL transitionComplete;

    if (ov21_021E2A54(formMainData->mainScreen)) {
        transitionComplete = PokedexGraphics_TakeBlendTransitionStep(&formMainGraphics->graphicData->blendMain);
    } else {
        transitionComplete = PokedexGraphics_BlendTransitionComplete(&formMainGraphics->graphicData->blendMain);
    }

    if (transitionComplete == TRUE) {
        if (isEntering == TRUE) {
            SetSpriteOAMModesNormal(formDisplayBox);
        } else {
            HidePokemonSprite(formMainGraphics);
        }
    } else {
        BlendPokemonSprite(formMainGraphics);
    }

    return transitionComplete;
}

void SetSpriteOAMModesXLU(FormDisplayBox *formDisplayBox)
{
    int i;

    for (i = 0; i < NUM_VISIBLE_SPRITES; i++) {
        Sprite_SetExplicitOAMMode(formDisplayBox->boxSprite[i], GX_OAM_MODE_XLU);
    }

    Sprite_SetExplicitOAMMode(formDisplayBox->arrowSprite, GX_OAM_MODE_XLU);

    for (i = 0; i < 2; i++) {
        sub_02012AF0(formDisplayBox->textData[i]->fontOAM, GX_OAM_MODE_XLU);
    }
}

void SetSpriteOAMModesNormal(FormDisplayBox *formDisplayBox)
{
    int i;

    for (i = 0; i < NUM_VISIBLE_SPRITES; i++) {
        Sprite_SetExplicitOAMMode(formDisplayBox->boxSprite[i], GX_OAM_MODE_NORMAL);
    }

    Sprite_SetExplicitOAMMode(formDisplayBox->arrowSprite, GX_OAM_MODE_NORMAL);

    for (i = 0; i < 2; i++) {
        sub_02012AF0(formDisplayBox->textData[i]->fontOAM, GX_OAM_MODE_NORMAL);
    }
}

void BlendPokemonSprite(FormMainGraphics *formMainGraphics)
{
    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        PokedexGraphics_BlendPokemonSprite(formMainGraphics->graphicData, &formMainGraphics->graphicData->blendMain, spriteIndex);
    }
}

void InitBoxTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics)
{
    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        InitBoxResourceTypeTransform(formDisplayBox, formMainGraphics, -HW_LCD_WIDTH, 0, spriteIndex);
    }
}

BOOL AdvanceBoxTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics)
{
    int i;
    BOOL transformComplete;

    if (formMainGraphics->boxMoving == FALSE) {
        return TRUE;
    }

    for (i = 0; i < NUM_VISIBLE_SPRITES; i++) {
        transformComplete = BoxTransformStep(formDisplayBox, formMainGraphics, i);
    }

    for (i = 0; i < 2; i++) {
        sub_02012938(formDisplayBox->textData[i]->fontOAM);
    }

    return transformComplete;
}

void InitBoxResourceTypeTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, int xOffset, int yOffset, int spriteIndex)
{
    int centerX;
    int centerY;
    int x;
    int y;
    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);

    SpriteEndXY(spriteIndex, &x, &y);
    PokemonGraphics_GetSpriteCenterXY(formMainGraphics->graphicData, &centerX, &centerY, newSpriteIndex);
    PokedexGraphics_InitTransformation(&formDisplayBox->formBoxTransformation[spriteIndex], x + xOffset, x, y + yOffset, y, TRANSITION_FRAMES);

    formDisplayBox->deltaY[spriteIndex] = centerY - y;
}

BOOL BoxTransformStep(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, int spriteIndex);

int SpeciesFormCategory(enum Species species, const FormMainData *formMainData);

int NumberFormsSeen(enum Species species, const FormMainData *formMainData);

int SpeciesGenderFormCategory(enum Species species, const FormMainData *formMainData);

void DisplaySpeciesSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayBurmySprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayWormadamSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayShellosSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayGastrodonSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayUnownSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayDeoxysSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayShayminSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayGiratinaSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayRotomSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void LoadBoxText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex);

void DisplayNextFormText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex);

void DisplayFormText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex, int spriteIndex, int textIndex);

int SpeciesGenderMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int SpeciesMaleMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int SpeciesFemaleMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int BlankMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int BurmyFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int WormadamFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int ShellosFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int GastrodonFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int UnownFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int DeoxysFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int ShayminFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int GiratinaFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

int RotomFormMessage(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formIndex);

static inline int SwapSpriteIndex(int boxIndex, int spriteIndex)
{
    if (boxIndex == 0) {
        return spriteIndex;
    }

    spriteIndex -= 2;

    if (spriteIndex < 0) {
        spriteIndex += NUM_VISIBLE_SPRITES;
    }

    return spriteIndex;
}

void SpriteEndXY(int spriteIndex, int *x, int *y);

int FormMessageID(FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int formCategory, int formIndex);

void FreeTextData(FormDisplayBox *formDisplayBox);

void ResetArrow(FormDisplayBox *formDisplayBox);

void AdvanceArrow(FormDisplayBox *formDisplayBox);
