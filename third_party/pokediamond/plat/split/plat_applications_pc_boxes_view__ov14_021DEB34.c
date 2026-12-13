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

void BoxView_CreateAllIcons(BoxView *boxView, MonIconHelper *monIconHelper, u32 boxID, u32 page, s32 distanceX, MonIcon *boxIcon)
{
    BoxPokemon *boxMon;
    u32 species, col, row, boxPos, tileOffset;

    tileOffset = (BOX_ICON_TILE_BASE + (page * BOX_ICON_PAGE_TILE_COUNT));
    boxPos = 0;

    for (row = 0; row < MAX_PC_ROWS; row++) {
        for (col = 0; col < MAX_PC_COLS; col++) {
            boxMon = PCBoxes_GetBoxMonAt(monIconHelper->boxApp->pcBoxes, boxID, boxPos);
            species = BoxPokemon_GetValue((BoxPokemon *)boxMon, MON_DATA_SPECIES, NULL);

            if (species != 0) {
                MonIconHelper_CreateIcon(monIconHelper, boxMon, BOX_GRID_LEFT + boxView->compareModeXOffset + BOX_GRID_CELL_SIZE * col + distanceX, BOX_GRID_TOP + BOX_GRID_CELL_SIZE * row, 2, BoxView_GetIconPriority(boxPos), tileOffset, boxIcon);
            }

            boxIcon++;
            boxPos++;
            tileOffset += MON_ICON_TILE_COUNT;
        }
    }
}

void BoxView_UpdateOutgoingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep)
{
    VecFx32 pos;
    int col, row;

    for (row = 0; row < MAX_PC_ROWS; row++) {
        for (col = 0; col < MAX_PC_COLS; col++) {
            if (icons->sprite != NULL) {
                pos = *(Sprite_GetPosition(icons->sprite));
                pos.x = boxView->unk_68[scrollStep][col];
                Sprite_SetPosition(icons->sprite, &pos);
            }

            icons++;
        }
    }
}

void BoxView_UpdateIncomingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep)
{
    VecFx32 pos;
    int col, row;

    for (row = 0; row < MAX_PC_ROWS; row++) {
        for (col = 0; col < MAX_PC_COLS; col++) {
            if (icons->sprite != NULL) {
                pos = *(Sprite_GetPosition(icons->sprite));
                pos.x = boxView->unk_38[scrollStep][col];
                Sprite_SetPosition(icons->sprite, &pos);
            }

            icons++;
        }
    }
}

void BoxView_SnapIconsToGrid(BoxView *boxView, MonIcon *monIcon)
{
    VecFx32 pos;
    int col, row;

    pos.z = 0;

    for (row = 0; row < MAX_PC_ROWS; row++) {
        pos.y = (BOX_GRID_TOP + row * BOX_GRID_CELL_SIZE) * FX32_ONE;

        for (col = 0; col < MAX_PC_COLS; col++) {
            pos.x = (BOX_GRID_LEFT + boxView->compareModeXOffset + col * BOX_GRID_CELL_SIZE) * FX32_ONE;

            if (monIcon->sprite != NULL) {
                Sprite_SetPosition(monIcon->sprite, &pos);
            }

            monIcon++;
        }
    }
}

void BoxView_WriteWallpaperTilemap(u16 *buffer, const u16 *screenData, u32 tilemapRow, u32 tileOffset, u32 plttSlot)
{
    u32 srcCol, row;
    u16 *dest;
    u16 value;

    if (tilemapRow >= 32) {
        buffer += 1024;
    }

    for (srcCol = 0; srcCol < 21; srcCol++) {
        dest = buffer + ((32 * 0) + (tilemapRow & 31));

        for (row = 0; row < 20; row++) {
            value = screenData[row * 21 + srcCol];
            value = ((GX_SCRFMT_TEXT_CHARNAME_MASK & value) + tileOffset) | ((GX_SCRFMT_TEXT_HF_MASK | GX_SCRFMT_TEXT_VF_MASK) & value) | (plttSlot << GX_SCRFMT_TEXT_COLORPLTT_SHIFT);
            *dest = value;
            dest += 32;
        }

        for (row = 0; row < 4; row++) {
            *dest = (plttSlot << GX_SCRFMT_TEXT_COLORPLTT_SHIFT) | (tileOffset + 0);
            dest += 32;
        }

        tilemapRow = (tilemapRow + 1) & 63;

        if (tilemapRow == 0) {
            buffer -= 1024;
        }

        if (tilemapRow == 32) {
            buffer += 1024;
        }
    }

    for (srcCol = 0; srcCol < 2; srcCol++) {
        dest = buffer + ((32 * 0) + (tilemapRow & 31));

        for (row = 0; row < (20 + 4); row++) {
            *dest = (plttSlot << GX_SCRFMT_TEXT_COLORPLTT_SHIFT) | (tileOffset + 0);
            dest += 32;
        }

        tilemapRow = (tilemapRow + 1) & 63;

        if (tilemapRow == 0) {
            buffer -= 1024;
        }

        if (tilemapRow == 32) {
            buffer += 1024;
        }
    }
}

void BoxView_StartReleaseMonAnimation(BoxView *boxView, u32 boxCursorPosition)
{
    boxView->boxCursorPosition = boxCursorPosition;
    boxView->releaseAnimStep = 0;

    MonIconHelper_SetIconAnim(boxView->monIconHelper, &(boxView->icons[boxView->currentPage][boxCursorPosition]), MON_ICON_ANIM_RELEASE);
}

BOOL BoxView_IsReleaseMonAnimationDone(BoxView *boxView)
{
    MonIcon *monIcon = &(boxView->icons[boxView->currentPage][boxView->boxCursorPosition]);

    switch (boxView->releaseAnimStep) {
    case RELEASE_ANIM_STEP_RELEASING:
        if (MonIconHelper_IsIconAnimDone(boxView->monIconHelper, monIcon)) {
            const BoxApplicationManager *boxAppMan = BoxGraphics_GetBoxAppMan(boxView->boxGraphics);

            if (BoxAppMan_HasCheckedCanReleaseMon(boxAppMan)) {
                if (BoxAppMan_CanReleaseMon(boxAppMan)) {
                    MonIconHelper_DeleteIcons(boxView->monIconHelper, monIcon, 1);
                    return TRUE;
                } else {
                    MonIconHelper_SetIconAnim(boxView->monIconHelper, monIcon, MON_ICON_ANIM_RELEASE_REJECTED);
                    boxView->releaseAnimStep++;
                }
            }
        }

        break;

    case RELEASE_ANIM_STEP_REJECTED:
        if (MonIconHelper_IsIconAnimDone(boxView->monIconHelper, monIcon)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void BoxView_UpdateMarkingsTransparency(BoxView *boxView)
{
    int monPosInBox;
    u32 mask = BoxApp_GetMonSpriteTransparencyMask(boxView->boxApp);

    for (monPosInBox = 0; monPosInBox < MAX_MONS_PER_BOX; monPosInBox++) {
        if (boxView->icons[boxView->currentPage][monPosInBox].sprite != NULL) {
            MonIconHelper_UpdateTransparency(boxView->monIconHelper, &(boxView->icons[boxView->currentPage][monPosInBox]), mask);
        }
    }
}

void BoxView_UpdateHeldItemIcon(BoxView *boxView, u32 posInBox, u32 item);

void BoxView_UpdateIconForm(BoxView *boxView, u32 posInBox);

void BoxView_UpdateMarkingsIcon(BoxView *boxView);

void BoxView_ApplyMultiSelectMonShading(BoxView *boxView);

void BoxView_ClearMultiSelectShading(BoxView *boxView);
