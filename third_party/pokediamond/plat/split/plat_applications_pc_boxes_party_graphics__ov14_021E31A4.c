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

void BoxPartyGraphics_Free(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_ShowInstantly(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_Open(BoxPartyGraphics *partyGraphics);

BOOL BoxPartyGraphics_HasFinishedAnimating(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_SlideInTask(SysTask *task, void *param);

void BoxPartyGraphics_Close(BoxPartyGraphics *partyGraphics);

BOOL BoxPartyGraphics_IsClosed(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_SlideOutTask(SysTask *task, void *param);

void BoxPartyGraphics_ShiftIconsUp(BoxPartyGraphics *partyGraphics);

void BoxPartyGraphics_ShiftIconsTask(SysTask *task, void *param);

BOOL BoxPartyGraphics_HasFinishedAnimating2(BoxPartyGraphics *partyGraphics);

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

void BoxPartyGraphics_DrawPanel(BoxPartyGraphics *partyGraphics, u32 hiddenRows)
{
    u32 srcOffset, rowCount, topRow;

    if (hiddenRows <= PARTY_PANEL_OVERFLOW_ROWS) {
        srcOffset = (PARTY_PANEL_OVERFLOW_ROWS - hiddenRows) * PARTY_PANEL_WIDTH * sizeof(u16);
        rowCount = SCREEN_HEIGHT_TILES;
        topRow = 0;
    } else {
        if (hiddenRows >= PARTY_PANEL_HEIGHT) {
            return;
        }

        srcOffset = 0;
        rowCount = PARTY_PANEL_HEIGHT - hiddenRows;
        topRow = SCREEN_HEIGHT_TILES - rowCount;
    }

    Bg_LoadToTilemapRect(partyGraphics->bgConfig, BG_LAYER_MAIN_2, ((u8 *)partyGraphics->panelScreenData->rawData) + srcOffset, partyGraphics->tilemapLeft, topRow, PARTY_PANEL_WIDTH, rowCount);
}

void BoxPartyGraphics_InitShiftPositions(BoxPartyGraphics *partyGraphics, VecFx32 *positions)
{
    fx32 stepX, stepY;
    u32 slot, frame;

    for (slot = 0; slot < (MAX_PARTY_SIZE - 1); slot++) {
        stepX = (sPartyIconPositions[slot].x - sPartyIconPositions[slot + 1].x) * FX32_ONE / PARTY_ICON_ANIM_FRAMES;
        stepY = (sPartyIconPositions[slot].y - sPartyIconPositions[slot + 1].y) * FX32_ONE / PARTY_ICON_ANIM_FRAMES;

        for (frame = 0; frame < PARTY_ICON_ANIM_FRAMES - 1; frame++) {
            positions[frame].x = (sPartyIconPositions[slot + 1].x + partyGraphics->xOffset) * FX32_ONE + stepX * (frame + 1);
            positions[frame].y = sPartyIconPositions[slot + 1].y * FX32_ONE + stepY * (frame + 1);
            positions[frame].z = 0;
        }

        positions[frame].x = (sPartyIconPositions[slot].x + partyGraphics->xOffset) * FX32_ONE;
        positions[frame].y = sPartyIconPositions[slot].y * FX32_ONE;
        positions[frame].z = 0;
        positions += PARTY_ICON_ANIM_FRAMES;
    }
}

void BoxPartyGraphics_MoveIconsY(BoxPartyGraphics *partyGraphics, fx32 dy)
{
    VecFx32 pos;

    for (int slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        if (partyGraphics->monIcons[slot].sprite != NULL) {
            pos = *Sprite_GetPosition(partyGraphics->monIcons[slot].sprite);
            pos.y += dy;
            Sprite_SetPosition(partyGraphics->monIcons[slot].sprite, &pos);

            if (dy < 0) {
                if (pos.y < PARTY_ICON_HIDE_Y << FX32_SHIFT) {
                    Sprite_SetDrawFlag(partyGraphics->monIcons[slot].sprite, TRUE);
                }
            } else {
                if (pos.y >= PARTY_ICON_HIDE_Y << FX32_SHIFT) {
                    Sprite_SetDrawFlag(partyGraphics->monIcons[slot].sprite, FALSE);
                }
            }
        } else {
            break;
        }
    }
}

void BoxPartyGraphics_CreateIcons(BoxPartyGraphics *partyGraphics, BOOL visible)
{
    Pokemon *mon;
    int slot, count, yOffset;

    yOffset = (visible) ? 0 : PARTY_ICON_HIDE_Y;
    count = Party_GetCurrentCount(partyGraphics->boxApp->party);

    for (slot = 0; slot < count; slot++) {
        mon = Party_GetPokemonBySlotIndex(partyGraphics->boxApp->party, slot);
        MonIconHelper_CreateIcon(partyGraphics->monIconHelper, (BoxPokemon *)mon, sPartyIconPositions[slot].x + partyGraphics->xOffset, sPartyIconPositions[slot].y + yOffset, 1, PARTY_ICON_SPRITE_PRIORITY_BASE + slot, PARTY_ICON_TILE_BASE + PARTY_ICON_TILE_COUNT * slot, &partyGraphics->monIcons[slot]);
        Sprite_SetDrawFlag(partyGraphics->monIcons[slot].sprite, visible);
    }
}

void BoxPartyGraphics_DeleteIcons(BoxPartyGraphics *partyGraphics)
{
    int slot, count;

    count = Party_GetCurrentCount(partyGraphics->boxApp->party);

    for (slot = 0; slot < count; slot++) {
        if (partyGraphics->monIcons[slot].sprite != NULL) {
            MonIconHelper_DeleteIcons(partyGraphics->monIconHelper, &partyGraphics->monIcons[slot], 1);
        }
    }
}
