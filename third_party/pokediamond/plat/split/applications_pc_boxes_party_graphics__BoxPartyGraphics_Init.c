#include "names/plat_applications_pc_boxes_party_graphics__ov14_021E2AC8.h"
#include "error_handling.h"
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

void BoxPartyGraphics_DrawPanel(BoxPartyGraphics *partyGraphics, u32 hiddenRows);

void BoxPartyGraphics_InitShiftPositions(BoxPartyGraphics *partyGraphics, VecFx32 *positions);

void BoxPartyGraphics_MoveIconsY(BoxPartyGraphics *partyGraphics, fx32 dy);

void BoxPartyGraphics_CreateIcons(BoxPartyGraphics *partyGraphics, BOOL visible);

void BoxPartyGraphics_DeleteIcons(BoxPartyGraphics *partyGraphics);


/* D/P BoxPartyGraphics_Init: Platinum BoxPartyGraphics_Init; D/P loads by NARC id (18 = graphic/box), no open NARC handle */
BOOL BoxPartyGraphics_Init(BoxPartyGraphics *partyGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList)
{
    partyGraphics->boxGraphics = boxGraphics;
    partyGraphics->boxApp = boxApp;
    partyGraphics->unusedSpriteList = spriteList;
    partyGraphics->bgConfig = bgConfig;
    partyGraphics->monIconHelper = BoxGraphics_GetMonIconHelper(boxGraphics);
    partyGraphics->boxView = BoxGraphics_GetBoxView(boxGraphics);

    if (BoxApp_GetBoxMode(boxApp) != PC_MODE_COMPARE) {
        partyGraphics->tilemapLeft = PARTY_PANEL_TILEMAP_LEFT;
        partyGraphics->xOffset = 0;
    } else {
        partyGraphics->tilemapLeft = PARTY_PANEL_COMPARE_TILEMAP_LEFT;
        partyGraphics->xOffset = (PARTY_PANEL_COMPARE_TILEMAP_LEFT - PARTY_PANEL_TILEMAP_LEFT) * TILE_WIDTH_PIXELS;
    }

    partyGraphics->hiddenRows = 0;
    partyGraphics->isAnimating = FALSE;

    MonIconHelper_InitIcons(partyGraphics->monIconHelper, partyGraphics->monIcons, MAX_PARTY_SIZE);

    partyGraphics->shiftPositions = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(VecFx32) * MAX_PARTY_SIZE * PARTY_ICON_ANIM_FRAMES);
    partyGraphics->panelScreenBuffer = Graphics_GetScrnData(18, 6, TRUE, &partyGraphics->panelScreenData, HEAP_ID_BOX_GRAPHICS);

    if (partyGraphics->panelScreenBuffer == NULL || partyGraphics->shiftPositions == NULL) {
        return FALSE;
    }

    BoxPartyGraphics_InitShiftPositions(partyGraphics, partyGraphics->shiftPositions);

    return TRUE;
}
