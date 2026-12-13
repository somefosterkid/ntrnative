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

void BoxPartyGraphics_PlaceDownIcon(BoxPartyGraphics *partyGraphics, u32 partySlot, const MonIcon *monIcon)
{
    u32 slot = Party_GetCurrentCount(partyGraphics->boxApp->party) - 1;
    u32 tileOffset = PARTY_ICON_TILE_BASE + PARTY_ICON_TILE_COUNT * slot;
    MonIcon *slotIcon = &partyGraphics->monIcons[slot];

    MonIcon_Copy(monIcon, slotIcon, 1);
    MonIconHelper_MoveIconTiles(partyGraphics->monIconHelper, slotIcon, tileOffset);
    Sprite_SetExplicitPriority(slotIcon->sprite, 1);
    BoxGraphics_SetSpritePriority(slotIcon->sprite, PARTY_ICON_SPRITE_PRIORITY_BASE + slot);

    partyGraphics->animSlot = partySlot;
}

void BoxPartyGraphics_PlaceDownIconAtSlot(BoxPartyGraphics *partyGraphics, u32 partySlot, const MonIcon *monIcon)
{
    u32 slot = partySlot;
    u32 tileOffset = PARTY_ICON_TILE_BASE + PARTY_ICON_TILE_COUNT * slot;
    MonIcon *slotIcon = &partyGraphics->monIcons[slot];

    MonIcon_Copy(monIcon, slotIcon, 1);
    MonIconHelper_MoveIconTiles(partyGraphics->monIconHelper, slotIcon, tileOffset);
    Sprite_SetExplicitPriority(slotIcon->sprite, 1);
    BoxGraphics_SetSpritePriority(slotIcon->sprite, PARTY_ICON_SPRITE_PRIORITY_BASE + slot);

    partyGraphics->animSlot = partySlot;
}

MonIcon *BoxPartyGraphics_GetIcon(BoxPartyGraphics *partyGraphics, u32 partySlot);

void BoxPartyGraphics_GetCursorSlotPosition(BoxPartyGraphics *partyGraphics, u32 partyPosition, s32 *x, s32 *y);

void BoxPartyGraphics_DrawPanel(BoxPartyGraphics *partyGraphics, u32 hiddenRows);

void BoxPartyGraphics_InitShiftPositions(BoxPartyGraphics *partyGraphics, VecFx32 *positions);

void BoxPartyGraphics_MoveIconsY(BoxPartyGraphics *partyGraphics, fx32 dy);

void BoxPartyGraphics_CreateIcons(BoxPartyGraphics *partyGraphics, BOOL visible);

void BoxPartyGraphics_DeleteIcons(BoxPartyGraphics *partyGraphics);
