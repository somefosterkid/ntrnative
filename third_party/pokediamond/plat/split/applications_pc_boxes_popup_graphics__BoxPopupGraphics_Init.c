#include "names/plat_applications_pc_boxes_popup_graphics__BoxPopupGraphics_LoadGraphics.h"
#include "error_handling.h"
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

static int BoxPopupGraphics_GetFirstVisibleBoxID(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_ClearThumbnailCache(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_CacheThumbnail(BoxPopupGraphics *popupGraphics, u32 boxID);
static void BoxPopupGraphics_LoadThumbnailToSlot(BoxPopupGraphics *popupGraphics, u32 slot, u32 boxID);
static void BoxPopupGraphics_CreateThumbnailSprites(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_DeleteThumbnailSprites(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_RefreshThumbnails(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_DrawBoxName(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_ClearBoxName(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_DrawMonCounts(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_ClearMonCounts(BoxPopupGraphics *popupGraphics);
static void BoxPopupGraphics_StartBoxSelectionAnim(BoxPopupGraphics *popupGraphics, enum BoxSelectionAnim anim);
static void BoxSelectionAnim_Finish(SysTask *task, void *param);
static BOOL BoxPopupGraphics_IsAnimDone(BoxPopupGraphics *popupGraphics);
static void BoxSelectionAnim_OpenTask(SysTask *task, void *param);
static void BoxSelectionAnim_CloseTask(SysTask *task, void *param);
static void ItemInfoSlide_SlideInTask(SysTask *task, void *param);
static void ItemInfoSlide_SlideOutTask(SysTask *task, void *param);
static void BoxPopupGraphics_CreateItemIconSprite(BoxPopupGraphics *popupGraphics, u32 item);
static void BoxPopupGraphics_SetItemIconY(BoxPopupGraphics *popupGraphics, fx32 y);
static void BoxPopupGraphics_DeleteItemIconSprite(BoxPopupGraphics *popupGraphics);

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


/* D/P BoxPopupGraphics_Init: Platinum BoxPopupGraphics_Init; D/P loads by NARC id (18 = graphic/box), no open NARC handle */
BOOL BoxPopupGraphics_Init(BoxPopupGraphics *popupGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList)
{
    popupGraphics->boxGraphics = boxGraphics;
    popupGraphics->bgConfig = bgConfig;
    popupGraphics->boxApp = boxApp;
    popupGraphics->spriteList = spriteList;

    Graphics_LoadTilesToBgLayer(18, 4, bgConfig, BG_LAYER_MAIN_1, 0, 0, TRUE, HEAP_ID_BOX_GRAPHICS);

    NNSG2dPaletteData *plttData;
    void *data;

    data = Graphics_GetPlttData(18, 27, &plttData, HEAP_ID_BOX_GRAPHICS);
    MI_CpuCopy16(plttData->pRawData, &popupGraphics->thumbnailFadePltts[0][0], 2 * PALETTE_SIZE_BYTES);
    Heap_Free(data);

    data = Graphics_GetPlttData(18, 20, &plttData, HEAP_ID_BOX_GRAPHICS);
    MI_CpuCopy16(plttData->pRawData, &popupGraphics->thumbnailFadePltts[0][2 * PALETTE_SIZE], PALETTE_SIZE_BYTES);
    Heap_Free(data);

    fx32 blendAmount, blendStep;

    blendAmount = BOX_THUMBNAIL_FADE_MAX_BLEND << FX32_SHIFT;
    blendStep = blendAmount / (BOX_THUMBNAIL_FADE_STEPS - 1);

    for (int i = BOX_THUMBNAIL_FADE_STEPS - 1; i >= 1; i--) {
        BoxGraphics_BlendPltt(popupGraphics->thumbnailFadePltts[0], popupGraphics->thumbnailFadePltts[i], BOX_THUMBNAIL_FADE_PLTT_COLORS, GX_RGB(31, 31, 31), blendAmount >> FX32_SHIFT);
        blendAmount -= blendStep;
    }

    DC_FlushRange(popupGraphics->thumbnailFadePltts, BOX_THUMBNAIL_FADE_STEPS * BOX_THUMBNAIL_FADE_PLTT_SIZE);

    GX_LoadOBJPltt(popupGraphics->thumbnailFadePltts[BOX_THUMBNAIL_FADE_STEPS - 1], PLTT_OFFSET(BOX_THUMBNAIL_PLTT_SLOT), BOX_THUMBNAIL_FADE_PLTT_SIZE);
    GXS_LoadOBJPltt(popupGraphics->thumbnailFadePltts[0], PLTT_OFFSET(BOX_THUMBNAIL_PLTT_SLOT), BOX_THUMBNAIL_FADE_PLTT_SIZE);

    popupGraphics->thumbnailCharDataBuffer = Graphics_GetCharData(18, 17, TRUE, &popupGraphics->thumbnailCharData, HEAP_ID_BOX_GRAPHICS);
    popupGraphics->thumbnailCellBankBuffer = Graphics_GetCellBank(18, 18, TRUE, &popupGraphics->thumbnailCellBank, HEAP_ID_BOX_GRAPHICS);
    popupGraphics->itemInfoScreenBuffer = Graphics_GetScrnData(18, 2, TRUE, &popupGraphics->itemInfoScreenData, HEAP_ID_BOX_GRAPHICS);
    popupGraphics->boxSelectionScreenBuffer = Graphics_GetScrnData(18, 3, TRUE, &popupGraphics->boxSelectionScreenData, HEAP_ID_BOX_GRAPHICS);
    popupGraphics->monCountChars = FontSpecialChars_Init(2, 13, 4, HEAP_ID_BOX_GRAPHICS);
    popupGraphics->string = String_Init(500, HEAP_ID_BOX_GRAPHICS);
    popupGraphics->windows = NULL;
    popupGraphics->thumbnailBitmap.pixels = popupGraphics->thumbnailCharData->pRawData;
    popupGraphics->thumbnailBitmap.width = BOX_THUMBNAIL_SIZE;
    popupGraphics->thumbnailBitmap.height = BOX_THUMBNAIL_SIZE;
    popupGraphics->itemDescriptionsLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 343 /* D/P msg bank: item descriptions */, HEAP_ID_BOX_GRAPHICS);

    for (int i = 0; i < MAX_PC_BOXES; i++) {
        popupGraphics->thumbnailSprites[i] = NULL;
    }

    if (popupGraphics->thumbnailCharDataBuffer == NULL
        || popupGraphics->thumbnailCellBankBuffer == NULL
        || popupGraphics->boxSelectionScreenBuffer == NULL
        || popupGraphics->itemInfoScreenBuffer == NULL
        || popupGraphics->monCountChars == NULL
        || popupGraphics->string == NULL) {
        return FALSE;
    }

    return TRUE;
}
