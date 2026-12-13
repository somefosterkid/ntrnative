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

void BoxPopupGraphics_Free(BoxPopupGraphics *popupGraphics)
{
    if (popupGraphics->itemDescriptionsLoader != NULL) {
        MessageLoader_Free(popupGraphics->itemDescriptionsLoader);
    }

    if (popupGraphics->thumbnailCharDataBuffer != NULL) {
        Heap_Free(popupGraphics->thumbnailCharDataBuffer);
    }

    if (popupGraphics->thumbnailCellBankBuffer != NULL) {
        Heap_Free(popupGraphics->thumbnailCellBankBuffer);
    }

    if (popupGraphics->boxSelectionScreenBuffer != NULL) {
        Heap_Free(popupGraphics->boxSelectionScreenBuffer);
    }

    if (popupGraphics->itemInfoScreenBuffer != NULL) {
        Heap_Free(popupGraphics->itemInfoScreenBuffer);
    }

    if (popupGraphics->monCountChars != NULL) {
        FontSpecialChars_Free(popupGraphics->monCountChars);
    }

    if (popupGraphics->string != NULL) {
        String_Free(popupGraphics->string);
    }

    if (popupGraphics->windows != NULL) {
        for (int i = 0; i < POPUP_GRAPHICS_WINDOW_COUNT; i++) {
            Window_Remove(&popupGraphics->windows[i]);
        }

        Heap_Free(popupGraphics->windows);
    }
}

void BoxPopupGraphics_OpenBoxSelection(BoxPopupGraphics *popupGraphics)
{
    popupGraphics->selectedBoxID = BoxApp_GetBoxSelectionBoxID(popupGraphics->boxApp);
    BoxPopupGraphics_CreateThumbnailSprites(popupGraphics);
    BoxPopupGraphics_StartBoxSelectionAnim(popupGraphics, BOX_SELECTION_ANIM_OPEN);
}

BOOL BoxPopupGraphics_IsBoxSelectionOpen(BoxPopupGraphics *popupGraphics)
{
    return BoxPopupGraphics_IsAnimDone(popupGraphics);
}

void BoxPopupGraphics_ScrollBoxSelection(BoxPopupGraphics *popupGraphics)
{
    popupGraphics->selectedBoxID = BoxApp_GetBoxSelectionBoxID(popupGraphics->boxApp);

    BoxPopupGraphics_RefreshThumbnails(popupGraphics);
    BoxPopupGraphics_DrawBoxName(popupGraphics);
    BoxPopupGraphics_DrawMonCounts(popupGraphics);
}

void BoxPopupGraphics_CloseBoxSelection(BoxPopupGraphics *popupGraphics)
{
    BoxPopupGraphics_StartBoxSelectionAnim(popupGraphics, BOX_SELECTION_ANIM_CLOSE);
}

BOOL BoxPopupGraphics_IsBoxSelectionOpen2(BoxPopupGraphics *popupGraphics)
{
    return BoxPopupGraphics_IsAnimDone(popupGraphics);
}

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
