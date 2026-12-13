#include "applications/pc_boxes/item_icon_graphics.h"

#include <nitro.h>
#include <string.h>

#include "constants/items.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/cursor_graphics.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"
#include "applications/pc_boxes/party_graphics.h"
#include "applications/pc_boxes/view.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "item.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

extern const struct {
    u32 vramOffset;
    u32 palette;
} sItemIconVramSlots[ITEM_ICON_SPRITE_COUNT];

typedef struct ItemIconMove {
    BoxItemIconGraphics *itemIconGraphics;
    Sprite *sprite;
    VecFx32 pos;
    VecFx32 targetPos;
    fx32 stepX;
    fx32 stepY;
    int landingPriority;
    int framesLeft;
    int state;
} ItemIconMove;

void BoxItemIconGraphics_CreateSprites(BoxItemIconGraphics *itemIconGraphics);
static void BoxItemIconGraphics_DeleteSprites(BoxItemIconGraphics *itemIconGraphics);
static int BoxItemIconGraphics_ClaimSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);
static int BoxItemIconGraphics_FindSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);
static void BoxItemIconGraphics_SetSpriteRole(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, enum ItemIconRole role);
static void BoxItemIconGraphics_ShowPreviewedMonItem(BoxItemIconGraphics *itemIconGraphics);
static void BoxItemIconGraphics_ShowCursorItem(BoxItemIconGraphics *itemIconGraphics);
static void BoxItemIconGraphics_GetMonItemIconPosition(BoxItemIconGraphics *itemIconGraphics, VecFx32 *pos, u32 *bgPriority);
static void BoxItemIconGraphics_LoadMonItemIcon(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, int heldItem);
static void BoxItemIconGraphics_StartIconMove(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, const VecFx32 *targetPos, int landingPriority, int frames);
static void ItemIconMove_Task(SysTask *task, void *param);

BOOL BoxItemIconGraphics_Init(BoxItemIconGraphics **outItemIconGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxItemIconGraphics_Free(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_CreateSprites(BoxItemIconGraphics *itemIconGraphics)
{
    if (itemIconGraphics->isMoveItemsMode) {
        SpriteResourcesHeader srHeader;
        NNSG2dImageProxy imageProxy;
        NNSG2dCharacterData *charData;
        void *charDataBuffer;

        SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, BoxGraphics_GetImagePaletteProxy(itemIconGraphics->boxGraphics), itemIconGraphics->monIconHelper->itemIconCellBank, itemIconGraphics->monIconHelper->itemIconAnimBank, 0);
        charDataBuffer = Graphics_GetCharData(NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(ITEM_MASTER_BALL, ITEM_FILE_TYPE_ICON), FALSE, &charData, HEAP_ID_BOX_GRAPHICS);

        if (charDataBuffer != NULL) {
            charData->mappingType = GX_GetOBJVRamModeChar();

            for (int i = 0; i < ITEM_ICON_SPRITE_COUNT; i++) {
                NNS_G2dInitImageProxy(&imageProxy);
                NNS_G2dLoadImage1DMapping(charData, sItemIconVramSlots[i].vramOffset, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);

                itemIconGraphics->sprites[i] = BoxGraphics_CreateSprite(itemIconGraphics->spriteList, &srHeader, 0, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

                Sprite_SetExplicitPalette(itemIconGraphics->sprites[i], sItemIconVramSlots[i].palette);
                Sprite_SetDrawFlag(itemIconGraphics->sprites[i], FALSE);
                Sprite_SetAffineOverwriteMode(itemIconGraphics->sprites[i], AFFINE_OVERWRITE_MODE_NORMAL);

                itemIconGraphics->spriteRoles[i] = ITEM_ICON_ROLE_FREE;
            }

            Heap_Free(charDataBuffer);
        }
    } else {
        for (int i = 0; i < ITEM_ICON_SPRITE_COUNT; i++) {
            itemIconGraphics->sprites[i] = NULL;
            itemIconGraphics->spriteRoles[i] = ITEM_ICON_ROLE_FREE;
        }
    }
}

void BoxItemIconGraphics_DeleteSprites(BoxItemIconGraphics *itemIconGraphics);

int BoxItemIconGraphics_ClaimSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);

int BoxItemIconGraphics_FindSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);

void BoxItemIconGraphics_SetSpriteRole(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, enum ItemIconRole role);

void BoxItemIconGraphics_ShowInitialIcons(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_ShowPreviewedMonItem(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_ShowCursorItem(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_GetMonItemIconPosition(BoxItemIconGraphics *itemIconGraphics, VecFx32 *pos, u32 *bgPriority);

void BoxItemIconGraphics_LoadMonItemIcon(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, int heldItem);

void BoxItemIconGraphics_UpdatePreviewIcon(BoxItemIconGraphics *itemIconGraphics);

BOOL BoxItemIconGraphics_IsPreviewUpdateDone(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_StartIconMove(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, const VecFx32 *targetPos, int landingPriority, int frames);

void ItemIconMove_Task(SysTask *task, void *param);

void BoxItemIconGraphics_StartTakeItem(BoxItemIconGraphics *itemIconGraphics);

BOOL BoxItemIconGraphics_IsTakeItemDone(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_HidePreviewIcon(BoxItemIconGraphics *itemIconGraphics);

BOOL BoxItemIconGraphics_IsPreviewIconHidden(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_StartGiveItem(BoxItemIconGraphics *itemIconGraphics);

BOOL BoxItemIconGraphics_IsTakeItemDone2(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_StartSwapItems(BoxItemIconGraphics *itemIconGraphics);

BOOL BoxItemIconGraphics_IsTakeItemDone3(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_StartShrinkItem(BoxItemIconGraphics *itemIconGraphics);

BOOL BoxItemIconGraphics_IsShrinkItemDone(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_SetHeldIconPosition(BoxItemIconGraphics *itemIconGraphics, const VecFx32 *cursorPos);

void BoxItemIconGraphics_SetHeldIconBgPriority(BoxItemIconGraphics *itemIconGraphics, u32 bgPriority);
