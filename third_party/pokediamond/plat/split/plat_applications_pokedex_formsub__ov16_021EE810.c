#include "applications/pokedex/formsub.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/formmain.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

/*
 * Pokedex Forms Page Sub Screen
 */

// constants used in this file
#define FORMSUB_GRAPHIC_ID 13000
// form button constants
#define BUTTON_X             128
#define BUTTON_Y             144
#define BUTTON_WIDTH         228
#define BUTTON_HEIGHT        64
#define BUTTON_HITBOX_WIDTH  240
#define BUTTON_HITBOX_HEIGHT 80

enum FormSubButtons {
    FORMSUB_ANOTHER = 0,
    MAX_FORMSUBBUTTONS,
};

typedef struct FormSubData {
    int *unk_00;
    PokedexSortData *sortData;
    PokedexScreenManager *subScreen;
    PokedexScreenManager *mainScreen;
} FormSubData;

typedef struct Context {
    void *formSubData;
    void *formSubPageData;
} Context;

typedef struct FormSubPageData {
    TouchScreenActions *buttonTouchScreenActions;
    TouchScreenHitTable *buttonHitTable;
    Context context;
    enum TouchScreenButtonState buttonState[MAX_FORMSUBBUTTONS];
    BOOL buttonPressed;
} FormSubPageData;

typedef struct FormSubGraphics {
    Sprite *buttonSprite;
    PokedexTextData *buttonText;
    SpriteResource *buttonSpriteResource[MAX_SPRITE_RESOURCE_GEN4];
    Sprite *unused[4];
    int backgroundState;
    void *paletteFile;
} FormSubGraphics;

FormSubData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp);
PokedexGraphicData **LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp);
UnkStruct_ov21_021D4660 *ScreenStates(enum HeapID heapID, PokedexApp *pokedexApp);
void FreeFormSubData(FormSubData *formSubData);
void FreeGraphicData(PokedexGraphicData **graphicData);
void FreeScreenStates(UnkStruct_ov21_021D4660 *param0);
int NumStates(void);
BOOL FormSubDataEnter(PokedexDataManager *dataMan, void *data);
BOOL FormSubDataUpdate(PokedexDataManager *dataMan, void *data);
BOOL FormSubDataExit(PokedexDataManager *dataMan, void *data);
BOOL FormSubGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL FormSubGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL FormSubGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void SetSpriteOAMModesXLU(FormSubGraphics *formSubGraphics);
void SetSpriteOAMModesNormal(FormSubGraphics *formSubGraphics);
void InitBlendTransition(FormSubGraphics *formSubGraphics, PokedexGraphicData **param1, const FormSubData *formSubData, BOOL isEntering);
BOOL AdvanceBlendTransition(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, const FormSubData *formSubData, BOOL isEntering);
void SetTouchScreen(FormSubPageData *formSubPageData, FormSubData *formSubData, enum HeapID heapID);
void SetButtonOutOfBounds(FormSubPageData *formSubPageData);
void RunButtonAction(FormSubPageData *formSubPageData, FormSubData *formSubData);
void FreeTouchScreen(FormSubPageData *formSubPageData);
void ButtonTouchActions(u32 button, enum TouchScreenButtonState touchScreenButtonState, void *data);
void UpdateButtonText(Sprite *sprite, PokedexTextData *textData, int y, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed);
void UpdateButtonDisplay(PokedexGraphicData **graphicData, FormSubGraphics *formSubGraphics, const FormSubPageData *formSubPageData, enum HeapID heapID);
void AdvanceMainScreen(const FormSubData *formSubData);
void CheckButtonKeyHeld(FormSubPageData *formSubPageData, FormSubData *formSubData);
void CursorToButton(PokedexGraphicData **graphicdata, const FormSubData *formSubData);
void TransformCursor(PokedexGraphicData **graphicdata, int x, int y, int width, int height);
void LoadFormSubGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);
void FreeGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);
void LoadBackgroundTilemaps(PokedexGraphicData **graphicData, enum HeapID heapID);
void LoadButtonSprite(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);
void FreeButtonSpriteResource(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData);
void AnimateSprites(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);
void FreeButtonSprite(FormSubGraphics *formSubGraphics);
void LoadButtonText(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);
void FreeTextData(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData);
void UpdateButtonGraphics(PokedexGraphicData **graphicData, Sprite *sprite, PokedexTextData *textData, int buttonState, int y, int destAddr, int *backgroundState, enum HeapID heapID, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed, void **paletteFile);

void FormSub_Init(PokedexScreenManager *screenMan, PokedexApp *pokedexApp, enum HeapID heapID);

void FormSub_Free(PokedexScreenManager *screenMan);

FormSubData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp);

PokedexGraphicData **LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp);

UnkStruct_ov21_021D4660 *ScreenStates(enum HeapID heapID, PokedexApp *param1);

void FreeFormSubData(FormSubData *formSubData);

void FreeGraphicData(PokedexGraphicData **graphicData);

void FreeScreenStates(UnkStruct_ov21_021D4660 *param0);

int NumStates(void);

BOOL FormSubDataEnter(PokedexDataManager *dataMan, void *data);

BOOL FormSubDataUpdate(PokedexDataManager *dataMan, void *data);

BOOL FormSubDataExit(PokedexDataManager *dataMan, void *data)
{
    FormSubPageData *formSubPageData = dataMan->pageData;

    FreeTouchScreen(formSubPageData);
    Heap_Free(formSubPageData);

    return TRUE;
}

BOOL FormSubGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const FormSubData *formSubData = data;
    PokedexGraphicData **graphicData = graphics;
    FormSubGraphics *formSubGraphics = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(FormSubGraphics));
        memset(graphicsMan->pageGraphics, 0, sizeof(FormSubGraphics));
        graphicsMan->state++;
        break;
    case 1:
        LoadFormSubGraphics(formSubGraphics, graphicData, graphicsMan->heapID);
        InitBlendTransition(formSubGraphics, graphicData, formSubData, TRUE);
        graphicsMan->state++;
        break;
    case 2:
        if (AdvanceBlendTransition(formSubGraphics, graphicData, formSubData, TRUE)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        PokedexGraphics_SetStaticCursorSize(&(*graphicData)->cursorGraphics, FALSE);
        return TRUE;
    default:
        break;
    }

    return FALSE;
}

BOOL FormSubGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const FormSubData *formSubData = data;
    const FormSubPageData *formSubPageData = dataMan->pageData;
    PokedexGraphicData **graphicData = graphics;
    FormSubGraphics *formSubGraphics = graphicsMan->pageGraphics;

    if (ov21_021E33AC(formSubData->subScreen)) {
        UpdateButtonDisplay(graphicData, formSubGraphics, formSubPageData, graphicsMan->heapID);
        CursorToButton(graphicData, formSubData);
    }

    return FALSE;
}

BOOL FormSubGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const FormSubData *formSubData = data;
    PokedexGraphicData **graphicData = graphics;
    FormSubGraphics *formSubGraphics = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        PokedexGraphics_SetStaticCursorSize(&(*graphicData)->cursorGraphics, TRUE);
        InitBlendTransition(formSubGraphics, graphicData, formSubData, FALSE);
        graphicsMan->state++;
        break;
    case 1:
        if (AdvanceBlendTransition(formSubGraphics, graphicData, formSubData, FALSE)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        FreeGraphics(formSubGraphics, graphicData, graphicsMan->heapID);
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

void SetSpriteOAMModesXLU(FormSubGraphics *formSubGraphics)
{
    Sprite_SetExplicitOAMMode(formSubGraphics->buttonSprite, GX_OAM_MODE_XLU);
    sub_02012AF0(formSubGraphics->buttonText->fontOAM, GX_OAM_MODE_XLU);
}

void SetSpriteOAMModesNormal(FormSubGraphics *formSubGraphics)
{
    Sprite_SetExplicitOAMMode(formSubGraphics->buttonSprite, GX_OAM_MODE_NORMAL);
    sub_02012AF0(formSubGraphics->buttonText->fontOAM, GX_OAM_MODE_NORMAL);
}

void InitBlendTransition(FormSubGraphics *formSubGraphics, PokedexGraphicData **param1, const FormSubData *formSubData, BOOL isEntering)
{
    SetSpriteOAMModesXLU(formSubGraphics);

    if (ov21_021E33A4(formSubData->subScreen)) {
        if (isEntering) {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendSub, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 1);
        } else {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendSub, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 1);
        }
    }
}

BOOL AdvanceBlendTransition(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, const FormSubData *formSubData, BOOL isEntering)
{
    BOOL transitionComplete;

    if (ov21_021E33A4(formSubData->subScreen)) {
        transitionComplete = PokedexGraphics_TakeBlendTransitionStep(&(*graphicData)->blendSub);
    } else {
        transitionComplete = BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN);
    }

    if (transitionComplete) {
        if (isEntering) {
            SetSpriteOAMModesNormal(formSubGraphics);
        }

        return TRUE;
    }

    return FALSE;
}

void SetTouchScreen(FormSubPageData *formSubPageData, FormSubData *formSubData, enum HeapID heapID)
{
    formSubPageData->buttonHitTable = Heap_Alloc(heapID, sizeof(TouchScreenHitTable));

    PokedexMain_SetHitTableRect(formSubPageData->buttonHitTable, BUTTON_Y - (BUTTON_HITBOX_HEIGHT / 2), BUTTON_Y + (BUTTON_HITBOX_HEIGHT / 2), BUTTON_X - (BUTTON_HITBOX_WIDTH / 2), BUTTON_X + (BUTTON_HITBOX_WIDTH / 2));

    formSubPageData->context.formSubData = formSubData;
    formSubPageData->context.formSubPageData = formSubPageData;
    formSubPageData->buttonTouchScreenActions = TouchScreenActions_RegisterHandler(formSubPageData->buttonHitTable, 1, ButtonTouchActions, &formSubPageData->context, heapID);
}

void SetButtonOutOfBounds(FormSubPageData *formSubPageData)
{
    formSubPageData->buttonState[FORMSUB_ANOTHER] = TOUCH_BUTTON_HELD_OUT_OF_BOUNDS;
}

void RunButtonAction(FormSubPageData *formSubPageData, FormSubData *formSubData)
{
    TouchScreenActions_HandleAction(formSubPageData->buttonTouchScreenActions);

    if (formSubPageData->buttonPressed) {
        formSubPageData->buttonState[FORMSUB_ANOTHER] = TOUCH_BUTTON_HELD;
    }
}

void FreeTouchScreen(FormSubPageData *formSubPageData)
{
    TouchScreenActions_Free(formSubPageData->buttonTouchScreenActions);
    Heap_Free(formSubPageData->buttonHitTable);

    formSubPageData->buttonHitTable = NULL;
}

void ButtonTouchActions(u32 button, enum TouchScreenButtonState touchScreenButtonState, void *data);

void LoadFormSubGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void FreeGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void LoadBackgroundTilemaps(PokedexGraphicData **graphicData, enum HeapID heapID);

void LoadButtonSprite(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeButtonSpriteResource(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData);

void AnimateSprites(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeButtonSprite(FormSubGraphics *formSubGraphics);

void LoadButtonText(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeTextData(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData);

void UpdateButtonGraphics(PokedexGraphicData **graphicData, Sprite *sprite, PokedexTextData *textData, int buttonState, int y, int destAddr, int *backgroundState, enum HeapID heapID, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed, void **paletteFile);

void UpdateButtonText(Sprite *sprite, PokedexTextData *textData, int y, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed);

void UpdateButtonDisplay(PokedexGraphicData **graphicData, FormSubGraphics *formSubGraphics, const FormSubPageData *formSubPageData, enum HeapID heapID);

void CheckButtonKeyHeld(FormSubPageData *formSubPageData, FormSubData *formSubData);

void CursorToButton(PokedexGraphicData **graphicdata, const FormSubData *formSubData);

void TransformCursor(PokedexGraphicData **graphicdata, int x, int y, int width, int height);

void AdvanceMainScreen(const FormSubData *formSubData);
