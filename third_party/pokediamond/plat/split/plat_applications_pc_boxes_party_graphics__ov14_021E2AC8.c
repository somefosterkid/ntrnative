#include "applications/pc_boxes/party_graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"
#include "applications/pc_boxes/view.h"

#include "bg_window.h"
#include "coordinates.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "party.h"
#include "pokemon.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

extern const CoordinatesU16 sPartyIconPositions[MAX_PARTY_SIZE];

void BoxPartyGraphics_SlideInTask(SysTask *task, void *param);
void BoxPartyGraphics_SlideOutTask(SysTask *task, void *param);
void BoxPartyGraphics_ShiftIconsTask(SysTask *task, void *param);
void BoxPartyGraphics_GlideIconTask(SysTask *task, void *param);
void BoxPartyGraphics_DrawPanel(BoxPartyGraphics *partyGraphics, u32 hiddenRows);
void BoxPartyGraphics_InitShiftPositions(BoxPartyGraphics *partyGraphics, VecFx32 *positions);
void BoxPartyGraphics_MoveIconsY(BoxPartyGraphics *partyGraphics, fx32 dy);
void BoxPartyGraphics_CreateIcons(BoxPartyGraphics *partyGraphics, BOOL visible);
void BoxPartyGraphics_DeleteIcons(BoxPartyGraphics *partyGraphics);

BOOL BoxPartyGraphics_Init(BoxPartyGraphics *partyGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxPartyGraphics_Free(BoxPartyGraphics *partyGraphics)
{
    if (partyGraphics->panelScreenBuffer != NULL) {
        Heap_Free(partyGraphics->panelScreenBuffer);
    }

    if (partyGraphics->shiftPositions != NULL) {
        Heap_Free(partyGraphics->shiftPositions);
    }

    BoxPartyGraphics_DeleteIcons(partyGraphics);
}

void BoxPartyGraphics_ShowInstantly(BoxPartyGraphics *partyGraphics)
{
    partyGraphics->hiddenRows = 0;
    BoxPartyGraphics_DrawPanel(partyGraphics, partyGraphics->hiddenRows);
    BoxPartyGraphics_CreateIcons(partyGraphics, TRUE);
    Bg_CopyTilemapBufferToVRAM(partyGraphics->bgConfig, BG_LAYER_MAIN_2);
}

void BoxPartyGraphics_Open(BoxPartyGraphics *partyGraphics)
{
    BoxPartyGraphics_CreateIcons(partyGraphics, FALSE);

    partyGraphics->hiddenRows = PARTY_PANEL_HEIGHT;
    partyGraphics->isAnimating = (BoxGraphics_StartVBlankTask(BoxPartyGraphics_SlideInTask, partyGraphics, 0) != NULL);
}

BOOL BoxPartyGraphics_HasFinishedAnimating(BoxPartyGraphics *partyGraphics)
{
    return partyGraphics->isAnimating == FALSE;
}

void BoxPartyGraphics_SlideInTask(SysTask *task, void *param)
{
    BoxPartyGraphics *partyGraphics = (BoxPartyGraphics *)param;
    fx32 dy;

    if (partyGraphics->hiddenRows > PARTY_PANEL_SLIDE_ROWS) {
        dy = -((PARTY_PANEL_SLIDE_ROWS * TILE_HEIGHT_PIXELS) << FX32_SHIFT);
        partyGraphics->hiddenRows -= PARTY_PANEL_SLIDE_ROWS;
    } else {
        dy = -((partyGraphics->hiddenRows * TILE_HEIGHT_PIXELS) << FX32_SHIFT);
        partyGraphics->hiddenRows = 0;
    }

    BoxPartyGraphics_DrawPanel(partyGraphics, partyGraphics->hiddenRows);
    Bg_CopyTilemapBufferToVRAM(partyGraphics->bgConfig, BG_LAYER_MAIN_2);
    BoxPartyGraphics_MoveIconsY(partyGraphics, dy);

    if (partyGraphics->hiddenRows == 0) {
        partyGraphics->isAnimating = FALSE;
        SysTask_Done(task);
    }
}

void BoxPartyGraphics_Close(BoxPartyGraphics *partyGraphics)
{
    partyGraphics->isAnimating = (BoxGraphics_StartVBlankTask(BoxPartyGraphics_SlideOutTask, partyGraphics, 0) != NULL);
}

BOOL BoxPartyGraphics_IsClosed(BoxPartyGraphics *partyGraphics)
{
    if (partyGraphics->isAnimating == FALSE) {
        BoxPartyGraphics_DeleteIcons(partyGraphics);
        return TRUE;
    }

    return FALSE;
}

void BoxPartyGraphics_SlideOutTask(SysTask *task, void *param)
{
    BoxPartyGraphics *partyGraphics = (BoxPartyGraphics *)param;
    fx32 dy;

    if (partyGraphics->hiddenRows < PARTY_PANEL_HEIGHT - PARTY_PANEL_SLIDE_ROWS) {
        dy = (PARTY_PANEL_SLIDE_ROWS * TILE_HEIGHT_PIXELS) << FX32_SHIFT;
        partyGraphics->hiddenRows += PARTY_PANEL_SLIDE_ROWS;
    } else {
        dy = ((PARTY_PANEL_HEIGHT - partyGraphics->hiddenRows) * TILE_HEIGHT_PIXELS) << FX32_SHIFT;
        partyGraphics->hiddenRows = PARTY_PANEL_HEIGHT;
    }

    if (partyGraphics->hiddenRows > PARTY_PANEL_OVERFLOW_ROWS) {
        u32 clearTopRow, clearRowCount;

        clearRowCount = (u32)(dy >> FX32_SHIFT) / TILE_HEIGHT_PIXELS;
        clearTopRow = partyGraphics->hiddenRows - PARTY_PANEL_OVERFLOW_ROWS - clearRowCount;

        Bg_FillTilemapRect(partyGraphics->bgConfig, BG_LAYER_MAIN_2, 0, partyGraphics->tilemapLeft, clearTopRow, PARTY_PANEL_WIDTH, clearRowCount, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    }

    BoxPartyGraphics_DrawPanel(partyGraphics, partyGraphics->hiddenRows);
    Bg_CopyTilemapBufferToVRAM(partyGraphics->bgConfig, BG_LAYER_MAIN_2);
    BoxPartyGraphics_MoveIconsY(partyGraphics, dy);

    if (partyGraphics->hiddenRows == PARTY_PANEL_HEIGHT) {
        partyGraphics->isAnimating = FALSE;
        SysTask_Done(task);
    }
}

void BoxPartyGraphics_ShiftIconsUp(BoxPartyGraphics *partyGraphics)
{
    int partyCount = Party_GetCurrentCount(partyGraphics->boxApp->party);

    if (partyGraphics->animSlot < partyCount) {
        int shiftCount = partyCount - partyGraphics->animSlot;

        for (int slot = partyGraphics->animSlot; slot < MAX_PARTY_SIZE - 1; slot++) {
            MonIcon_Copy(&partyGraphics->monIcons[slot + 1], &partyGraphics->monIcons[slot], 1);
            MonIconHelper_InitIcons(partyGraphics->monIconHelper, &partyGraphics->monIcons[slot + 1], 1);

            if (partyGraphics->monIcons[slot].sprite != NULL) {
                MonIconHelper_MoveIconTiles(partyGraphics->monIconHelper, &partyGraphics->monIcons[slot], PARTY_ICON_TILE_BASE + PARTY_ICON_TILE_COUNT * slot);
            }
        }

        partyGraphics->shiftCount = shiftCount;
        partyGraphics->animFrame = 0;
        partyGraphics->isAnimating = (BoxGraphics_StartVBlankTask(BoxPartyGraphics_ShiftIconsTask, partyGraphics, 0) != NULL);
    } else {
        partyGraphics->isAnimating = FALSE;
    }
}

void BoxPartyGraphics_ShiftIconsTask(SysTask *task, void *param)
{
    BoxPartyGraphics *partyGraphics;
    VecFx32 *pos;
    int slot, i, shiftCount;

    partyGraphics = (BoxPartyGraphics *)param;
    slot = partyGraphics->animSlot;
    shiftCount = partyGraphics->shiftCount;
    pos = partyGraphics->shiftPositions + (slot * PARTY_ICON_ANIM_FRAMES + partyGraphics->animFrame);

    for (i = 0; i < shiftCount; i++) {
        if (partyGraphics->monIcons[slot].sprite != NULL) {
            Sprite_SetPosition(partyGraphics->monIcons[slot].sprite, pos);
        }

        slot++;
        pos += PARTY_ICON_ANIM_FRAMES;
    }

    if (++(partyGraphics->animFrame) >= PARTY_ICON_ANIM_FRAMES) {
        partyGraphics->isAnimating = FALSE;
        SysTask_Done(task);
    }
}

BOOL BoxPartyGraphics_HasFinishedAnimating2(BoxPartyGraphics *partyGraphics)
{
    return partyGraphics->isAnimating == FALSE;
}

void BoxPartyGraphics_GlideIconToLastSlot(BoxPartyGraphics *partyGraphics);

BOOL BoxPartyGraphics_HasFinishedAnimating3(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_GlideIconTask(SysTask *task, void *param);

void BoxPartyGraphics_StoreMon(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_StartReleaseMonAnimation(BoxPartyGraphics *partyGraphics, u32 partySlot);

BOOL BoxPartyGraphics_IsReleaseMonAnimationDone(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_UpdateMarkingsTransparency(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_UpdateHeldItemIcon(BoxPartyGraphics *partyGraphics, u32 partySlot, u32 item);

void BoxPartyGraphics_UpdateMarkingsIcon(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_PickUpIcon(BoxPartyGraphics *partyGraphics, u32 partySlot, u32 tileOffset, MonIcon *monIcon);

void BoxPartyGraphics_PlaceDownIcon(BoxPartyGraphics *partyGraphics, u32 partySlot, const MonIcon *monIcon);

void BoxPartyGraphics_PlaceDownIconAtSlot(BoxPartyGraphics *partyGraphics, u32 partySlot, const MonIcon *monIcon);

MonIcon *BoxPartyGraphics_GetIcon(BoxPartyGraphics *partyGraphics, u32 partySlot);

void BoxPartyGraphics_GetCursorSlotPosition(BoxPartyGraphics *partyGraphics, u32 partyPosition, s32 *x, s32 *y);

void BoxPartyGraphics_DrawPanel(BoxPartyGraphics *partyGraphics, u32 hiddenRows);

void BoxPartyGraphics_InitShiftPositions(BoxPartyGraphics *partyGraphics, VecFx32 *positions);

void BoxPartyGraphics_MoveIconsY(BoxPartyGraphics *partyGraphics, fx32 dy);

void BoxPartyGraphics_CreateIcons(BoxPartyGraphics *partyGraphics, BOOL visible);

void BoxPartyGraphics_DeleteIcons(BoxPartyGraphics *partyGraphics);
