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

void BoxPopupGraphics_LoadBoxThumbnail(BoxPopupGraphics *popupGraphics, u32 boxID, u32 tileOffset, NNS_G2D_VRAM_TYPE vramType, NNSG2dImageProxy *imageProxy)
{
    const PCBoxes *pcBoxes;
    BoxPokemon *boxMon;
    u32 col, row, slot, species;
    u8 color, reencrypt;


    pcBoxes = BoxApp_GetPCBoxes(popupGraphics->boxApp);
    color = PCBoxes_GetWallpaper(pcBoxes, boxID) + BOX_THUMBNAIL_PLTT_SLOT * PALETTE_SIZE;
    Bitmap_FillRect8bpp(&popupGraphics->thumbnailBitmap, 9, 10, 14, 12, color);

    for (row = 0, slot = 0; row < MAX_PC_ROWS; row++) {
        for (col = 0; col < MAX_PC_COLS; col++) {
            boxMon = PCBoxes_GetBoxMonAt(pcBoxes, boxID, slot++);
            reencrypt = BoxPokemon_EnterDecryptionContext(boxMon);
            species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);

            if (species != SPECIES_NONE) {
                if (BoxPokemon_GetValue(boxMon, MON_DATA_IS_EGG, NULL) == FALSE) {
                    u16 form = BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL);

                    color = SpeciesData_GetFormValue(species, form, SPECIES_DATA_BODY_COLOR);
                } else {
                    color = (species != SPECIES_MANAPHY) ? MON_COLOR_WHITE : MON_COLOR_BLUE;
                }

                static const u8 bodyColorPlttIndices[] = {
                    14,
                    15,
                    5,
                    4,
                    13,
                    12,
                    3,
                    11,
                    10,
                    9,
                };

                color = (BOX_THUMBNAIL_PLTT_SLOT + 1) * PALETTE_SIZE + bodyColorPlttIndices[color];

                Bitmap_FillRect8bpp(&popupGraphics->thumbnailBitmap, 10 + col * 2, 12 + row * 2, 2, 2, color);
            }

            BoxPokemon_ExitDecryptionContext(boxMon, reencrypt);
        }
    }

    if (imageProxy != NULL) {
        switch (vramType) {
        case NNS_G2D_VRAM_TYPE_2DMAIN:
            popupGraphics->thumbnailCharData->mappingType = GX_GetOBJVRamModeChar();
            break;
        case NNS_G2D_VRAM_TYPE_2DSUB:
            popupGraphics->thumbnailCharData->mappingType = GXS_GetOBJVRamModeChar();
            break;
        }

        NNS_G2dLoadImage1DMapping(popupGraphics->thumbnailCharData, tileOffset * TILE_SIZE_4BPP, vramType, imageProxy);
    } else {
        DC_FlushRange(popupGraphics->thumbnailCharData->pRawData, popupGraphics->thumbnailCharData->szByte);

        switch (vramType) {
        case NNS_G2D_VRAM_TYPE_2DMAIN:
            GX_LoadOBJ(popupGraphics->thumbnailCharData->pRawData, tileOffset * TILE_SIZE_4BPP, popupGraphics->thumbnailCharData->szByte);
            break;
        case NNS_G2D_VRAM_TYPE_2DSUB:
            GXS_LoadOBJ(popupGraphics->thumbnailCharData->pRawData, tileOffset * TILE_SIZE_4BPP, popupGraphics->thumbnailCharData->szByte);
            break;
        }
    }
}
