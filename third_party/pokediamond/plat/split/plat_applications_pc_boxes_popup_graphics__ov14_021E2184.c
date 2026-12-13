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

NNSG2dCellDataBank *BoxPopupGraphics_GetThumbnailCellBank(BoxPopupGraphics *popupGraphics)
{
    return popupGraphics->thumbnailCellBank;
}

int BoxPopupGraphics_GetFirstVisibleBoxID(BoxPopupGraphics *popupGraphics)
{
    int boxID = popupGraphics->selectedBoxID - BOX_SELECTION_VISIBLE_BOXES / 2;

    if (boxID < 0) {
        boxID += MAX_PC_BOXES;
    }

    return boxID;
}

void BoxPopupGraphics_ClearThumbnailCache(BoxPopupGraphics *popupGraphics)
{
    for (int i = 0; i < MAX_PC_BOXES; i++) {
        popupGraphics->isThumbnailCached[i] = FALSE;
    }
}

void BoxPopupGraphics_CacheThumbnail(BoxPopupGraphics *popupGraphics, u32 boxID)
{
    MI_CpuCopy32(popupGraphics->thumbnailCharData->pRawData, popupGraphics->thumbnailCache[boxID], BOX_THUMBNAIL_SIZE * BOX_THUMBNAIL_SIZE);
    DC_FlushRange(popupGraphics->thumbnailCache, BOX_THUMBNAIL_SIZE * BOX_THUMBNAIL_SIZE);
    popupGraphics->isThumbnailCached[boxID] = TRUE;
}

void BoxPopupGraphics_LoadThumbnailToSlot(BoxPopupGraphics *popupGraphics, u32 slot, u32 boxID)
{
    u32 tileOffset = BOX_THUMBNAIL_TILE_BASE + BOX_THUMBNAIL_TILE_COUNT * slot;

    if (popupGraphics->isThumbnailCached[boxID]) {
        GX_LoadOBJ(popupGraphics->thumbnailCache[boxID], tileOffset * TILE_SIZE_4BPP, BOX_THUMBNAIL_SIZE * BOX_THUMBNAIL_SIZE);
    } else {
        NNSG2dImageProxy imageProxy;

        NNS_G2dInitImageProxy(&imageProxy);
        BoxPopupGraphics_LoadBoxThumbnail(popupGraphics, boxID, tileOffset, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);
        BoxPopupGraphics_CacheThumbnail(popupGraphics, boxID);
    }
}

void BoxPopupGraphics_CreateThumbnailSprites(BoxPopupGraphics *popupGraphics)
{
    SpriteResourcesHeader srHeader;
    MonIconHelper *iconHelper;
    NNSG2dImageProxy imageProxy;
    VecFx32 pos;
    int slot, boxID;

    BoxPopupGraphics_ClearThumbnailCache(popupGraphics);
    iconHelper = BoxGraphics_GetMonIconHelper(popupGraphics->boxGraphics);
    SpriteResourcesHeader_InitFromProxies(&srHeader, NULL, BoxGraphics_GetImagePaletteProxy(popupGraphics->boxGraphics), popupGraphics->thumbnailCellBank, iconHelper->iconAnimBank, 0);
    boxID = BoxPopupGraphics_GetFirstVisibleBoxID(popupGraphics);

    for (slot = 0; slot < BOX_SELECTION_VISIBLE_BOXES; slot++) {
        NNS_G2dInitImageProxy(&imageProxy);
        BoxPopupGraphics_LoadBoxThumbnail(popupGraphics, boxID, BOX_THUMBNAIL_TILE_BASE + BOX_THUMBNAIL_TILE_COUNT * slot, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);

        srHeader.imageProxy = &imageProxy;
        popupGraphics->thumbnailSprites[slot] = BoxGraphics_CreateSprite(popupGraphics->spriteList, &srHeader, 512, 256, 11, NNS_G2D_VRAM_TYPE_2DMAIN);

        GF_ASSERT(popupGraphics->thumbnailSprites[slot] != NULL);

        Sprite_SetDrawFlag(popupGraphics->thumbnailSprites[slot], FALSE);
        VEC_Set(&pos, FX32_CONST(32 + slot * BOX_THUMBNAIL_SIZE), FX32_CONST(88), 0);
        Sprite_SetPosition(popupGraphics->thumbnailSprites[slot], &pos);
        BoxPopupGraphics_CacheThumbnail(popupGraphics, boxID);

        if (++boxID >= MAX_PC_BOXES) {
            boxID = 0;
        }
    }

    for (slot = 0; slot < MAX_PC_BOXES; slot++) {
        popupGraphics->boxMonCounts[slot] = PCBoxes_CountMonsInBox(BoxApp_GetPCBoxes(popupGraphics->boxApp), slot);
    }
}

void BoxPopupGraphics_DeleteThumbnailSprites(BoxPopupGraphics *popupGraphics)
{
    for (int slot = 0; slot < BOX_SELECTION_VISIBLE_BOXES; slot++) {
        if (popupGraphics->thumbnailSprites[slot] != NULL) {
            Sprite_Delete(popupGraphics->thumbnailSprites[slot]);
            popupGraphics->thumbnailSprites[slot] = NULL;
        }
    }
}

void BoxPopupGraphics_RefreshThumbnails(BoxPopupGraphics *popupGraphics)
{
    int boxID, slot;

    boxID = BoxPopupGraphics_GetFirstVisibleBoxID(popupGraphics);

    for (slot = 0; slot < BOX_SELECTION_VISIBLE_BOXES; slot++) {
        BoxPopupGraphics_LoadThumbnailToSlot(popupGraphics, slot, boxID);
        Sprite_SetDrawFlag(popupGraphics->thumbnailSprites[slot], TRUE);

        if (++boxID >= MAX_PC_BOXES) {
            boxID = 0;
        }
    }
}

void BoxPopupGraphics_DrawBoxName(BoxPopupGraphics *popupGraphics)
{
    const PCBoxes *pcBoxes;
    Window *window;
    u32 textWidth, xOffset;

    pcBoxes = BoxApp_GetPCBoxes(popupGraphics->boxApp);
    window = &popupGraphics->windows[POPUP_GRAPHICS_WINDOW_BOX_NAME];

    PCBoxes_BufferBoxName(pcBoxes, popupGraphics->selectedBoxID, popupGraphics->string);

    textWidth = Font_CalcStringWidth(FONT_SYSTEM, popupGraphics->string, 0);
    xOffset = 48 - textWidth / 2;

    Window_FillTilemap(window, 7);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, popupGraphics->string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_POPUP_BOX_NAME, NULL);
    Window_LoadTiles(window);
}

void BoxPopupGraphics_ClearBoxName(BoxPopupGraphics *popupGraphics)
{
    Window *window = &popupGraphics->windows[POPUP_GRAPHICS_WINDOW_BOX_NAME];

    Window_FillTilemap(window, 7);
    Window_LoadTiles(window);
}

void BoxPopupGraphics_DrawMonCounts(BoxPopupGraphics *popupGraphics)
{
    s32 boxID, slot;
    Window *window = &popupGraphics->windows[POPUP_GRAPHICS_WINDOW_MON_COUNTS];
    Window_FillTilemap(window, 4);
    boxID = BoxPopupGraphics_GetFirstVisibleBoxID(popupGraphics);

    for (slot = 0; slot < BOX_SELECTION_VISIBLE_BOXES; slot++) {
        FontSpecialChars_DrawPartyScreenHPText(popupGraphics->monCountChars, popupGraphics->boxMonCounts[boxID], 2, PADDING_MODE_ZEROES, window, BOX_THUMBNAIL_SIZE * slot, 0);

        if (++boxID >= MAX_PC_BOXES) {
            boxID = 0;
        }
    }

    Window_LoadTiles(window);
}

void BoxPopupGraphics_ClearMonCounts(BoxPopupGraphics *popupGraphics)
{
    Window *window = &popupGraphics->windows[POPUP_GRAPHICS_WINDOW_MON_COUNTS];

    Window_FillTilemap(window, 4);
    Window_LoadTiles(window);
}

void BoxPopupGraphics_StartBoxSelectionAnim(BoxPopupGraphics *popupGraphics, enum BoxSelectionAnim anim);

void BoxSelectionAnim_Finish(SysTask *task, void *param);

BOOL BoxPopupGraphics_IsAnimDone(BoxPopupGraphics *popupGraphics);

void BoxSelectionAnim_OpenTask(SysTask *task, void *param);

void BoxSelectionAnim_CloseTask(SysTask *task, void *param);

void BoxPopupGraphics_OpenItemInfo(BoxPopupGraphics *popupGraphics);

BOOL BoxPopupGraphics_IsAnimDone2(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_ClearAnimTask(void *param);

void ItemInfoSlide_SlideInTask(SysTask *task, void *param);

void BoxPopupGraphics_CloseItemInfo(BoxPopupGraphics *popupGraphics);

BOOL BoxPopupGraphics_IsItemInfoClosed(BoxPopupGraphics *popupGraphics);

void BoxPopupGraphics_ClearAnimTask2(void *param);

void ItemInfoSlide_SlideOutTask(SysTask *task, void *param);

void BoxPopupGraphics_CreateItemIconSprite(BoxPopupGraphics *popupGraphics, u32 item);

void BoxPopupGraphics_SetItemIconY(BoxPopupGraphics *popupGraphics, fx32 y);

void BoxPopupGraphics_DeleteItemIconSprite(BoxPopupGraphics *popupGraphics);
