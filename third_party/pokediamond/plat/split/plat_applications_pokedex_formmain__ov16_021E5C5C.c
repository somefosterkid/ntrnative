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

BOOL FormMain_NextForm(PokedexScreenManager *screenMan, int formDelta)
{
    FormMainData *formMainData = screenMan->pageData;
    FormMainGraphics *formMainGraphics = screenMan->pageGraphics;

    if (formMainGraphics->boxMoving == TRUE) {
        return FALSE;
    }

    int previousFormIndex = formMainData->formIndex;
    formMainData->formIndex = NextFormIndex(formMainData->formCategory, formMainData->formIndex, formDelta, formMainData->numFormsSeen);

    if (previousFormIndex != formMainData->formIndex) {
        return TRUE;
    }

    return FALSE;
}

FormMainData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp)
{
    FormMainData *formMainData = Heap_Alloc(heapID, sizeof(FormMainData));

    GF_ASSERT(formMainData);
    memset(formMainData, 0, sizeof(FormMainData));

    formMainData->unk_00 = ov21_021D138C(pokedexApp);
    formMainData->sortData = PokedexMain_GetSortData(pokedexApp);
    formMainData->mainScreen = ov21_021D1410(pokedexApp, 5);

    return formMainData;
}

FormMainGraphics *LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp)
{
    FormMainGraphics *formMainGraphics = Heap_Alloc(heapID, sizeof(FormMainGraphics));

    GF_ASSERT(formMainGraphics);
    memset(formMainGraphics, 0, sizeof(FormMainGraphics));

    formMainGraphics->graphicData = PokedexMain_GetGraphicData(pokedexApp);

    return formMainGraphics;
}

void FreeFormMainData(FormMainData *formMainData)
{
    GF_ASSERT(formMainData);
    Heap_Free(formMainData);
}

void FreeFormMainGraphics(FormMainGraphics *formMainGraphics)
{
    GF_ASSERT(formMainGraphics);
    Heap_Free(formMainGraphics);
}

int NumStates(void)
{
    return 0;
}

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

int NextFormIndex(int formCategory, int formIndex, int formDelta, int numFormsSeen)
{
    return CalcNextFormIndex(formIndex, numFormsSeen, formDelta);
}

BOOL FormMainDataEnter(PokedexDataManager *dataMan, void *data)
{
    FormMainData *formMainData = data;
    enum Species species = PokedexSort_CurrentSpecies(formMainData->sortData);

    formMainData->formCategory = SpeciesFormCategory(species, formMainData);
    formMainData->numFormsSeen = NumberFormsSeen(species, formMainData);
    formMainData->formIndex = 0;

    return TRUE;
}

BOOL FormMainDataUpdate(PokedexDataManager *dataMan, void *data)
{
    return dataMan->exit == TRUE;
}

BOOL FormMainDataExit(PokedexDataManager *dataMan, void *data)
{
    return TRUE;
}

BOOL FormMainGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const FormMainData *formMainData = data;
    FormMainGraphics *formMainGraphics = graphics;
    FormDisplayBox *formDisplayBox = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(FormDisplayBox));
        memset(graphicsMan->pageGraphics, 0, sizeof(FormDisplayBox));
        formDisplayBox = graphicsMan->pageGraphics;
        formDisplayBox->formCategory = formMainData->formCategory;
        formMainGraphics->boxMoving = FALSE;
        formMainGraphics->boxStationary = FALSE;
        graphicsMan->state++;
        break;
    case 1:
        LoadGraphics(formDisplayBox, formMainGraphics, formMainData, graphicsMan->heapID);
        InitBlendTransition(formDisplayBox, formMainGraphics, formMainData, TRUE);
        graphicsMan->state++;
        break;
    case 2:
        if (AdvanceBlendTransition(formDisplayBox, formMainGraphics, formMainData, TRUE)) {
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

BOOL FormMainGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const FormMainData *formMainData = data;
    FormMainGraphics *formMainGraphics = graphics;
    FormDisplayBox *formDisplayBox = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        if (formMainData->formIndex != formDisplayBox->formIndex) {
            formDisplayBox->formIndex = formMainData->formIndex;
            formDisplayBox->boxIndex = (formDisplayBox->boxIndex + 1) % 2;
            InitBoxTransform(formDisplayBox, formMainGraphics);
            ResetArrow(formDisplayBox);
            formMainGraphics->boxMoving = TRUE;
            Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            graphicsMan->state++;
        }
        break;
    case 1:
        if (AdvanceBoxTransform(formDisplayBox, formMainGraphics) == TRUE) {
            formMainGraphics->boxStationary = TRUE;
            graphicsMan->state++;
        }
        break;
    case 2:
        if (formMainGraphics->boxStationary == TRUE) {
            DisplayNextFormText(formDisplayBox, formMainGraphics, formMainData, graphicsMan->heapID, formMainData->formCategory, formMainData->formIndex);
            DisplayNextFormSprite(formDisplayBox, formMainGraphics, formMainData);
            formMainGraphics->boxStationary = FALSE;
            formMainGraphics->boxMoving = FALSE;
            graphicsMan->state = 0;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    AdvanceArrow(formDisplayBox);

    return FALSE;
}

BOOL FormMainGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const FormMainData *formMainData = data;
    FormMainGraphics *formMainGraphics = graphics;
    FormDisplayBox *formDisplayBox = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        InitBlendTransition(formDisplayBox, formMainGraphics, formMainData, FALSE);
        graphicsMan->state++;
        break;
    case 1:
        if (AdvanceBlendTransition(formDisplayBox, formMainGraphics, formMainData, FALSE)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        FreeGraphics(formDisplayBox, formMainGraphics);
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

void LoadGraphics(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData, enum HeapID heapID)
{
    DisplaySpecies(formDisplayBox, formMainGraphics, formMainData);
    LoadBoxSpriteResources(formDisplayBox, formMainGraphics, heapID);
    LoadBackgroundTilemaps(formMainGraphics, heapID);
    AnimateSprites(formDisplayBox, formMainGraphics, formMainData, heapID);
    LoadBoxText(formDisplayBox, formMainGraphics, formMainData, heapID, formMainData->formCategory, formMainData->formIndex);
}

void FreeGraphics(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics)
{
    FreeTextData(formDisplayBox);
    FreeSprites(formDisplayBox);
    FreeBoxSpriteResources(formDisplayBox, formMainGraphics);
}

void LoadBackgroundTilemaps(FormMainGraphics *formMainGraphics, enum HeapID heapID)
{
    NNSG2dScreenData *screenData;

    PokedexGraphics_LoadGraphicNarcCharacterData(formMainGraphics->graphicData, entry_main_NCGR_lz, formMainGraphics->graphicData->bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, heapID);

    void *tilemap = PokedexGraphics_GetGraphicNarcTilemapData(formMainGraphics->graphicData, info_main_NSCR_lz, TRUE, &screenData, heapID);

    Bg_LoadToTilemapRect(formMainGraphics->graphicData->bgConfig, BG_LAYER_MAIN_3, screenData->rawData, 0, 0, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemap);
    Bg_ScheduleTilemapTransfer(formMainGraphics->graphicData->bgConfig, BG_LAYER_MAIN_3);
}

void DisplaySpecies(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData)
{
    enum Species species = PokedexSort_CurrentSpecies(formMainData->sortData);

    DisplayPokemonSprites(formDisplayBox, formMainGraphics, formMainData, species, formMainData->formCategory, formMainData->formIndex, SPRITEINDEX_CURRENT_FRONT);

    int nextFormIndex = NextFormIndex(formMainData->formCategory, formMainData->formIndex, 1, formMainData->numFormsSeen);
    DisplayPokemonSprites(formDisplayBox, formMainGraphics, formMainData, species, formMainData->formCategory, nextFormIndex, SPRITEINDEX_PREVIOUS_FRONT);

    for (int spriteIndex = 0; spriteIndex < NUM_VISIBLE_SPRITES; spriteIndex++) {
        PokedexGraphics_SetPokemonSpriteHide(formMainGraphics->graphicData, TRUE, spriteIndex);
    }
}

void DisplayNextFormSprite(FormDisplayBox *formDisplayBox, FormMainGraphics *formMainGraphics, const FormMainData *formMainData)
{
    enum Species species = PokedexSort_CurrentSpecies(formMainData->sortData);
    int nextFormIndex = NextFormIndex(formMainData->formCategory, formMainData->formIndex, 1, formMainData->numFormsSeen);
    DisplayPokemonSprites(formDisplayBox, formMainGraphics, formMainData, species, formMainData->formCategory, nextFormIndex, SPRITEINDEX_PREVIOUS_FRONT);
}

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
