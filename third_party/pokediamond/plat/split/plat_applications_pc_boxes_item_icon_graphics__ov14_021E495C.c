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

static const struct {
    u32 vramOffset;
    u32 palette;
} sItemIconVramSlots[ITEM_ICON_SPRITE_COUNT] = {
    { ITEM_ICON_TILE_BASE * TILE_SIZE_4BPP, ITEM_ICON_PLTT_BASE },
    { (ITEM_ICON_TILE_BASE + ITEM_ICON_TILE_COUNT) * TILE_SIZE_4BPP, ITEM_ICON_PLTT_BASE + 1 },
    { (ITEM_ICON_TILE_BASE + 2 * ITEM_ICON_TILE_COUNT) * TILE_SIZE_4BPP, ITEM_ICON_PLTT_BASE + 2 },
};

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
void BoxItemIconGraphics_DeleteSprites(BoxItemIconGraphics *itemIconGraphics);
int BoxItemIconGraphics_ClaimSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);
int BoxItemIconGraphics_FindSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);
void BoxItemIconGraphics_SetSpriteRole(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, enum ItemIconRole role);
void BoxItemIconGraphics_ShowPreviewedMonItem(BoxItemIconGraphics *itemIconGraphics);
void BoxItemIconGraphics_ShowCursorItem(BoxItemIconGraphics *itemIconGraphics);
void BoxItemIconGraphics_GetMonItemIconPosition(BoxItemIconGraphics *itemIconGraphics, VecFx32 *pos, u32 *bgPriority);
void BoxItemIconGraphics_LoadMonItemIcon(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, int heldItem);
void BoxItemIconGraphics_StartIconMove(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, const VecFx32 *targetPos, int landingPriority, int frames);
void ItemIconMove_Task(SysTask *task, void *param);

BOOL BoxItemIconGraphics_Init(BoxItemIconGraphics **outItemIconGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxItemIconGraphics_Free(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_CreateSprites(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_DeleteSprites(BoxItemIconGraphics *itemIconGraphics)
{
    for (int i = 0; i < ITEM_ICON_SPRITE_COUNT; i++) {
        if (itemIconGraphics->sprites[i] != NULL) {
            Sprite_Delete(itemIconGraphics->sprites[i]);
        }
    }
}

int BoxItemIconGraphics_ClaimSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role)
{
    for (int i = 0; i < ITEM_ICON_SPRITE_COUNT; i++) {
        if (itemIconGraphics->spriteRoles[i] == ITEM_ICON_ROLE_FREE) {
            itemIconGraphics->spriteRoles[i] = role;
            return i;
        }
    }

    return -1;
}

int BoxItemIconGraphics_FindSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role)
{
    for (int i = 0; i < ITEM_ICON_SPRITE_COUNT; i++) {
        if (itemIconGraphics->spriteRoles[i] == role) {
            return i;
        }
    }

    return -1;
}

void BoxItemIconGraphics_SetSpriteRole(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, enum ItemIconRole role)
{
    itemIconGraphics->spriteRoles[spriteIndex] = role;
}

void BoxItemIconGraphics_ShowInitialIcons(BoxItemIconGraphics *itemIconGraphics)
{
    if (itemIconGraphics->isMoveItemsMode == FALSE) {
        return;
    }

    BoxItemIconGraphics_ShowPreviewedMonItem(itemIconGraphics);
    BoxItemIconGraphics_ShowCursorItem(itemIconGraphics);
}

void BoxItemIconGraphics_ShowPreviewedMonItem(BoxItemIconGraphics *itemIconGraphics)
{
    u32 heldItem = BoxApp_GetPreviewedMonHeldItem(itemIconGraphics->boxApp);

    if (heldItem != ITEM_NONE) {
        int spriteIndex = BoxItemIconGraphics_ClaimSprite(itemIconGraphics, ITEM_ICON_ROLE_PREVIEW);

        BoxItemIconGraphics_LoadMonItemIcon(itemIconGraphics, spriteIndex, heldItem);
        Sprite_SetAnim(itemIconGraphics->sprites[spriteIndex], ITEM_ICON_ANIM_SHOWN);
        Sprite_SetDrawFlag(itemIconGraphics->sprites[spriteIndex], TRUE);
    }
}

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
