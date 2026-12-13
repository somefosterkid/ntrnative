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

void LoadFormSubGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void FreeGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void LoadBackgroundTilemaps(PokedexGraphicData **graphicData, enum HeapID heapID);

void LoadButtonSprite(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeButtonSpriteResource(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData);

void AnimateSprites(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeButtonSprite(FormSubGraphics *formSubGraphics);

void LoadButtonText(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeTextData(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData)
{
    PokedexTextManager_FreeTextData(formSubGraphics->buttonText);
}

void UpdateButtonGraphics(PokedexGraphicData **graphicData, Sprite *sprite, PokedexTextData *textData, int buttonState, int y, int destAddr, int *backgroundState, enum HeapID heapID, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed, void **paletteFile)
{
    NNSG2dPaletteData *paletteData;
    BOOL validFrame = FALSE;
    int memberIndex;

    ov21_021D144C(sprite, buttonState);
    UpdateButtonText(sprite, textData, y, textPaletteOffsetUnpressed, textPaletteOffsetPressed);

    switch (Sprite_GetAnimFrame(sprite)) {
    case 0:
    case 1:
        if (*backgroundState != 0) {
            validFrame = TRUE;
            memberIndex = background_sub_2_NCLR;
            *backgroundState = 0;
        }
        break;
    case 2:
        if (*backgroundState != 1) {
            validFrame = TRUE;
            memberIndex = background_sub_3_NCLR;
            *backgroundState = 1;
        }
        break;
    case 3:
        if (*backgroundState != 2) {
            validFrame = TRUE;
            memberIndex = background_sub_1_NCLR;
            *backgroundState = 2;
        }
        break;
    }

    if (validFrame) {
        if (*paletteFile) {
            Heap_Free(*paletteFile);
        }

        *paletteFile = PokedexGraphics_GetGraphicNarcPaletteData(*graphicData, memberIndex, &paletteData, heapID);

        GF_ASSERT(VramTransfer_Request(NNS_GFD_DST_2D_BG_PLTT_SUB, destAddr * 32, paletteData->pRawData, 32));
    }
}

void UpdateButtonText(Sprite *sprite, PokedexTextData *textData, int y, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed)
{
    PokedexMain_SetButtonY(sprite, textData, y);

    if ((int)Sprite_GetAnimFrame(sprite) < 2) {
        sub_02012AC0(textData->fontOAM, textPaletteOffsetUnpressed);
    } else {
        sub_02012AC0(textData->fontOAM, textPaletteOffsetPressed);
    }
}

void UpdateButtonDisplay(PokedexGraphicData **graphicData, FormSubGraphics *formSubGraphics, const FormSubPageData *formSubPageData, enum HeapID heapID)
{
    UpdateButtonGraphics(graphicData, formSubGraphics->buttonSprite, formSubGraphics->buttonText, formSubPageData->buttonState[FORMSUB_ANOTHER], -8, 4, &formSubGraphics->backgroundState, heapID, 4, 1, &formSubGraphics->paletteFile);
}

void CheckButtonKeyHeld(FormSubPageData *formSubPageData, FormSubData *formSubData)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        formSubPageData->buttonPressed = TRUE;
    }
}

void CursorToButton(PokedexGraphicData **graphicdata, const FormSubData *formSubData)
{
    if (ov21_021E33BC(formSubData->subScreen) == 1) {
        TransformCursor(graphicdata, BUTTON_X, BUTTON_Y, BUTTON_WIDTH, BUTTON_HEIGHT);
    }
}

void TransformCursor(PokedexGraphicData **graphicdata, int x, int y, int width, int height)
{
    PokedexGraphics_TransformCursor(*graphicdata, x, y, width, height);
}

void AdvanceMainScreen(const FormSubData *formSubData)
{
    FormMain_NextForm(formSubData->mainScreen, 1);
}
