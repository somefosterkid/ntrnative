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
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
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

BOOL BoxView_Init(BoxView *boxView, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused);

void BoxView_Free(BoxView *boxView);

void BoxView_InitBgScroll(BoxView *boxView);

void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot);

void BoxView_Show(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection, BOOL refreshNow);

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

void BoxView_UpdateMarkingsIcon(BoxView *boxView)
{
    u32 posInBox = BoxApp_GetCursorBoxPosition(boxView->boxApp);
    u32 monMarkings = BoxApp_GetPreviewedMonMarkings(boxView->boxApp);

    if (boxView->icons[boxView->currentPage][posInBox].sprite != NULL) {
        MonIconHelper_SetMarkings(boxView->monIconHelper, &(boxView->icons[boxView->currentPage][posInBox]), monMarkings);
    }
}

void BoxView_ApplyMultiSelectMonShading(BoxView *boxView)
{
    u32 leftCol, rightCol, topRow, bottomRow, col, row, posInBox;

    BoxApp_GetMultiSelectBoundingBox(boxView->boxApp, &leftCol, &rightCol, &topRow, &bottomRow);

    posInBox = 0;

    for (row = 0; row < MAX_PC_ROWS; row++) {
        for (col = 0; col < MAX_PC_COLS; col++) {
            if (boxView->icons[boxView->currentPage][posInBox].sprite != NULL) {
                if (((u32)(col - leftCol) <= (u32)(rightCol - leftCol)) & ((u32)(row - topRow) <= (u32)(bottomRow - topRow))) {
                    MonIconHelper_SetMultiSelectShading(boxView->monIconHelper, &(boxView->icons[boxView->currentPage][posInBox]), TRUE);
                } else {
                    MonIconHelper_SetMultiSelectShading(boxView->monIconHelper, &(boxView->icons[boxView->currentPage][posInBox]), FALSE);
                }
            }

            posInBox++;
        }
    }
}

void BoxView_ClearMultiSelectShading(BoxView *boxView)
{
    for (int i = 0; i < MAX_MONS_PER_BOX; i++) {
        if (boxView->icons[boxView->currentPage][i].sprite != NULL) {
            MonIconHelper_SetMultiSelectShading(boxView->monIconHelper, &(boxView->icons[boxView->currentPage][i]), FALSE);
        }
    }
}
