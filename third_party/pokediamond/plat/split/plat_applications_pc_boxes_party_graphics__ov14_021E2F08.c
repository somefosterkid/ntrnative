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

void BoxPartyGraphics_StoreMon(BoxPartyGraphics *partyGraphics)
{
    u32 partySlot;

    if (partyGraphics->boxApp->depositBoxID == BoxApp_GetCurrentBox(partyGraphics->boxApp)) {
        BoxView_CreateMissingIcons(partyGraphics->boxView);
    }

    partySlot = BoxApp_GetCursorPartyPosition(partyGraphics->boxApp);
    MonIconHelper_DeleteIcons(partyGraphics->monIconHelper, &partyGraphics->monIcons[partySlot], 1);
    partyGraphics->animSlot = partySlot;
}

void BoxPartyGraphics_StartReleaseMonAnimation(BoxPartyGraphics *partyGraphics, u32 partySlot)
{
    partyGraphics->releaseAnimStep = RELEASE_ANIM_STEP_RELEASING;
    partyGraphics->animSlot = partySlot;
    MonIconHelper_SetIconAnim(partyGraphics->monIconHelper, &partyGraphics->monIcons[partySlot], MON_ICON_ANIM_RELEASE);
}

BOOL BoxPartyGraphics_IsReleaseMonAnimationDone(BoxPartyGraphics *partyGraphics)
{
    MonIcon *monIcon = &partyGraphics->monIcons[partyGraphics->animSlot];

    switch (partyGraphics->releaseAnimStep) {
    case RELEASE_ANIM_STEP_RELEASING:
        if (MonIconHelper_IsIconAnimDone(partyGraphics->monIconHelper, monIcon)) {
            const BoxApplicationManager *boxAppMan = BoxGraphics_GetBoxAppMan(partyGraphics->boxGraphics);

            if (BoxAppMan_HasCheckedCanReleaseMon(boxAppMan)) {
                if (BoxAppMan_CanReleaseMon(boxAppMan)) {
                    MonIconHelper_DeleteIcons(partyGraphics->monIconHelper, monIcon, 1);
                    return TRUE;
                } else {
                    MonIconHelper_SetIconAnim(partyGraphics->monIconHelper, monIcon, MON_ICON_ANIM_RELEASE_REJECTED);
                    partyGraphics->releaseAnimStep++;
                }
            }
        }
        break;
    case RELEASE_ANIM_STEP_REJECTED:
        if (MonIconHelper_IsIconAnimDone(partyGraphics->monIconHelper, monIcon)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void BoxPartyGraphics_UpdateMarkingsTransparency(BoxPartyGraphics *partyGraphics)
{
    if (BoxApp_GetCursorLocation(partyGraphics->boxApp) == CURSOR_IN_PARTY) {
        u32 mask;

        mask = BoxApp_GetMonSpriteTransparencyMask(partyGraphics->boxApp);

        for (int i = 0; i < MAX_PARTY_SIZE; i++) {
            if (partyGraphics->monIcons[i].sprite != NULL) {
                MonIconHelper_UpdateTransparency(partyGraphics->monIconHelper, &partyGraphics->monIcons[i], mask);
            }
        }
    }
}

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
