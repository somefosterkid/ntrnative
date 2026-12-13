#include "applications/pc_boxes/popup_graphics.h"

#include <nitro.h>

#include "generated/items.h"
#include "generated/pokemon_colors.h"
#include "generated/species.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"

#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "graphics.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "narc.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

typedef struct BoxSelectionAnimState {
    BoxPopupGraphics *popupGraphics;
    u8 state;
    u8 counter;
    BOOL unused_08;
} BoxSelectionAnimState;

typedef struct ItemInfoSlideState {
    BoxPopupGraphics *popupGraphics;
    BgConfig *bgConfig;
    fx32 yOffset;
    fx32 targetYOffset;
    fx32 yOffsetStep;
    u16 framesLeft;
    u16 state;
} ItemInfoSlideState;

int BoxPopupGraphics_GetFirstVisibleBoxID(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_ClearThumbnailCache(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_CacheThumbnail(BoxPopupGraphics *popupGraphics, u32 boxID);
void BoxPopupGraphics_LoadThumbnailToSlot(BoxPopupGraphics *popupGraphics, u32 slot, u32 boxID);
void BoxPopupGraphics_CreateThumbnailSprites(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_DeleteThumbnailSprites(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_RefreshThumbnails(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_DrawBoxName(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_ClearBoxName(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_DrawMonCounts(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_ClearMonCounts(BoxPopupGraphics *popupGraphics);
void BoxPopupGraphics_StartBoxSelectionAnim(BoxPopupGraphics *popupGraphics, enum BoxSelectionAnim anim);
void BoxSelectionAnim_Finish(SysTask *task, void *param);
BOOL BoxPopupGraphics_IsAnimDone(BoxPopupGraphics *popupGraphics);
void BoxSelectionAnim_OpenTask(SysTask *task, void *param);
void BoxSelectionAnim_CloseTask(SysTask *task, void *param);
void ItemInfoSlide_SlideInTask(SysTask *task, void *param);
void ItemInfoSlide_SlideOutTask(SysTask *task, void *param);
void BoxPopupGraphics_CreateItemIconSprite(BoxPopupGraphics *popupGraphics, u32 item);
void BoxPopupGraphics_SetItemIconY(BoxPopupGraphics *popupGraphics, fx32 y);
void BoxPopupGraphics_DeleteItemIconSprite(BoxPopupGraphics *popupGraphics);

BOOL BoxPopupGraphics_Init(BoxPopupGraphics *popupGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxPopupGraphics_LoadGraphics(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_Free(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_OpenBoxSelection(BoxPopupGraphics *popupGraphics);

BOOL BoxPopupGraphics_IsBoxSelectionOpen(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_ScrollBoxSelection(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_CloseBoxSelection(BoxPopupGraphics *popupGraphics);

BOOL BoxPopupGraphics_IsBoxSelectionOpen2(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_LoadBoxThumbnail(BoxPopupGraphics *popupGraphics, u32 boxID, u32 tileOffset, NNS_G2D_VRAM_TYPE vramType, NNSG2dImageProxy *imageProxy);

NNSG2dCellDataBank *BoxPopupGraphics_GetThumbnailCellBank(BoxPopupGraphics *popupGraphics);

int BoxPopupGraphics_GetFirstVisibleBoxID(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_ClearThumbnailCache(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_CacheThumbnail(BoxPopupGraphics *popupGraphics, u32 boxID);

void BoxPopupGraphics_LoadThumbnailToSlot(BoxPopupGraphics *popupGraphics, u32 slot, u32 boxID);

void BoxPopupGraphics_CreateThumbnailSprites(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_DeleteThumbnailSprites(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_RefreshThumbnails(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_DrawBoxName(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_ClearBoxName(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_DrawMonCounts(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_ClearMonCounts(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_StartBoxSelectionAnim(BoxPopupGraphics *popupGraphics, enum BoxSelectionAnim anim);

void BoxSelectionAnim_Finish(SysTask *task, void *param)
{
    BoxSelectionAnimState *animState = (BoxSelectionAnimState *)param;

    animState->popupGraphics->animTask = NULL;

    Heap_Free(animState);
    SysTask_Done(task);
}

BOOL BoxPopupGraphics_IsAnimDone(BoxPopupGraphics *popupGraphics)
{
    return popupGraphics->animTask == NULL;
}

void BoxSelectionAnim_OpenTask(SysTask *task, void *param)
{
    BoxSelectionAnimState *animState = (BoxSelectionAnimState *)param;
    BoxPopupGraphics *popupGraphics = animState->popupGraphics;

    switch (animState->state) {
    case BOX_SELECTION_OPEN_STATE_UNROLL:
        animState->counter += 1;

        if (animState->counter * 2 < BOX_SELECTION_HEIGHT) {
            u32 midRow = BOX_SELECTION_TOP_ROW + BOX_SELECTION_HEIGHT / 2;

            Bg_LoadToTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, popupGraphics->boxSelectionScreenData->rawData, 0, midRow - animState->counter, 32, animState->counter);
            Bg_CopyToTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, 0, midRow, 32, animState->counter, popupGraphics->boxSelectionScreenData->rawData, 0, BOX_SELECTION_HEIGHT - animState->counter, 32, BOX_SELECTION_HEIGHT);
        } else {
            Bg_LoadToTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, popupGraphics->boxSelectionScreenData->rawData, 0, BOX_SELECTION_TOP_ROW, 32, BOX_SELECTION_HEIGHT);
            animState->state++;
        }

        Bg_CopyTilemapBufferToVRAM(popupGraphics->bgConfig, BG_LAYER_MAIN_1);
        animState->counter = BOX_THUMBNAIL_FADE_STEPS - 1;
        break;
    case BOX_SELECTION_OPEN_STATE_SHOW_THUMBNAILS:
        GX_LoadOBJPltt(popupGraphics->thumbnailFadePltts[animState->counter], PLTT_OFFSET(BOX_THUMBNAIL_PLTT_SLOT), BOX_THUMBNAIL_FADE_PLTT_SIZE);
        BoxPopupGraphics_RefreshThumbnails(popupGraphics);
        animState->state++;
        break;
    case BOX_SELECTION_OPEN_STATE_FADE_IN:
        if (animState->counter) {
            animState->counter--;
        }

        GX_LoadOBJPltt(popupGraphics->thumbnailFadePltts[animState->counter], PLTT_OFFSET(BOX_THUMBNAIL_PLTT_SLOT), BOX_THUMBNAIL_FADE_PLTT_SIZE);

        if (animState->counter == 0) {
            Window_PutToTilemap(&popupGraphics->windows[POPUP_GRAPHICS_WINDOW_BOX_NAME]);
            Window_PutToTilemap(&popupGraphics->windows[POPUP_GRAPHICS_WINDOW_MON_COUNTS]);
            BoxPopupGraphics_DrawBoxName(popupGraphics);
            BoxPopupGraphics_DrawMonCounts(popupGraphics);
            Bg_CopyTilemapBufferToVRAM(popupGraphics->bgConfig, BG_LAYER_MAIN_1);
            animState->state++;
        }
        break;
    case BOX_SELECTION_OPEN_STATE_FINISH:
        BoxSelectionAnim_Finish(task, animState);
        break;
    }
}

void BoxSelectionAnim_CloseTask(SysTask *task, void *param)
{
    BoxSelectionAnimState *animState = (BoxSelectionAnimState *)param;
    BoxPopupGraphics *popupGraphics = animState->popupGraphics;

    switch (animState->state) {
    case BOX_SELECTION_CLOSE_STATE_CLEAR:
        BoxPopupGraphics_DeleteThumbnailSprites(popupGraphics);
        BoxPopupGraphics_ClearBoxName(popupGraphics);
        BoxPopupGraphics_ClearMonCounts(popupGraphics);
        animState->state++;
        break;
    case BOX_SELECTION_CLOSE_STATE_ROLL_UP:
        Bg_FillTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, 0, 0, BOX_SELECTION_TOP_ROW, 32, BOX_SELECTION_HEIGHT, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
        animState->counter += 1;

        if (animState->counter * 2 < BOX_SELECTION_HEIGHT) {
            u32 midRow = BOX_SELECTION_TOP_ROW + BOX_SELECTION_HEIGHT / 2;

            Bg_LoadToTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, popupGraphics->boxSelectionScreenData->rawData, 0, BOX_SELECTION_TOP_ROW + animState->counter, 32, BOX_SELECTION_HEIGHT / 2 - animState->counter);
            Bg_CopyToTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, 0, midRow, 32, BOX_SELECTION_HEIGHT / 2 - animState->counter, popupGraphics->boxSelectionScreenData->rawData, 0, BOX_SELECTION_HEIGHT - animState->counter, 32, BOX_SELECTION_HEIGHT);
        } else {
            animState->state++;
        }

        Bg_CopyTilemapBufferToVRAM(popupGraphics->bgConfig, BG_LAYER_MAIN_1);
        break;
    case BOX_SELECTION_CLOSE_STATE_FINISH:
        BoxSelectionAnim_Finish(task, animState);
    }
}

void BoxPopupGraphics_OpenItemInfo(BoxPopupGraphics *popupGraphics)
{
    ItemInfoSlideState *slideState = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(ItemInfoSlideState));

    if (slideState != NULL) {
        u32 item = BoxApp_GetCursorOrPreviewedItem(popupGraphics->boxApp);

        Bg_SetOffset(popupGraphics->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, 0);
        Bg_LoadToTilemapRect(popupGraphics->bgConfig, BG_LAYER_MAIN_1, popupGraphics->itemInfoScreenData->rawData, 0, ITEM_INFO_TOP_ROW, 32, ITEM_INFO_HEIGHT);
        Window_FillTilemap(&popupGraphics->windows[POPUP_GRAPHICS_WINDOW_ITEM_DESCRIPTION], 4);
        MessageLoader_GetString(popupGraphics->itemDescriptionsLoader, item, popupGraphics->string);
        Text_AddPrinterWithParamsAndColor(&popupGraphics->windows[POPUP_GRAPHICS_WINDOW_ITEM_DESCRIPTION], FONT_SYSTEM, popupGraphics->string, 0, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_ITEM_DESCRIPTION, NULL);
        Window_CopyToVRAM(&popupGraphics->windows[POPUP_GRAPHICS_WINDOW_ITEM_DESCRIPTION]);

        BoxPopupGraphics_CreateItemIconSprite(popupGraphics, item);

        slideState->state = ITEM_INFO_SLIDE_IN_STATE_WAIT;
        slideState->popupGraphics = popupGraphics;
        slideState->bgConfig = popupGraphics->bgConfig;
        slideState->yOffset = 0 << FX32_SHIFT;
        slideState->targetYOffset = ITEM_INFO_SLIDE_DISTANCE << FX32_SHIFT;
        slideState->yOffsetStep = (slideState->targetYOffset - slideState->yOffset) / ITEM_INFO_SLIDE_FRAMES;
        slideState->framesLeft = ITEM_INFO_SLIDE_FRAMES;

        popupGraphics->animTask = BoxGraphics_StartVBlankTask(ItemInfoSlide_SlideInTask, slideState, 0);
    }
}

BOOL BoxPopupGraphics_IsAnimDone2(BoxPopupGraphics *popupGraphics)
{
    return popupGraphics->animTask == NULL;
}

void BoxPopupGraphics_ClearAnimTask(void *param)
{
    BoxPopupGraphics *popupGraphics = param;
    popupGraphics->animTask = NULL;
}

void ItemInfoSlide_SlideInTask(SysTask *task, void *param)
{
    ItemInfoSlideState *slideState = param;

    switch (slideState->state) {
    case ITEM_INFO_SLIDE_IN_STATE_WAIT:
        slideState->state++;
        break;
    case ITEM_INFO_SLIDE_IN_STATE_SLIDE:
        if (slideState->framesLeft) {
            slideState->framesLeft--;
            slideState->yOffset += slideState->yOffsetStep;
            Bg_SetOffset(slideState->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, slideState->yOffset >> FX32_SHIFT);
            BoxPopupGraphics_SetItemIconY(slideState->popupGraphics, (ITEM_INFO_ICON_Y << FX32_SHIFT) - slideState->yOffset);
        } else {
            Bg_SetOffset(slideState->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, slideState->targetYOffset >> FX32_SHIFT);
            BoxPopupGraphics_SetItemIconY(slideState->popupGraphics, (ITEM_INFO_ICON_Y << FX32_SHIFT) - slideState->targetYOffset);
            BoxGraphics_DeferFree(slideState, BoxPopupGraphics_ClearAnimTask, slideState->popupGraphics);
            SysTask_Done(task);
        }
        break;
    }
}

void BoxPopupGraphics_CloseItemInfo(BoxPopupGraphics *popupGraphics)
{
    ItemInfoSlideState *slideState = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(ItemInfoSlideState));

    if (slideState != NULL) {
        slideState->state = ITEM_INFO_SLIDE_IN_STATE_WAIT;
        slideState->popupGraphics = popupGraphics;
        slideState->bgConfig = popupGraphics->bgConfig;
        slideState->yOffset = ITEM_INFO_SLIDE_DISTANCE << FX32_SHIFT;
        slideState->targetYOffset = 0 << FX32_SHIFT;
        slideState->yOffsetStep = (slideState->targetYOffset - slideState->yOffset) / ITEM_INFO_SLIDE_FRAMES;
        slideState->framesLeft = ITEM_INFO_SLIDE_FRAMES;
        popupGraphics->animTask = BoxGraphics_StartVBlankTask(ItemInfoSlide_SlideOutTask, slideState, 0);
    }
}

BOOL BoxPopupGraphics_IsItemInfoClosed(BoxPopupGraphics *popupGraphics)
{
    if (popupGraphics->animTask == NULL) {
        Bg_SetOffset(popupGraphics->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, 0);
        BoxPopupGraphics_DeleteItemIconSprite(popupGraphics);
        return TRUE;
    }

    return FALSE;
}

void BoxPopupGraphics_ClearAnimTask2(void *param)
{
    BoxPopupGraphics *popupGraphics = param;
    popupGraphics->animTask = NULL;
}

void ItemInfoSlide_SlideOutTask(SysTask *task, void *param)
{
    ItemInfoSlideState *slideState = param;

    if (slideState->framesLeft) {
        slideState->framesLeft--;
        slideState->yOffset += slideState->yOffsetStep;
        Bg_SetOffset(slideState->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, slideState->yOffset >> FX32_SHIFT);
        BoxPopupGraphics_SetItemIconY(slideState->popupGraphics, (ITEM_INFO_ICON_Y << FX32_SHIFT) - slideState->yOffset);
    } else {
        Bg_SetOffset(slideState->bgConfig, BG_LAYER_MAIN_1, BG_OFFSET_UPDATE_SET_Y, slideState->targetYOffset >> FX32_SHIFT);
        BoxPopupGraphics_SetItemIconY(slideState->popupGraphics, (ITEM_INFO_ICON_Y << FX32_SHIFT) - slideState->targetYOffset);
        Bg_FillTilemapRect(slideState->bgConfig, BG_LAYER_MAIN_1, 0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
        Bg_CopyTilemapBufferToVRAM(slideState->bgConfig, BG_LAYER_MAIN_1);
        BoxGraphics_DeferFree(slideState, BoxPopupGraphics_ClearAnimTask2, slideState->popupGraphics);
        SysTask_Done(task);
    }
}

void BoxPopupGraphics_CreateItemIconSprite(BoxPopupGraphics *popupGraphics, u32 item)
{
    if (item != ITEM_NONE) {
        SpriteResourcesHeader srHeader;
        MonIconHelper *iconHelper;
        NNSG2dImageProxy imageProxy;
        NNSG2dCharacterData *charData;
        void *charDataBuffer;

        iconHelper = BoxGraphics_GetMonIconHelper(popupGraphics->boxGraphics);
        SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, BoxGraphics_GetImagePaletteProxy(popupGraphics->boxGraphics), iconHelper->itemIconCellBank, iconHelper->itemIconAnimBank, 0);
        NNS_G2dInitImageProxy(&imageProxy);

        charDataBuffer = Graphics_GetCharData(NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_ICON), 0, &charData, HEAP_ID_BOX_GRAPHICS);
        charData->mappingType = GX_GetOBJVRamModeChar();
        NNS_G2dLoadImage1DMapping(charData, 1520 * TILE_SIZE_4BPP, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);

        Graphics_LoadPalette(NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_PALETTE), PAL_LOAD_MAIN_OBJ, PLTT_OFFSET(ITEM_INFO_ICON_PLTT_SLOT), PALETTE_SIZE_BYTES, HEAP_ID_BOX_GRAPHICS);
        popupGraphics->itemIconSprite = BoxGraphics_CreateSprite(popupGraphics->spriteList, &srHeader, ITEM_INFO_ICON_X, ITEM_INFO_ICON_Y, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

        if (popupGraphics->itemIconSprite != NULL) {
            Sprite_SetExplicitPalette(popupGraphics->itemIconSprite, ITEM_INFO_ICON_PLTT_SLOT);
        }

        Heap_Free(charDataBuffer);
    }
}

void BoxPopupGraphics_SetItemIconY(BoxPopupGraphics *popupGraphics, fx32 y)
{
    if (popupGraphics->itemIconSprite != NULL) {
        VecFx32 pos;

        pos.x = ITEM_INFO_ICON_X << FX32_SHIFT;
        pos.y = y;
        pos.z = 0;

        Sprite_SetPosition(popupGraphics->itemIconSprite, &pos);
    }
}

void BoxPopupGraphics_DeleteItemIconSprite(BoxPopupGraphics *popupGraphics)
{
    if (popupGraphics->itemIconSprite != NULL) {
        Sprite_Delete(popupGraphics->itemIconSprite);
    }
}
