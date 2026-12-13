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

BOOL BoxView_Init(BoxView *boxView, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused);

void BoxView_Free(BoxView *boxView);

void BoxView_InitBgScroll(BoxView *boxView);

void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot);

void BoxView_Show(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection, BOOL refreshNow);

void BoxView_LoadWallpaperPltt(BoxView *boxView, const BoxCustomization *customization, int plttSlot, BOOL refreshNow);

void BoxView_LoadWallpaperTiles(BoxView *boxView, const BoxCustomization *customization, int tileStart);

void BoxView_LoadWallpaperTilemap(BoxView *boxView, const BoxCustomization *customization, u32 tilemapRow, u32 tileOffset, u32 plttSlot);

void BoxView_StartScroll(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection)
{
    boxView->scrollStartX = (Bg_GetXOffset(boxView->bgConfig, 3) & (REG_G2_BG3HOFS_OFFSET_MASK)) << FX32_SHIFT;
    boxView->scrollTargetX = boxView->scrollStartX + ((((21 + 2) * 8) * boxChangeDirection) << FX32_SHIFT);
    boxView->scrollStepX = (boxView->scrollTargetX - boxView->scrollStartX) / (15 * 2);
    boxView->scrollTargetX >>= FX32_SHIFT;
    boxView->scrollTargetX &= (REG_G2_BG3HOFS_OFFSET_MASK);
    boxView->scrollTicksRemaining = (15 * 2);
    boxView->previousPage = boxView->currentPage;
    boxView->unk_01 += ((21 + 2) * boxChangeDirection);
    boxView->unk_01 &= 63;
    boxView->currentPage ^= 1;

    BoxView_PrepareIconData(boxView, customization->boxID);
    BoxView_InitIconScrollPositions(boxView, boxView->scrollStepX, boxChangeDirection * ((21 + 2) * 8));

    boxView->pendingBoxID = customization->boxID;
    boxView->pendingPage = boxView->currentPage;

    boxView->scrollStep = 1;
    boxView->scrollDone = 0;

    SysTask_Start(BoxView_ScrollTask, boxView, 0);
    BoxGraphics_StartVBlankTask(BoxView_ScrollVBlankTask, boxView, 1);
}

BOOL BoxView_IsScrollDone(BoxView *boxView)
{
    return boxView->scrollDone;
}

void BoxView_ScrollTask(SysTask *task, void *param)
{
    BoxView *boxView = (BoxView *)param;

    if (boxView->scrollTicksRemaining) {
        if (boxView->scrollStep == 2) {
            BoxView_StepIconScroll(boxView, boxView->scrollStepX);
            boxView->scrollStep = 0;
        }

        return;
    }

    boxView->bgScrollX = boxView->scrollTargetX;
    boxView->boxID = BoxApp_GetCurrentBox(boxView->boxApp);
    SysTask_Done(task);
    boxView->scrollDone = TRUE;
}

void BoxView_ScrollVBlankTask(SysTask *task, void *param)
{
    BoxView *boxView = (BoxView *)param;
    u32 outgoingPage = boxView->previousPage;
    u32 incomingPage = outgoingPage ^ 1;

    if (boxView->scrollTicksRemaining) {
        if (boxView->scrollStep < 2) {
            BoxView_UpdateOutgoingIconPositions(boxView, boxView->icons[outgoingPage], boxView->scrollStep);
            BoxView_UpdateIncomingIconPositions(boxView, boxView->icons[incomingPage], boxView->scrollStep);

            boxView->scrollStep++;
            boxView->bgScrollX = (boxView->scrollStartX >> FX32_SHIFT) & (REG_G2_BG3HOFS_OFFSET_MASK);
            boxView->scrollStartX += boxView->scrollStepX;
            Bg_SetOffset(boxView->bgConfig, BG_LAYER_MAIN_3, 0, boxView->bgScrollX);
            boxView->scrollTicksRemaining--;
        }
    } else {
        Bg_SetOffset(boxView->bgConfig, BG_LAYER_MAIN_3, 0, boxView->scrollTargetX);
        BoxView_SnapIconsToGrid(boxView, boxView->icons[incomingPage]);
        SysTask_Done(task);
    }
}

void BoxView_InitIconScrollPositions(BoxView *boxView, fx32 stepX, s32 distanceX)
{
    int col, iconX;

    for (col = 0; col < MAX_PC_COLS; col++) {
        boxView->unk_68[0][col] = (BOX_GRID_LEFT + boxView->compareModeXOffset + BOX_GRID_CELL_SIZE * col) * FX32_ONE;
        boxView->unk_68[1][col] = boxView->unk_68[0][col] - stepX;
        boxView->unk_38[0][col] = (BOX_GRID_LEFT + boxView->compareModeXOffset + BOX_GRID_CELL_SIZE * col + distanceX) * FX32_ONE;
        boxView->unk_38[1][col] = boxView->unk_38[0][col] - stepX;

        iconX = boxView->unk_38[1][col] >> FX32_SHIFT;

        if ((iconX > boxView->unk_5854) && (iconX < boxView->unk_5858)) {
            int incomingPage = boxView->previousPage ^ 1;
            BoxView_CreateColumnIcons(boxView, boxView->icons[incomingPage], iconX, col);
        }
    }
}

void BoxView_StepIconScroll(BoxView *boxView, fx32 stepX)
{
    int col, iconX, incomingPage, outgoingPage;

    outgoingPage = boxView->previousPage;
    incomingPage = outgoingPage ^ 1;

    for (col = 0; col < MAX_PC_COLS; col++) {
        iconX = boxView->unk_68[1][col] >> FX32_SHIFT;

        if ((iconX <= boxView->unk_5854) || (iconX >= boxView->unk_5858)) {
            BoxView_DeleteColumnIcons(boxView, boxView->icons[outgoingPage], col);
        }

        boxView->unk_68[0][col] = boxView->unk_68[1][col] - stepX;
        boxView->unk_68[1][col] = boxView->unk_68[0][col] - stepX;
        boxView->unk_38[0][col] = boxView->unk_38[1][col] - stepX;
        boxView->unk_38[1][col] = boxView->unk_38[0][col] - stepX;

        iconX = boxView->unk_38[1][col] >> FX32_SHIFT;

        if ((iconX > boxView->unk_5854) && (iconX < boxView->unk_5858)) {
            BoxView_CreateColumnIcons(boxView, boxView->icons[incomingPage], iconX, col);
        }
    }
}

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
