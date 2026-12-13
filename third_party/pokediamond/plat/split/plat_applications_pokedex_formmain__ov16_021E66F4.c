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

void HidePokemonSprite(FormMainGraphics *formMainGraphics);

void LoadBoxSpriteResources(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, enum HeapID heapID);

void FreeBoxSpriteResources(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);

void AnimateSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID);

void FreeSprites(FormDisplayBox *formDisplayBox);

void InitBlendTransition(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, BOOL isEntering);

BOOL AdvanceBlendTransition(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, BOOL isEntering);

void SetSpriteOAMModesXLU(FormDisplayBox *formDisplayBox);

void SetSpriteOAMModesNormal(FormDisplayBox *formDisplayBox);

void BlendPokemonSprite(FormMainGraphics *formMainGraphics);

void InitBoxTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);

BOOL AdvanceBoxTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics);

void InitBoxResourceTypeTransform(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, int xOffset, int yOffset, int spriteIndex);

BOOL BoxTransformStep(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, int spriteIndex);

int SpeciesFormCategory(enum Species species, const FormMainData *formMainData);

int NumberFormsSeen(enum Species species, const FormMainData *formMainData);

int SpeciesGenderFormCategory(enum Species species, const FormMainData *formMainData)
{
    enum GenderRatio genderRatio = SpeciesData_GetSpeciesValue(species, SPECIES_DATA_GENDER_RATIO);

    if (genderRatio == GENDER_RATIO_MALE_ONLY) {
        return FORMCATEGORY_MALE_ONLY;
    }

    if (genderRatio == GENDER_RATIO_FEMALE_ONLY) {
        return FORMCATEGORY_FEMALE_ONLY;
    }

    if (genderRatio == GENDER_RATIO_NO_GENDER) {
        return FORMCATEGORY_GENDERLESS;
    }

    if (PokedexSort_NumGendersVisible(formMainData->sortData, species) == 1) {
        genderRatio = PokedexSort_Gender(formMainData->sortData, species, 0);
        GF_ASSERT(genderRatio != -1);

        if (genderRatio == GENDER_RATIO_MALE_ONLY) {
            return FORMCATEGORY_MALE_ONLY;
        }

        if (genderRatio == GENDER_RATIO_FEMALE_ONLY) {
            return FORMCATEGORY_FEMALE_ONLY;
        }

        if (genderRatio == GENDER_RATIO_NO_GENDER) {
            return FORMCATEGORY_GENDERLESS;
        }
    }

    return FORMCATEGORY_GENDER;
}

void DisplaySpeciesSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;

    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int gender = PokedexMain_DisplaySpeciesSprite(formMainGraphics->graphicData, formMainData->sortData, species, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(gender != -1);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    gender = PokedexMain_DisplaySpeciesSprite(formMainGraphics->graphicData, formMainData->sortData, species, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(gender != -1);
}

void DisplayBurmySprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;
    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int form = PokedexMain_DisplayBurmySprite(formMainGraphics->graphicData, formMainData->sortData, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    form = PokedexMain_DisplayBurmySprite(formMainGraphics->graphicData, formMainData->sortData, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);
}

void DisplayWormadamSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;
    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int form = PokedexMain_DisplayWormadamSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    form = PokedexMain_DisplayWormadamSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);
}

void DisplayShellosSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;
    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int form = PokedexMain_DisplayShellosSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    form = PokedexMain_DisplayShellosSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);
}

void DisplayGastrodonSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;
    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int form = PokedexMain_DisplayGastrodonSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    form = PokedexMain_DisplayGastrodonSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);
}

void DisplayUnownSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;
    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int form = PokedexMain_DisplayUnownSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    form = PokedexMain_DisplayUnownSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != -1);
}

void DisplayDeoxysSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex)
{
    int x, y;
    SpriteEndXY(spriteIndex, &x, &y);

    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex);
    int form = PokedexMain_DisplayDeoxysSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_FRONT, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != 15);

    SpriteEndXY(spriteIndex + 1, &x, &y);

    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, spriteIndex + 1);
    form = PokedexMain_DisplayDeoxysSprite(formMainGraphics->graphicData, formMainData->sortData, FACE_BACK, x, y, formIndex, newSpriteIndex);
    GF_ASSERT(form != 15);
}

void DisplayShayminSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayGiratinaSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void DisplayRotomSprites(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, int species, int formIndex, int spriteIndex);

void LoadBoxText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex)
{
    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, SPRITEINDEX_CURRENT_FRONT);
    DisplayFormText(formDisplayBox, formMainGraphics, formMainData, heapID, formCategory, formIndex, newSpriteIndex, 0);

    int nextFormIndex = NextFormIndex(formCategory, formIndex, 1, formMainData->numFormsSeen);
    newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, SPRITEINDEX_PREVIOUS_FRONT);
    DisplayFormText(formDisplayBox, formMainGraphics, formMainData, heapID, formCategory, nextFormIndex, newSpriteIndex, 1);
}

void DisplayNextFormText(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID, int formCategory, int formIndex)
{
    int nextFormIndex = NextFormIndex(formCategory, formIndex, 1, formMainData->numFormsSeen);
    int newSpriteIndex = SwapSpriteIndex(formDisplayBox->boxIndex, SPRITEINDEX_PREVIOUS_FRONT);
    int textIndex = (formDisplayBox->boxIndex + 1) % 2;

    PokedexTextManager_FreeTextData(formDisplayBox->textData[textIndex]);
    DisplayFormText(formDisplayBox, formMainGraphics, formMainData, heapID, formCategory, nextFormIndex, newSpriteIndex, textIndex);
}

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
