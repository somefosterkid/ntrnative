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

void LoadFormSubGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID)
{
    LoadBackgroundTilemaps(graphicData, heapID);
    LoadButtonSprite(formSubGraphics, graphicData, heapID);
    AnimateSprites(formSubGraphics, graphicData, heapID);
    LoadButtonText(formSubGraphics, graphicData, heapID);
}

void FreeGraphics(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID)
{
    PokedexGraphics_LoadGraphicNarcPaletteData(*graphicData, background_sub_2_NCLR, PAL_LOAD_SUB_BG, 4 * 32, 32, heapID);
    FreeButtonSprite(formSubGraphics);
    FreeTextData(formSubGraphics, graphicData);
    FreeButtonSpriteResource(formSubGraphics, graphicData);

    if (formSubGraphics->paletteFile) {
        Heap_Free(formSubGraphics->paletteFile);
    }
}

void LoadBackgroundTilemaps(PokedexGraphicData **graphicData, enum HeapID heapID)
{
    NNSG2dScreenData *screenData;

    PokedexGraphics_LoadGraphicNarcCharacterData(*graphicData, entry_sub_NCGR_lz, (*graphicData)->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, heapID);

    void *tilemap = PokedexGraphics_GetGraphicNarcTilemapData(*graphicData, forms_sub_NSCR_lz, TRUE, &screenData, heapID);

    Bg_LoadToTilemapRect((*graphicData)->bgConfig, BG_LAYER_SUB_2, screenData->rawData, 0, 0, screenData->screenWidth / 8, screenData->screenHeight / 8);
    Heap_Free(tilemap);
    Bg_ScheduleTilemapTransfer((*graphicData)->bgConfig, BG_LAYER_SUB_2);
}

void LoadButtonSprite(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID)
{
    PokedexGraphicData *graphicData = *pokedexGraphicData;
    NARC *narc = PokedexGraphics_GetNARC(graphicData);

    formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTilesFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], narc, size_buttons_pressed_NCGR_lz, TRUE, size_buttons_pressed_NCGR_lz + FORMSUB_GRAPHIC_ID, NNS_G2D_VRAM_TYPE_2DSUB, heapID);

    SpriteTransfer_RequestCharAtEnd(formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CHAR]);

    formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_AddFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], narc, size_buttons_pressed_cell_NCER_lz, TRUE, size_buttons_pressed_cell_NCER_lz + FORMSUB_GRAPHIC_ID, SPRITE_RESOURCE_CELL, heapID);
    formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_AddFrom(graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], narc, size_buttons_pressed_anim_NANR_lz, TRUE, size_buttons_pressed_anim_NANR_lz + FORMSUB_GRAPHIC_ID, SPRITE_RESOURCE_ANIM, heapID);
}

void FreeButtonSpriteResource(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData)
{
    PokedexGraphicData *graphicData = *pokedexGraphicData;

    SpriteTransfer_ResetCharTransfer(formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], formSubGraphics->buttonSpriteResource[SPRITE_RESOURCE_ANIM]);
}

void AnimateSprites(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID)
{
    SpriteResourcesHeader spriteResourcesHeader;
    SpriteListTemplate spriteListTemplate;
    PokedexGraphicData *graphicData = *pokedexGraphicData;

    SpriteResourcesHeader_Init(&spriteResourcesHeader, size_buttons_pressed_NCGR_lz + FORMSUB_GRAPHIC_ID, info_NCLR + 2100, size_buttons_pressed_cell_NCER_lz + FORMSUB_GRAPHIC_ID, size_buttons_pressed_anim_NANR_lz + FORMSUB_GRAPHIC_ID, 0xffffffff, 0xffffffff, FALSE, 2, graphicData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], graphicData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], graphicData->spriteResourceCollection[SPRITE_RESOURCE_CELL], graphicData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    spriteListTemplate.list = graphicData->spriteList;
    spriteListTemplate.resourceData = &spriteResourcesHeader;
    spriteListTemplate.priority = 31;
    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    spriteListTemplate.heapID = heapID;

    spriteListTemplate.position.x = BUTTON_X << FX32_SHIFT;
    spriteListTemplate.position.y = BUTTON_Y << FX32_SHIFT;
    spriteListTemplate.position.y += (HW_LCD_HEIGHT << FX32_SHIFT);

    formSubGraphics->buttonSprite = SpriteList_Add(&spriteListTemplate);

    Sprite_SetAnim(formSubGraphics->buttonSprite, 2);
}

void FreeButtonSprite(FormSubGraphics *formSubGraphics)
{
    Sprite_Delete(formSubGraphics->buttonSprite);
}

void LoadButtonText(FormSubGraphics *formSubGraphics, PokedexGraphicData **pokedexGraphicData, enum HeapID heapID);

void FreeTextData(FormSubGraphics *formSubGraphics, PokedexGraphicData **graphicData);

void UpdateButtonGraphics(PokedexGraphicData **graphicData, Sprite *sprite, PokedexTextData *textData, int buttonState, int y, int destAddr, int *backgroundState, enum HeapID heapID, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed, void **paletteFile);

void UpdateButtonText(Sprite *sprite, PokedexTextData *textData, int y, int textPaletteOffsetUnpressed, int textPaletteOffsetPressed);

void UpdateButtonDisplay(PokedexGraphicData **graphicData, FormSubGraphics *formSubGraphics, const FormSubPageData *formSubPageData, enum HeapID heapID);

void CheckButtonKeyHeld(FormSubPageData *formSubPageData, FormSubData *formSubData);

void CursorToButton(PokedexGraphicData **graphicdata, const FormSubData *formSubData);

void TransformCursor(PokedexGraphicData **graphicdata, int x, int y, int width, int height);

void AdvanceMainScreen(const FormSubData *formSubData);
