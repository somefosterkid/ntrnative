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

static void BoxPartyGraphics_SlideInTask(SysTask *task, void *param);
static void BoxPartyGraphics_SlideOutTask(SysTask *task, void *param);
static void BoxPartyGraphics_ShiftIconsTask(SysTask *task, void *param);
void BoxPartyGraphics_GlideIconTask(SysTask *task, void *param);
static void BoxPartyGraphics_DrawPanel(BoxPartyGraphics *partyGraphics, u32 hiddenRows);
static void BoxPartyGraphics_InitShiftPositions(BoxPartyGraphics *partyGraphics, VecFx32 *positions);
static void BoxPartyGraphics_MoveIconsY(BoxPartyGraphics *partyGraphics, fx32 dy);
static void BoxPartyGraphics_CreateIcons(BoxPartyGraphics *partyGraphics, BOOL visible);
static void BoxPartyGraphics_DeleteIcons(BoxPartyGraphics *partyGraphics);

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

void BoxPartyGraphics_GlideIconToLastSlot(BoxPartyGraphics *partyGraphics)
{
    u32 lastSlot = Party_GetCurrentCount(partyGraphics->boxApp->party) - 1;

    if (partyGraphics->animSlot > lastSlot) {
        VecFx32 pos;

        pos = *Sprite_GetPosition(partyGraphics->monIcons[lastSlot].sprite);
        partyGraphics->moveStepX = (((sPartyIconPositions[lastSlot].x + partyGraphics->xOffset) << FX32_SHIFT) - pos.x) / PARTY_ICON_ANIM_FRAMES;
        partyGraphics->moveStepY = ((sPartyIconPositions[lastSlot].y << FX32_SHIFT) - pos.y) / PARTY_ICON_ANIM_FRAMES;
        partyGraphics->animFrame = 0;
        partyGraphics->animSlot = lastSlot;
        partyGraphics->isAnimating = (BoxGraphics_StartVBlankTask(BoxPartyGraphics_GlideIconTask, partyGraphics, 0) != NULL);
    } else {
        partyGraphics->isAnimating = FALSE;
    }
}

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
