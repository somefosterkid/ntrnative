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

static void BoxItemIconGraphics_CreateSprites(BoxItemIconGraphics *itemIconGraphics);
static void BoxItemIconGraphics_DeleteSprites(BoxItemIconGraphics *itemIconGraphics);
int BoxItemIconGraphics_ClaimSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);
static int BoxItemIconGraphics_FindSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);
static void BoxItemIconGraphics_SetSpriteRole(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, enum ItemIconRole role);
static void BoxItemIconGraphics_ShowPreviewedMonItem(BoxItemIconGraphics *itemIconGraphics);
void BoxItemIconGraphics_ShowCursorItem(BoxItemIconGraphics *itemIconGraphics);
void BoxItemIconGraphics_GetMonItemIconPosition(BoxItemIconGraphics *itemIconGraphics, VecFx32 *pos, u32 *bgPriority);
void BoxItemIconGraphics_LoadMonItemIcon(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, int heldItem);
static void BoxItemIconGraphics_StartIconMove(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, const VecFx32 *targetPos, int landingPriority, int frames);
static void ItemIconMove_Task(SysTask *task, void *param);

BOOL BoxItemIconGraphics_Init(BoxItemIconGraphics **outItemIconGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxItemIconGraphics_Free(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_CreateSprites(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_DeleteSprites(BoxItemIconGraphics *itemIconGraphics);

int BoxItemIconGraphics_ClaimSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);

int BoxItemIconGraphics_FindSprite(BoxItemIconGraphics *itemIconGraphics, enum ItemIconRole role);

void BoxItemIconGraphics_SetSpriteRole(BoxItemIconGraphics *itemIconGraphics, int spriteIndex, enum ItemIconRole role);

void BoxItemIconGraphics_ShowInitialIcons(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_ShowPreviewedMonItem(BoxItemIconGraphics *itemIconGraphics);

void BoxItemIconGraphics_ShowCursorItem(BoxItemIconGraphics *itemIconGraphics)
{
    u32 item = BoxApp_GetCursorItem(itemIconGraphics->boxApp);

    if (item != ITEM_NONE) {
        VecFx32 pos;
        u32 bgPriority;
        int spriteIndex = BoxItemIconGraphics_ClaimSprite(itemIconGraphics, ITEM_ICON_ROLE_HELD);

        BoxCursorGraphics_GetPosition(itemIconGraphics->cursorGraphics, &pos);

        pos.x += ITEM_ICON_CURSOR_OFFSET_X << FX32_SHIFT;
        pos.y += ITEM_ICON_CURSOR_OFFSET_Y << FX32_SHIFT;

        if (BoxApp_GetCursorLocation(itemIconGraphics->boxApp) == CURSOR_IN_PARTY) {
            bgPriority = ITEM_ICON_PARTY_BG_PRIORITY;
        } else {
            bgPriority = ITEM_ICON_BOX_BG_PRIORITY;
        }

        Graphics_LoadObjectTiles(NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_ICON), DS_SCREEN_MAIN, sItemIconVramSlots[spriteIndex].vramOffset, 0, FALSE, HEAP_ID_BOX_GRAPHICS);
        Graphics_LoadPalette(NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_PALETTE), PAL_LOAD_MAIN_OBJ, PLTT_OFFSET(sItemIconVramSlots[spriteIndex].palette), PALETTE_SIZE_BYTES, HEAP_ID_BOX_GRAPHICS);
        Sprite_SetExplicitPriority(itemIconGraphics->sprites[spriteIndex], bgPriority);

        BoxGraphics_SetSpritePriority(itemIconGraphics->sprites[spriteIndex], ITEM_ICON_CURSOR_SPRITE_PRIORITY);

        Sprite_SetPosition(itemIconGraphics->sprites[spriteIndex], &pos);
        Sprite_SetAnim(itemIconGraphics->sprites[spriteIndex], ITEM_ICON_ANIM_HELD);
        Sprite_SetDrawFlag(itemIconGraphics->sprites[spriteIndex], TRUE);
    }
}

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
