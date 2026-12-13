#include "applications/pc_boxes/view.h"

#include <nitro.h>

#include "generated/species.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

static const struct {
    u8 tilemapMember;
    u8 tileMember;
    u8 plttMember;
} sWallpaperNarcMembers[] = {
    { 30, 29, 28 },
    { 33, 32, 31 },
    { 36, 35, 34 },
    { 39, 38, 37 },
    { 42, 41, 40 },
    { 45, 44, 43 },
    { 48, 47, 46 },
    { 51, 50, 49 },
    { 54, 53, 52 },
    { 57, 56, 55 },
    { 60, 59, 58 },
    { 63, 62, 61 },
    { 66, 65, 64 },
    { 69, 68, 67 },
    { 72, 71, 70 },
    { 75, 74, 73 },
    { 78, 77, 76 },
    { 81, 80, 79 },
    { 84, 83, 82 },
    { 87, 86, 85 },
    { 90, 89, 88 },
    { 93, 92, 91 },
    { 96, 95, 94 },
    { 99, 98, 97 },
    { 102, 101, 100 },
    { 105, 104, 103 },
    { 108, 107, 106 },
    { 111, 110, 109 },
    { 114, 113, 112 },
    { 117, 116, 115 },
    { 120, 119, 118 },
    { 123, 122, 121 },
};

typedef struct WallpaperChangeFlashTask {
    BoxView *boxView;
    s16 currentIndex;
    s16 targetIndex;
    s16 step;
    s16 tickDelay;
    u32 plttOffset;
} WallpaperChangeFlashTask;

void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot);
void BoxView_LoadWallpaperPltt(BoxView *boxView, const BoxCustomization *customization, int plttSlot, BOOL refreshNow);
void BoxView_LoadWallpaperTiles(BoxView *boxView, const BoxCustomization *customization, int tileStart);
void BoxView_LoadWallpaperTilemap(BoxView *boxView, const BoxCustomization *customization, u32 tilemapRow, u32 tileOffset, u32 plttSlot);
void BoxView_ScrollTask(SysTask *task, void *param);
void BoxView_ScrollVBlankTask(SysTask *task, void *param);
void BoxView_InitIconScrollPositions(BoxView *boxView, fx32 stepX, s32 distanceX);
void BoxView_StepIconScroll(BoxView *boxView, fx32 stepX);
void BoxView_CreateColumnIcons(BoxView *boxView, MonIcon *icon, int iconX, int col);
void BoxView_DeleteColumnIcons(BoxView *boxView, MonIcon *monIcon, int col);
void BoxView_PrepareIconData(BoxView *boxView, u32 boxID);
void BoxView_StartWallpaperChangeFlash(BoxView *boxView, int startIndex, int targetIndex, u32 plttOffset);
void BoxView_WallpaperChangeFlashTask(SysTask *task, void *param);
void BoxView_OnWallpaperChangeFlashDone(void *param);
void BoxView_ReloadWallpaperTask(SysTask *task, void *param);
void BoxView_StartWallpaperReload(BoxView *boxView);
u32 BoxView_GetIconPriority(u32 boxPos);
void BoxView_CreateAllIcons(BoxView *boxView, MonIconHelper *monIconHelper, u32 boxID, u32 page, s32 distanceX, MonIcon *boxIcon);
void BoxView_UpdateOutgoingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);
void BoxView_UpdateIncomingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);
void BoxView_SnapIconsToGrid(BoxView *boxView, MonIcon *monIcon);
void BoxView_WriteWallpaperTilemap(u16 *buffer, const u16 *screenData, u32 tilemapRow, u32 tileOffset, u32 plttSlot);
static void BoxView_UpdateIconForm(BoxView *boxView, u32 posInBox);

extern const u16 sPagePlttSlot[2];

BOOL BoxView_Init(BoxView *boxView, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused)
{
    boxView->boxID = boxApp->customization.boxID;
    boxView->unk_01 = 11;
    boxView->currentPage = 0;
    boxView->compareModeXOffset = BoxGraphics_GetCompareModeXOffset(boxGraphics);
    boxView->unk_5854 = 72 + boxView->compareModeXOffset;
    boxView->unk_5858 = (256 + 16) + boxView->compareModeXOffset;
    boxView->monIconHelper = BoxGraphics_GetMonIconHelper(boxGraphics);

    MonIconHelper_InitIcons(boxView->monIconHelper, boxView->icons[0], MAX_MONS_PER_BOX);
    MonIconHelper_InitIcons(boxView->monIconHelper, boxView->icons[1], MAX_MONS_PER_BOX);

    boxView->bgConfig = bgConfig;
    boxView->boxApp = boxApp;
    boxView->boxGraphics = boxGraphics;

    return TRUE;
}

void BoxView_Free(BoxView *boxView)
{
    MonIconHelper_DeleteIcons(boxView->monIconHelper, boxView->icons[0], MAX_MONS_PER_BOX);
    MonIconHelper_DeleteIcons(boxView->monIconHelper, boxView->icons[1], MAX_MONS_PER_BOX);
}

void BoxView_InitBgScroll(BoxView *boxView)
{
    boxView->bgScrollX = Bg_GetXOffset(boxView->bgConfig, 3);
    boxView->bgScrollX -= boxView->compareModeXOffset;
    boxView->bgScrollX &= (REG_G2_BG3HOFS_OFFSET_MASK);

    Bg_SetOffset(boxView->bgConfig, BG_LAYER_MAIN_3, 0, boxView->bgScrollX);
    Bg_FillTilemapRect(boxView->bgConfig, 3, 0x18, 0, 0, 64, 32, 9);
}

void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot)
{
    if (boxChangeDirection != 0) {
        *tileOffset = (boxView->currentPage ^ 1) * (21 * 20);
        *tilemapRow = (boxView->unk_01 + (boxChangeDirection * (21 + 2))) & 63;
        *plttSlot = sPagePlttSlot[boxView->currentPage ^ 1];
    } else {
        *tileOffset = boxView->currentPage * (21 * 20);
        *tilemapRow = boxView->unk_01;
        *plttSlot = sPagePlttSlot[boxView->currentPage];
    }
}

void BoxView_Show(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection, BOOL refreshNow)
{
    u32 tileOffset, tilemapRow, plttSlot;

    BoxView_GetWallpaperLayout(boxView, boxChangeDirection, &tileOffset, &tilemapRow, &plttSlot);
    BoxView_LoadWallpaperPltt(boxView, customization, plttSlot, refreshNow);
    BoxView_LoadWallpaperTiles(boxView, customization, tileOffset);
    BoxView_LoadWallpaperTilemap(boxView, customization, tilemapRow, tileOffset, plttSlot);

    if (refreshNow) {
        if (boxChangeDirection == 0) {
            BoxView_CreateAllIcons(boxView, boxView->monIconHelper, customization->boxID, boxView->currentPage, boxChangeDirection * ((21 + 2) * 8), boxView->icons[boxView->currentPage]);
        }
    }
}

void BoxView_LoadWallpaperPltt(BoxView *boxView, const BoxCustomization *customization, int plttSlot, BOOL refreshNow);

void BoxView_LoadWallpaperTiles(BoxView *boxView, const BoxCustomization *customization, int tileStart);

void BoxView_LoadWallpaperTilemap(BoxView *boxView, const BoxCustomization *customization, u32 tilemapRow, u32 tileOffset, u32 plttSlot);

void BoxView_StartScroll(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection);

BOOL BoxView_IsScrollDone(BoxView *boxView);

void BoxView_ScrollTask(SysTask *task, void *param);

void BoxView_ScrollVBlankTask(SysTask *task, void *param);

void BoxView_InitIconScrollPositions(BoxView *boxView, fx32 stepX, s32 distanceX);

void BoxView_StepIconScroll(BoxView *boxView, fx32 stepX);

void BoxView_CreateColumnIcons(BoxView *boxView, MonIcon *icon, int iconX, int col);

void BoxView_DeleteColumnIcons(BoxView *boxView, MonIcon *monIcon, int col);

void BoxView_PrepareIconData(BoxView *boxView, u32 boxID);

void BoxView_StartWallpaperChangeFlash(BoxView *boxView, int startIndex, int targetIndex, u32 plttOffset);

void BoxView_WallpaperChangeFlashTask(SysTask *task, void *param);

void BoxView_OnWallpaperChangeFlashDone(void *param);

extern int sWallpaperReloadStep;

void BoxView_ReloadWallpaperTask(SysTask *task, void *param);

void BoxView_StartWallpaperReload(BoxView *boxView);

void BoxView_StartWallpaperChange(BoxView *boxView);

BOOL BoxView_IsWallpaperChangeDone(BoxView *boxView);

void BoxView_PickUpIcon(BoxView *boxView, u32 boxPos, s32 tileOffset, MonIcon *monIcon);

void BoxView_PlaceDownIcon(BoxView *boxView, u32 boxPos, const MonIcon *monIcon);

MonIcon *BoxView_GetIcon(BoxView *boxView, u32 posInBox);

void BoxView_CreateMissingIcons(BoxView *boxView);

u32 BoxView_GetIconPriority(u32 boxPos);

void BoxView_CreateAllIcons(BoxView *boxView, MonIconHelper *monIconHelper, u32 boxID, u32 page, s32 distanceX, MonIcon *boxIcon);

void BoxView_UpdateOutgoingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);

void BoxView_UpdateIncomingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);

void BoxView_SnapIconsToGrid(BoxView *boxView, MonIcon *monIcon);

void BoxView_WriteWallpaperTilemap(u16 *buffer, const u16 *screenData, u32 tilemapRow, u32 tileOffset, u32 plttSlot);

void BoxView_StartReleaseMonAnimation(BoxView *boxView, u32 boxCursorPosition);

BOOL BoxView_IsReleaseMonAnimationDone(BoxView *boxView);

void BoxView_UpdateMarkingsTransparency(BoxView *boxView);

void BoxView_UpdateHeldItemIcon(BoxView *boxView, u32 posInBox, u32 item);

void BoxView_UpdateIconForm(BoxView *boxView, u32 posInBox);

void BoxView_UpdateMarkingsIcon(BoxView *boxView);

void BoxView_ApplyMultiSelectMonShading(BoxView *boxView);

void BoxView_ClearMultiSelectShading(BoxView *boxView);
