#include "applications/pc_boxes/cursor_graphics.h"

#include <nitro.h>
#include <string.h>

#include "constants/items.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"
#include "applications/pc_boxes/item_icon_graphics.h"
#include "applications/pc_boxes/party_graphics.h"
#include "applications/pc_boxes/view.h"

#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "pc_boxes.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#define CURSOR_WRAP_RIGHT_X  272
#define CURSOR_WRAP_LEFT_X   70
#define CURSOR_WRAP_BOTTOM_Y 208
#define CURSOR_WRAP_TOP_Y    -24

#define CURSOR_MOVE_WRAP_STEPS   12
#define CURSOR_MOVE_NORMAL_STEPS 6

typedef struct SpriteArcMove {
    Sprite *sprite;
    u16 ticksRemaining;
    u16 midpointTick;
    u32 priority;
    fx32 currentY;
    fx32 destY;
    fx32 startX;
    fx32 angle;
    fx32 stepY;
    fx32 angleStep;
    fx32 arcAmplitude;
    BoxCursorGraphics *bcGraphics;
} SpriteArcMove;

void BoxCursorGraphics_ShowHeldMonIcon(BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_CheckWraparound(const BoxCursorGraphics *bcGraphics, BOOL *wrapX, BOOL *wrapY);
void BoxCursorGraphics_MoveTask(SysTask *param0, void *param1);
void BoxCursorGraphics_PickUpAnimationTask(SysTask *param0, void *param1);
void BoxCursorGraphics_PlaceDownAnimationTask(SysTask *param0, void *param1);
void SpriteArcMove_Start(BoxCursorGraphics *bcGraphics, Sprite *sprite, fx32 destY, s32 direction, u32 priority);
BOOL BoxCursorGraphics_IsAnimationDone(BoxCursorGraphics *param0);
void BoxCursorGraphics_ClearAnimatingFlag(void *param0);
void SpriteArcMove_Task(SysTask *param0, void *param1);
void BoxCursorGraphics_ButtonPressAnimationTask(SysTask *param0, void *param1);
void BoxCursorGraphics_ReturnToRestAnimationTask(SysTask *param0, void *param1);
void BoxCursorGraphics_TakeItemAnimationTask(SysTask *param0, void *param1);
void BoxCursorGraphics_GiveItemAnimationTask(SysTask *param0, void *param1);
void BoxCursorGraphics_SwitchItemAnimationTask(SysTask *param0, void *param1);
void BoxCursorGraphics_GetTargetPosition(s32 *targetX, s32 *targetY, u8 *cursorLocation, BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_SetPosition(BoxCursorGraphics *param0, VecFx32 *param1);
void BoxCursorGraphics_LoadHeldMonIcons(BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_FinishPickUpMonIcons(BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_RestorePlacedMonIcons(BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_FinishShiftMonIcons(BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_ClearHeldMonIconFlag(BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_ClearHeldMonIcons(BoxCursorGraphics *bcGraphics);
Sprite *BoxCursorGraphics_GetSpriteUnderCursor(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_Init(BoxCursorGraphics *bcGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, SpriteList *spriteList);

void BoxCursorGraphics_Load(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ShowHeldMonIcon(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_Free(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_CheckWraparound(const BoxCursorGraphics *bcGraphics, BOOL *wrapX, BOOL *wrapY);

void BoxCursorGraphics_StartMove(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsMoveDone(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_MoveTask(SysTask *task, void *param);

enum PickUpAnimationPhase {
    PICK_UP_ANIM_DIP_DOWN = 0,
    PICK_UP_ANIM_LIFT_UP
};

void BoxCursorGraphics_StartPickUpAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsPickUpAnimationDone(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_PickUpAnimationTask(SysTask *task, void *param);

enum PlaceDownAnimationPhase {
    PLACE_DOWN_ANIM_DIP_DOWN = 0,
    PLACE_DOWN_ANIM_LIFT_UP
};

void BoxCursorGraphics_StartPlaceDownAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsPlaceDownAnimationDone(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_PlaceDownAnimationTask(SysTask *task, void *param);

void BoxCursorGraphics_StartShiftAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsShiftAnimationDone(BoxCursorGraphics *bcGraphics);

void SpriteArcMove_Start(BoxCursorGraphics *bcGraphics, Sprite *sprite, fx32 destY, s32 direction, u32 priority);

BOOL BoxCursorGraphics_IsAnimationDone(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ClearAnimatingFlag(void *param);

void SpriteArcMove_Task(SysTask *task, void *param);

enum ButtonPressAnimationPhase {
    BUTTON_PRESS_ANIM_WAIT = 0,
    BUTTON_PRESS_ANIM_SETTLE
};

void BoxCursorGraphics_StartButtonPressAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsAnimationDone2(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ButtonPressAnimationTask(SysTask *task, void *param);

void BoxCursorGraphics_StartReturnToRestAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsReturnToRestAnimationDone(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ReturnToRestAnimationTask(SysTask *task, void *param);

void BoxCursorGraphics_OnMonStoredFromCursor(BoxCursorGraphics *bcGraphics);

enum ReleaseAnimationPhase {
    RELEASE_ANIM_WAIT_FOR_SHRINK = 0,
    RELEASE_ANIM_CHECK_CAN_RELEASE,
    RELEASE_ANIM_WAIT_FOR_RETURN
};

void BoxCursorGraphics_StartReleaseAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsReleaseAnimationDone(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_RaisePriority(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_RestorePriority(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_UpdateMarkingsIcon(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_UpdateHeldMonTransparency(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_UpdateHeldItemIcon(BoxCursorGraphics *bcGraphics, u32 item);

void BoxCursorGraphics_UpdateFastModePalette(BoxCursorGraphics *bcGraphics)
{
    if (BoxApp_IsCursorFastMode(bcGraphics->boxApp)) {
        Sprite_SetExplicitPalette(bcGraphics->cursorSprite, 1);
    } else {
        Sprite_SetExplicitPalette(bcGraphics->cursorSprite, 0);
    }
}

void BoxGraphics_OpenMultiSelectCursor(BoxCursorGraphics *bcGraphics)
{
    Sprite_SetAnim(bcGraphics->cursorSprite, 1);
}

void BoxCursorGraphics_GetPosition(BoxCursorGraphics *bcGraphics, VecFx32 *pos)
{
    *pos = *(Sprite_GetPosition(bcGraphics->cursorSprite));
}

enum TakeItemAnimationPhase {
    TAKE_ITEM_ANIM_START = 0,
    TAKE_ITEM_ANIM_WAIT_FOR_ICON
};

void BoxCursorGraphics_StartTakeItemAnimation(BoxCursorGraphics *bcGraphics)
{
    bcGraphics->animPhase = TAKE_ITEM_ANIM_START;

    if (SysTask_Start(BoxCursorGraphics_TakeItemAnimationTask, bcGraphics, 0)) {
        bcGraphics->isHoldingItem = 1;
        bcGraphics->isAnimating = TRUE;
    }
}

BOOL BoxCursorGraphics_IsAnimationDone3(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->isAnimating == FALSE;
}

void BoxCursorGraphics_TakeItemAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = param;

    switch (bcGraphics->animPhase) {
    case TAKE_ITEM_ANIM_START:
        Sprite_SetAnim(bcGraphics->cursorSprite, 1);
        BoxItemIconGraphics_StartTakeItem(bcGraphics->itemIconGraphics);
        bcGraphics->animPhase++;
        break;
    case TAKE_ITEM_ANIM_WAIT_FOR_ICON:
        if (BoxItemIconGraphics_IsTakeItemDone(bcGraphics->itemIconGraphics)) {
            Sprite_SetAnim(bcGraphics->cursorSprite, 2);
            bcGraphics->isAnimating = FALSE;
            SysTask_Done(task);
        }
    }
}

enum GiveItemAnimationPhase {
    GIVE_ITEM_ANIM_START = 0,
    GIVE_ITEM_ANIM_WAIT_FOR_ICON
};

void BoxCursorGraphics_StartGiveItemAnimation(BoxCursorGraphics *bcGraphics)
{
    bcGraphics->animPhase = GIVE_ITEM_ANIM_START;

    if (SysTask_Start(BoxCursorGraphics_GiveItemAnimationTask, bcGraphics, 0)) {
        bcGraphics->isHoldingItem = 0;
        bcGraphics->isAnimating = TRUE;
    }
}

BOOL BoxCursorGraphics_IsAnimationDone4(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->isAnimating == FALSE;
}

void BoxCursorGraphics_GiveItemAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = param;

    switch (bcGraphics->animPhase) {
    case GIVE_ITEM_ANIM_START:
        Sprite_SetAnim(bcGraphics->cursorSprite, 1);
        BoxItemIconGraphics_StartGiveItem(bcGraphics->itemIconGraphics);
        bcGraphics->animPhase++;
        break;
    case GIVE_ITEM_ANIM_WAIT_FOR_ICON:
        if (BoxItemIconGraphics_IsTakeItemDone2(bcGraphics->itemIconGraphics)) {
            Sprite_SetAnim(bcGraphics->cursorSprite, 0);
            bcGraphics->isAnimating = FALSE;
            SysTask_Done(task);
        }
    }
}

enum SwitchItemAnimationPhase {
    SWITCH_ITEM_ANIM_START = 0,
    SWITCH_ITEM_ANIM_WAIT_FOR_ICON
};

void BoxCursorGraphics_StartSwitchItemAnimation(BoxCursorGraphics *bcGraphics)
{
    bcGraphics->animPhase = SWITCH_ITEM_ANIM_START;

    if (SysTask_Start(BoxCursorGraphics_SwitchItemAnimationTask, bcGraphics, 0)) {
        bcGraphics->isAnimating = TRUE;
    }
}

BOOL BoxCursorGraphics_IsAnimationDone5(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->isAnimating == FALSE;
}

void BoxCursorGraphics_SwitchItemAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = param;

    switch (bcGraphics->animPhase) {
    case SWITCH_ITEM_ANIM_START:
        Sprite_SetAnim(bcGraphics->cursorSprite, 1);
        BoxItemIconGraphics_StartSwapItems(bcGraphics->itemIconGraphics);
        bcGraphics->animPhase++;
        break;
    case SWITCH_ITEM_ANIM_WAIT_FOR_ICON:
        if (BoxItemIconGraphics_IsTakeItemDone3(bcGraphics->itemIconGraphics)) {
            Sprite_SetAnim(bcGraphics->cursorSprite, 2);
            bcGraphics->isAnimating = FALSE;
            SysTask_Done(task);
        }
    }
}

void BoxCursorGraphics_ShowReachingPose(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->isHoldingItem) {
        Sprite_SetAnim(bcGraphics->cursorSprite, 1);
    }
}

void BoxCursorGraphics_ClearHeldItem(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->isHoldingItem) {
        Sprite_SetAnim(bcGraphics->cursorSprite, 0);
        bcGraphics->isHoldingItem = 0;
    }
}

void BoxCursorGraphics_GetTargetPosition(s32 *targetX, s32 *targetY, u8 *cursorLocation, BoxCursorGraphics *bcGraphics)
{
    const BoxApplication *boxApp = bcGraphics->boxApp;

    *cursorLocation = BoxApp_GetCursorLocation(boxApp);

    switch (*cursorLocation) {
    case CURSOR_IN_BOX:
        *targetX = BOX_GRID_LEFT + BoxGraphics_GetCompareModeXOffset(bcGraphics->boxGraphics) + BoxApp_GetCursorBoxCol(boxApp) * BOX_GRID_CELL_SIZE + 0;
        *targetY = BOX_GRID_TOP + BoxApp_GetCursorBoxRow(boxApp) * BOX_GRID_CELL_SIZE + -16;
        break;
    case CURSOR_IN_PARTY:
        u32 partyIndex = BoxApp_GetCursorPartyPosition(boxApp);

        BoxPartyGraphics_GetCursorSlotPosition(BoxGraphics_GetPartyGraphics(bcGraphics->boxGraphics), partyIndex, targetX, targetY);
        (*targetX) += 0;
        (*targetY) += -16;
        break;
    case CURSOR_ON_BOX_HEADER:
        *targetX = 168 + BoxGraphics_GetCompareModeXOffset(bcGraphics->boxGraphics);
        *targetY = 8;
        break;
    case CURSOR_ON_PARTY_BUTTON:
        *targetX = 159 + BoxGraphics_GetCompareModeXOffset(bcGraphics->boxGraphics);
        *targetY = 160;
        break;
    case CURSOR_ON_CLOSE_BUTTON:
        *targetX = 235 + BoxGraphics_GetCompareModeXOffset(bcGraphics->boxGraphics);
        *targetY = 160;
        break;
    }
}

void BoxCursorGraphics_SetPosition(BoxCursorGraphics *bcGraphics, VecFx32 *newPos)
{
    Sprite_SetPosition(bcGraphics->cursorSprite, newPos);

    if (bcGraphics->hasHeldMonIcon) {
        VecFx32 iconPos;

        iconPos.z = 0;

        for (int i = 0; i < bcGraphics->heldIconCount; i++) {
            iconPos.x = newPos->x + bcGraphics->heldIconOffsets[i].x;
            iconPos.y = newPos->y - bcGraphics->heldIconOffsets[i].y;
            Sprite_SetPosition(bcGraphics->monIcon[i].sprite, &iconPos);
        }
    }

    if (bcGraphics->isHoldingItem) {
        BoxItemIconGraphics_SetHeldIconPosition(bcGraphics->itemIconGraphics, newPos);
    }

    if (bcGraphics->shadowFollowsCursor) {
        VecFx32 offsetPos = *newPos;

        offsetPos.y += CURSOR_SHADOW_OFFSET_Y << FX32_SHIFT;
        Sprite_SetPosition(bcGraphics->shadowSprite, &offsetPos);
    }
}

void BoxCursorGraphics_LoadHeldMonIcons(BoxCursorGraphics *bcGraphics)
{
    if (BoxApp_GetCursorLocation(bcGraphics->boxApp) == CURSOR_IN_BOX) {
        if (BoxApp_IsMultiSelectSingleSelect(bcGraphics->boxApp)) {
            u32 posInBox = BoxApp_GetCursorBoxPosition(bcGraphics->boxApp);
            BoxView_PickUpIcon(bcGraphics->box, posInBox, CURSOR_ICON_TILE_BASE, bcGraphics->monIcon);
            bcGraphics->heldIconCount = 1;
            bcGraphics->heldIconOffsets[0].x = CURSOR_HELD_ICON_OFFSET_X * FX32_ONE;
            bcGraphics->heldIconOffsets[0].y = CURSOR_HELD_ICON_OFFSET_Y * FX32_ONE;
        } else {
            u32 iconCount, selCol, selRow, leftCol, rightCol, topRow, bottomRow, col, row;

            BoxApp_GetMultiSelectBoundingBox(bcGraphics->boxApp, &leftCol, &rightCol, &topRow, &bottomRow);

            col = BoxApp_GetCursorBoxCol(bcGraphics->boxApp);
            row = BoxApp_GetCursorBoxRow(bcGraphics->boxApp);
            iconCount = 0;

            for (selRow = topRow; selRow <= bottomRow; selRow++) {
                for (selCol = leftCol; selCol <= rightCol; selCol++) {
                    BoxView_PickUpIcon(bcGraphics->box, selRow * MAX_PC_COLS + selCol, CURSOR_MULTI_ICON_TILE_BASE + iconCount * MON_ICON_TILE_COUNT, &bcGraphics->monIcon[iconCount]);

                    if (bcGraphics->monIcon[iconCount].sprite != NULL) {
                        bcGraphics->heldIconOffsets[iconCount].x = (CURSOR_HELD_ICON_OFFSET_X + (selCol - col) * BOX_GRID_CELL_SIZE) * FX32_ONE;
                        bcGraphics->heldIconOffsets[iconCount].y = (CURSOR_HELD_ICON_OFFSET_Y - (selRow - row) * BOX_GRID_CELL_SIZE) * FX32_ONE;
                        iconCount++;
                    }
                }
            }

            bcGraphics->heldIconCount = iconCount;
        }
    } else {
        u32 partyIndex = BoxApp_GetCursorPartyPosition(bcGraphics->boxApp);

        BoxPartyGraphics_PickUpIcon(bcGraphics->party, partyIndex, CURSOR_ICON_TILE_BASE, bcGraphics->monIcon);

        bcGraphics->heldIconCount = 1;
        bcGraphics->heldIconOffsets[0].x = CURSOR_HELD_ICON_OFFSET_X * FX32_ONE;
        bcGraphics->heldIconOffsets[0].y = CURSOR_HELD_ICON_OFFSET_Y * FX32_ONE;
    }
}

void BoxCursorGraphics_FinishPickUpMonIcons(BoxCursorGraphics *bcGraphics)
{
    for (int i = 0; i < bcGraphics->heldIconCount; i++) {
        BoxGraphics_SetSpritePriority(bcGraphics->monIcon[i].sprite, 2);
    }

    bcGraphics->hasHeldMonIcon = TRUE;
}

void BoxCursorGraphics_RestorePlacedMonIcons(BoxCursorGraphics *bcGraphics)
{
    if (BoxApp_GetCursorLocation(bcGraphics->boxApp) == CURSOR_IN_BOX) {
        if (BoxApp_IsMultiSelectSingleSelect(bcGraphics->boxApp)) {
            u32 posInBox = BoxApp_GetCursorBoxPosition(bcGraphics->boxApp);
            BoxView_PlaceDownIcon(bcGraphics->box, posInBox, bcGraphics->monIcon);
        } else {
            int i, topLeftPos, destPos;

            topLeftPos = BoxApp_GetMultiSelectTopLeftPos(bcGraphics->boxApp);

            for (i = 0; i < bcGraphics->heldIconCount; i++) {
                destPos = topLeftPos + BoxApp_GetRelativeMonPosInMultiSelection(bcGraphics->boxApp, i);
                BoxView_PlaceDownIcon(bcGraphics->box, destPos, &bcGraphics->monIcon[i]);
            }
        }
    } else {
        u32 partyIndex = BoxApp_GetCursorPartyPosition(bcGraphics->boxApp);
        BoxPartyGraphics_PlaceDownIcon(bcGraphics->party, partyIndex, bcGraphics->monIcon);
    }
}

void BoxCursorGraphics_FinishShiftMonIcons(BoxCursorGraphics *bcGraphics)
{
    if (BoxApp_GetCursorLocation(bcGraphics->boxApp) == CURSOR_IN_BOX) {
        u32 posInBox = BoxApp_GetCursorBoxPosition(bcGraphics->boxApp);
        MonIcon *slotIcon = BoxView_GetIcon(bcGraphics->box, posInBox);

        MonIconHelper_MoveIconTiles(bcGraphics->monIconHelper, bcGraphics->monIcon, CURSOR_MULTI_ICON_TILE_BASE);
        MonIconHelper_MoveIconTiles(bcGraphics->monIconHelper, slotIcon, CURSOR_MULTI_ICON_TILE_BASE + MON_ICON_TILE_COUNT);

        OS_WaitVBlankIntr();

        BoxView_PickUpIcon(bcGraphics->box, posInBox, CURSOR_ICON_TILE_BASE, &bcGraphics->monIcon[1]);
        BoxView_PlaceDownIcon(bcGraphics->box, posInBox, bcGraphics->monIcon);
        MonIcon_Copy(&(bcGraphics->monIcon[1]), &(bcGraphics->monIcon[0]), 1);
    } else {
        u32 partyPosition = BoxApp_GetCursorPartyPosition(bcGraphics->boxApp);
        MonIcon *slotIcon = BoxPartyGraphics_GetIcon(bcGraphics->party, partyPosition);

        MonIconHelper_MoveIconTiles(bcGraphics->monIconHelper, bcGraphics->monIcon, CURSOR_MULTI_ICON_TILE_BASE);
        MonIconHelper_MoveIconTiles(bcGraphics->monIconHelper, slotIcon, CURSOR_MULTI_ICON_TILE_BASE + MON_ICON_TILE_COUNT);

        OS_WaitVBlankIntr();

        BoxPartyGraphics_PickUpIcon(bcGraphics->party, partyPosition, CURSOR_ICON_TILE_BASE, &bcGraphics->monIcon[1]);
        BoxPartyGraphics_PlaceDownIconAtSlot(bcGraphics->party, partyPosition, bcGraphics->monIcon);
        MonIcon_Copy(&(bcGraphics->monIcon[1]), &(bcGraphics->monIcon[0]), 1);
    }
}

void BoxCursorGraphics_ClearHeldMonIconFlag(BoxCursorGraphics *bcGraphics)
{
    bcGraphics->hasHeldMonIcon = FALSE;
}

void BoxCursorGraphics_ClearHeldMonIcons(BoxCursorGraphics *bcGraphics)
{
    MonIconHelper_DeleteIcons(bcGraphics->monIconHelper, bcGraphics->monIcon, 1);
    bcGraphics->hasHeldMonIcon = FALSE;
    bcGraphics->heldIconCount = 0;
}

Sprite *BoxCursorGraphics_GetSpriteUnderCursor(BoxCursorGraphics *bcGraphics)
{
    MonIcon *monIcon;
    u32 cursorPosition;

    if (BoxApp_GetCursorLocation(bcGraphics->boxApp) == CURSOR_IN_BOX) {
        cursorPosition = BoxApp_GetCursorBoxPosition(bcGraphics->boxApp);
        monIcon = BoxView_GetIcon(bcGraphics->box, cursorPosition);
        return monIcon->sprite;
    } else {
        cursorPosition = BoxApp_GetCursorPartyPosition(bcGraphics->boxApp);
        monIcon = BoxPartyGraphics_GetIcon(bcGraphics->party, cursorPosition);
        return monIcon->sprite;
    }
}
