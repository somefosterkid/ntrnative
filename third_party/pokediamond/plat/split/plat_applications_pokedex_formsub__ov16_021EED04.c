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

void LoadButtonText(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID)
{
    PokedexGraphicData *graphicData = *pokedexGraphicData;

    GF_ASSERT(formSubGraphics->buttonSprite);

    SpriteResource *spriteResource = SpriteResourceCollection_Find(graphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], info_NCLR + 2100);
    PokedexDisplayBox displayBox;

    displayBox.textMan = graphicData->textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(spriteResource, NULL);
    displayBox.y = -8;
    displayBox.spriteResourcePriority = 2;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    displayBox.heapID = heapID;

    int plttOffset = PlttTransfer_GetPlttOffset(displayBox.paletteProxy, NNS_G2D_VRAM_TYPE_2DSUB);

    // D/P pokedex text bank 0x266: "another form" 0x64
    Window *window = PokedexTextManager_NewWindow(graphicData->textMan, 16, 2);
    u32 strWidth = PokedexTextManager_DisplayMessage(graphicData->textMan, window, 0x266, 0x64, 0, 0);

    displayBox.x = -(strWidth / 2);
    displayBox.window = window;
    displayBox.sprite = formSubGraphics->buttonSprite;

    formSubGraphics->buttonText = PokedexTextManager_NextTextData(&displayBox);
    sub_02012A60(formSubGraphics->buttonText->fontOAM, plttOffset + 4);
    PokedexTextManager_FreeWindow(window);
}
