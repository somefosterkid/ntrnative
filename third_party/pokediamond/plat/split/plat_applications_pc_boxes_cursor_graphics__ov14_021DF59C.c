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

BOOL BoxCursorGraphics_IsMoveDone(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->moveStepsRemaining == 0;
}

void BoxCursorGraphics_MoveTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = (BoxCursorGraphics *)param;
    VecFx32 pos;

    pos.z = 0;

    if (bcGraphics->moveStepsRemaining) {
        bcGraphics->animX += bcGraphics->stepX;

        if ((bcGraphics->stepX > 0) && (bcGraphics->animX > (CURSOR_WRAP_RIGHT_X << FX32_SHIFT))) {
            bcGraphics->animX = (CURSOR_WRAP_LEFT_X << FX32_SHIFT) + ((CURSOR_WRAP_RIGHT_X << FX32_SHIFT) - bcGraphics->animX);
        }

        if ((bcGraphics->stepX < 0) && (bcGraphics->animX < (CURSOR_WRAP_LEFT_X << FX32_SHIFT))) {
            bcGraphics->animX = (CURSOR_WRAP_RIGHT_X << FX32_SHIFT) - ((CURSOR_WRAP_LEFT_X << FX32_SHIFT) - bcGraphics->animX);
        }

        bcGraphics->animY += bcGraphics->stepY;

        if ((bcGraphics->stepY > 0) && (bcGraphics->animY > (CURSOR_WRAP_BOTTOM_Y << FX32_SHIFT))) {
            bcGraphics->animY = (CURSOR_WRAP_TOP_Y << FX32_SHIFT) + ((CURSOR_WRAP_BOTTOM_Y << FX32_SHIFT) - bcGraphics->animY);
        }

        if ((bcGraphics->stepY < 0) && (bcGraphics->animY < (CURSOR_WRAP_TOP_Y << FX32_SHIFT))) {
            bcGraphics->animY = (CURSOR_WRAP_BOTTOM_Y << FX32_SHIFT) - ((CURSOR_WRAP_TOP_Y << FX32_SHIFT) - bcGraphics->animY);
        }

        pos.x = bcGraphics->animX;
        pos.y = bcGraphics->animY;
        pos.z = 0;

        BoxCursorGraphics_SetPosition(bcGraphics, &pos);

        bcGraphics->moveStepsRemaining--;
        return;
    }

    pos.x = bcGraphics->targetX << FX32_SHIFT;
    pos.y = bcGraphics->targetY << FX32_SHIFT;
    pos.z = 0;

    BoxCursorGraphics_SetPosition(bcGraphics, &pos);

    bcGraphics->posX = bcGraphics->targetX;
    bcGraphics->posY = bcGraphics->targetY;
    bcGraphics->cursorLocation = bcGraphics->newCursorLocation;
    bcGraphics->boxCol = BoxApp_GetCursorBoxCol(bcGraphics->boxApp);
    bcGraphics->boxRow = BoxApp_GetCursorBoxRow(bcGraphics->boxApp);
    bcGraphics->partyPosition = BoxApp_GetCursorPartyPosition(bcGraphics->boxApp);

    if (bcGraphics->newCursorLocation == CURSOR_IN_BOX) {
        Sprite_SetDrawFlag(bcGraphics->shadowSprite, TRUE);
    }

    if (bcGraphics->newCursorLocation != CURSOR_ON_BOX_HEADER) {
        Sprite_SetAnim(bcGraphics->leftArrowSprite, 6);
        Sprite_SetAnim(bcGraphics->rightArrowSprite, 7);
    } else {
        Sprite_SetAnim(bcGraphics->leftArrowSprite, 8);
        Sprite_SetAnim(bcGraphics->rightArrowSprite, 9);
    }

    SysTask_Done(task);
}

enum PickUpAnimationPhase {
    PICK_UP_ANIM_DIP_DOWN = 0,
    PICK_UP_ANIM_LIFT_UP
};

void BoxCursorGraphics_StartPickUpAnimation(BoxCursorGraphics *bcGraphics)
{
    Sprite_SetAnim(bcGraphics->cursorSprite, 1);

    bcGraphics->stepY = (12 << FX32_SHIFT) / 6;
    bcGraphics->targetY = (bcGraphics->posY + 12);
    bcGraphics->moveStepsRemaining = 6;
    bcGraphics->animPhase = PICK_UP_ANIM_DIP_DOWN;

    BoxCursorGraphics_LoadHeldMonIcons(bcGraphics);
    BoxGraphics_StartVBlankTask(BoxCursorGraphics_PickUpAnimationTask, bcGraphics, 0);
}

BOOL BoxCursorGraphics_IsPickUpAnimationDone(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->animPhase == 255;
}

void BoxCursorGraphics_PickUpAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = (BoxCursorGraphics *)param;
    VecFx32 pos = *(Sprite_GetPosition(bcGraphics->cursorSprite));

    switch (bcGraphics->animPhase) {
    case PICK_UP_ANIM_DIP_DOWN:
        bcGraphics->shadowFollowsCursor = 0;

        if (bcGraphics->moveStepsRemaining) {
            pos.y += bcGraphics->stepY;
            BoxCursorGraphics_SetPosition(bcGraphics, &pos);
            bcGraphics->moveStepsRemaining--;
            break;
        }

        pos.y = bcGraphics->targetY << FX32_SHIFT;

        BoxCursorGraphics_SetPosition(bcGraphics, &pos);
        Sprite_SetAnim(bcGraphics->cursorSprite, 2);
        BoxCursorGraphics_FinishPickUpMonIcons(bcGraphics);

        bcGraphics->moveStepsRemaining = 6;
        bcGraphics->animPhase++;
    case PICK_UP_ANIM_LIFT_UP:
        if (bcGraphics->moveStepsRemaining) {
            pos.y -= bcGraphics->stepY;
            BoxCursorGraphics_SetPosition(bcGraphics, &pos);
            bcGraphics->moveStepsRemaining--;
            break;
        }

        pos.y = bcGraphics->posY << FX32_SHIFT;
        BoxCursorGraphics_SetPosition(bcGraphics, &pos);
        bcGraphics->animPhase = 255;
        bcGraphics->shadowFollowsCursor = 1;
        SysTask_Done(task);
    }
}

enum PlaceDownAnimationPhase {
    PLACE_DOWN_ANIM_DIP_DOWN = 0,
    PLACE_DOWN_ANIM_LIFT_UP
};

void BoxCursorGraphics_StartPlaceDownAnimation(BoxCursorGraphics *bcGraphics)
{
    bcGraphics->stepY = (12 << FX32_SHIFT) / 6;
    bcGraphics->targetY = (bcGraphics->posY + 12);
    bcGraphics->moveStepsRemaining = 6;
    bcGraphics->animPhase = PLACE_DOWN_ANIM_DIP_DOWN;

    BoxGraphics_StartVBlankTask(BoxCursorGraphics_PlaceDownAnimationTask, bcGraphics, 0);
}

BOOL BoxCursorGraphics_IsPlaceDownAnimationDone(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->animPhase == 255) {
        BoxCursorGraphics_RestorePlacedMonIcons(bcGraphics);
        MonIconHelper_InitIcons(bcGraphics->monIconHelper, bcGraphics->monIcon, bcGraphics->heldIconCount);
        bcGraphics->heldIconCount = 0;
        return TRUE;
    }

    return FALSE;
}

void BoxCursorGraphics_PlaceDownAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = (BoxCursorGraphics *)param;
    VecFx32 pos = *(Sprite_GetPosition(bcGraphics->cursorSprite));

    switch (bcGraphics->animPhase) {
    case PLACE_DOWN_ANIM_DIP_DOWN:
        bcGraphics->shadowFollowsCursor = 0;

        if (bcGraphics->moveStepsRemaining) {
            pos.y += bcGraphics->stepY;
            BoxCursorGraphics_SetPosition(bcGraphics, &pos);
            bcGraphics->moveStepsRemaining--;
            break;
        }

        pos.y = bcGraphics->targetY << FX32_SHIFT;

        BoxCursorGraphics_SetPosition(bcGraphics, &pos);
        Sprite_SetAnim(bcGraphics->cursorSprite, 1);
        BoxCursorGraphics_ClearHeldMonIconFlag(bcGraphics);

        bcGraphics->moveStepsRemaining = 6;
        bcGraphics->animPhase++;
    case PLACE_DOWN_ANIM_LIFT_UP:
        if (bcGraphics->moveStepsRemaining) {
            pos.y -= bcGraphics->stepY;
            BoxCursorGraphics_SetPosition(bcGraphics, &pos);
            bcGraphics->moveStepsRemaining--;
            break;
        }

        pos.y = bcGraphics->posY << FX32_SHIFT;

        BoxCursorGraphics_SetPosition(bcGraphics, &pos);
        Sprite_SetAnim(bcGraphics->cursorSprite, 0);

        bcGraphics->animPhase = 255;
        bcGraphics->shadowFollowsCursor = 1;

        SysTask_Done(task);
    }
}

void BoxCursorGraphics_StartShiftAnimation(BoxCursorGraphics *bcGraphics)
{
    VecFx32 pos;
    Sprite *sprite;

    Sprite_SetAnim(bcGraphics->cursorSprite, 1);

    bcGraphics->isAnimating = FALSE;

    sprite = BoxCursorGraphics_GetSpriteUnderCursor(bcGraphics);
    pos = *(Sprite_GetPosition(sprite));
    SpriteArcMove_Start(bcGraphics, bcGraphics->monIcon->sprite, pos.y, 1, Sprite_GetPriority(sprite));

    pos = *(Sprite_GetPosition(bcGraphics->monIcon->sprite));
    SpriteArcMove_Start(bcGraphics, sprite, pos.y, -1, Sprite_GetPriority(bcGraphics->monIcon->sprite));

    bcGraphics->animPhase = 0;
}

BOOL BoxCursorGraphics_IsShiftAnimationDone(BoxCursorGraphics *bcGraphics)
{
    if (BoxCursorGraphics_IsAnimationDone(bcGraphics)) {
        Sprite_SetAnim(bcGraphics->cursorSprite, 2);
        BoxCursorGraphics_FinishShiftMonIcons(bcGraphics);
        return TRUE;
    }

    return FALSE;
}

void SpriteArcMove_Start(BoxCursorGraphics *bcGraphics, Sprite *sprite, fx32 destY, s32 direction, u32 priority)
{
    SpriteArcMove *saMove = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(SpriteArcMove));

    if (saMove) {
        VecFx32 pos;

        pos = *Sprite_GetPosition(sprite);

        saMove->sprite = sprite;
        saMove->ticksRemaining = 12;
        saMove->midpointTick = 12 / 2;
        saMove->priority = priority;
        saMove->currentY = pos.y;
        saMove->startX = pos.x;
        saMove->destY = destY;
        saMove->angle = 0;
        saMove->arcAmplitude = direction * 12;
        saMove->stepY = (saMove->destY - saMove->currentY) / 12;
        saMove->angleStep = (180 << FX32_SHIFT) / 12;
        saMove->bcGraphics = bcGraphics;

        if (BoxGraphics_StartVBlankTask(SpriteArcMove_Task, saMove, 0)) {
            bcGraphics->isAnimating = TRUE;
            return;
        } else {
            Heap_Free(saMove);
        }
    }
}

BOOL BoxCursorGraphics_IsAnimationDone(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->isAnimating == FALSE;
}

void BoxCursorGraphics_ClearAnimatingFlag(void *param)
{
    BoxCursorGraphics *bcGraphics = param;
    bcGraphics->isAnimating = FALSE;
}

void SpriteArcMove_Task(SysTask *task, void *param)
{
    SpriteArcMove *saMove = (SpriteArcMove *)param;
    VecFx32 pos;

    pos = *Sprite_GetPosition(saMove->sprite);

    if (saMove->ticksRemaining) {
        fx32 delta;

        saMove->ticksRemaining--;

        if (saMove->ticksRemaining == saMove->midpointTick) {
            BoxGraphics_SetSpritePriority(saMove->sprite, saMove->priority);
        }

        saMove->currentY += saMove->stepY;
        pos.y = saMove->currentY;
        saMove->angle += saMove->angleStep;
        delta = saMove->arcAmplitude * CalcSineDegrees(saMove->angle >> FX32_SHIFT);
        pos.x = saMove->startX + delta;

        Sprite_SetPosition(saMove->sprite, &pos);
    } else {
        pos.x = saMove->startX;
        pos.y = saMove->destY;

        Sprite_SetPosition(saMove->sprite, &pos);
        BoxGraphics_DeferFree(param, BoxCursorGraphics_ClearAnimatingFlag, saMove->bcGraphics);
        SysTask_Done(task);
    }
}

enum ButtonPressAnimationPhase {
    BUTTON_PRESS_ANIM_WAIT = 0,
    BUTTON_PRESS_ANIM_SETTLE
};

void BoxCursorGraphics_StartButtonPressAnimation(BoxCursorGraphics *bcGraphics)
{
    VecFx32 pos;

    if ((bcGraphics->hasHeldMonIcon == FALSE) && (bcGraphics->isHoldingItem == FALSE)) {
        Sprite_SetAnim(bcGraphics->cursorSprite, 3);
    }

    pos = *Sprite_GetPosition(bcGraphics->cursorSprite);
    pos.y += (-2 * FX32_ONE);

    BoxCursorGraphics_SetPosition(bcGraphics, &pos);

    bcGraphics->animPhase = BUTTON_PRESS_ANIM_WAIT;
    bcGraphics->moveStepsRemaining = 0;

    if (BoxGraphics_StartVBlankTask(BoxCursorGraphics_ButtonPressAnimationTask, bcGraphics, 0)) {
        bcGraphics->isAnimating = TRUE;
    }
}

BOOL BoxCursorGraphics_IsAnimationDone2(BoxCursorGraphics *bcGraphics)
{
    return bcGraphics->isAnimating == FALSE;
}

void BoxCursorGraphics_ButtonPressAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = (BoxCursorGraphics *)param;

    switch (bcGraphics->animPhase) {
    case BUTTON_PRESS_ANIM_WAIT:
        if (++(bcGraphics->moveStepsRemaining) >= 4) {
            VecFx32 pos = *Sprite_GetPosition(bcGraphics->cursorSprite);

            bcGraphics->targetY = (pos.y >> FX32_SHIFT) + 6;
            bcGraphics->stepY = (6 * FX32_ONE) / 2;
            bcGraphics->moveStepsRemaining = 2;

            if ((bcGraphics->hasHeldMonIcon == FALSE) && (bcGraphics->isHoldingItem == FALSE)) {
                Sprite_SetAnim(bcGraphics->cursorSprite, 4);
            }

            bcGraphics->animPhase++;
        }
        break;
    case BUTTON_PRESS_ANIM_SETTLE:
        VecFx32 pos = *Sprite_GetPosition(bcGraphics->cursorSprite);

        if (bcGraphics->moveStepsRemaining) {
            pos.y += bcGraphics->stepY;
            BoxCursorGraphics_SetPosition(bcGraphics, &pos);
            bcGraphics->moveStepsRemaining--;
        } else {
            pos.y = bcGraphics->targetY << FX32_SHIFT;
            BoxCursorGraphics_SetPosition(bcGraphics, &pos);
            bcGraphics->isAnimating = FALSE;
            SysTask_Done(task);
        }
        break;
    }
}

void BoxCursorGraphics_StartReturnToRestAnimation(BoxCursorGraphics *bcGraphics)
{
    VecFx32 pos = *Sprite_GetPosition(bcGraphics->cursorSprite);

    bcGraphics->targetY = (pos.y >> FX32_SHIFT) + -4;
    bcGraphics->stepY = (-4 * FX32_ONE) / 4;
    bcGraphics->moveStepsRemaining = 4;
    bcGraphics->animPhase = 0;

    if (BoxGraphics_StartVBlankTask(BoxCursorGraphics_ReturnToRestAnimationTask, bcGraphics, 0)) {
        bcGraphics->isAnimating = TRUE;
    }
}

BOOL BoxCursorGraphics_IsReturnToRestAnimationDone(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->isAnimating == FALSE) {
        if ((bcGraphics->hasHeldMonIcon == FALSE) && (bcGraphics->isHoldingItem == FALSE)) {
            if (Sprite_GetActiveAnim(bcGraphics->cursorSprite) != 0) {
                Sprite_SetAnim(bcGraphics->cursorSprite, 0);
            }
        }

        return TRUE;
    }

    return FALSE;
}

void BoxCursorGraphics_ReturnToRestAnimationTask(SysTask *task, void *param)
{
    BoxCursorGraphics *bcGraphics = (BoxCursorGraphics *)param;
    VecFx32 pos = *Sprite_GetPosition(bcGraphics->cursorSprite);

    if (bcGraphics->moveStepsRemaining) {
        pos.y += bcGraphics->stepY;
        BoxCursorGraphics_SetPosition(bcGraphics, &pos);
        bcGraphics->moveStepsRemaining--;
    } else {
        pos.y = bcGraphics->targetY << FX32_SHIFT;
        BoxCursorGraphics_SetPosition(bcGraphics, &pos);
        bcGraphics->isAnimating = FALSE;
        SysTask_Done(task);
    }
}

void BoxCursorGraphics_OnMonStoredFromCursor(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->boxApp->depositBoxID == BoxApp_GetCurrentBox(bcGraphics->boxApp)) {
        BoxView_CreateMissingIcons(bcGraphics->box);
    }

    BoxCursorGraphics_ClearHeldMonIcons(bcGraphics);
    Sprite_SetAnim(bcGraphics->cursorSprite, 0);
}

enum ReleaseAnimationPhase {
    RELEASE_ANIM_WAIT_FOR_SHRINK = 0,
    RELEASE_ANIM_CHECK_CAN_RELEASE,
    RELEASE_ANIM_WAIT_FOR_RETURN
};

void BoxCursorGraphics_StartReleaseAnimation(BoxCursorGraphics *bcGraphics)
{
    Sprite_SetAnim(bcGraphics->cursorSprite, 1);
    MonIconHelper_SetIconAnim(bcGraphics->monIconHelper, bcGraphics->monIcon, MON_ICON_ANIM_RELEASE);

    bcGraphics->animPhase = RELEASE_ANIM_WAIT_FOR_SHRINK;
}

BOOL BoxCursorGraphics_IsReleaseAnimationDone(BoxCursorGraphics *bcGraphics)
{
    const BoxApplicationManager *baManagers = BoxGraphics_GetBoxAppMan(bcGraphics->boxGraphics);

    switch (bcGraphics->animPhase) {
    case RELEASE_ANIM_WAIT_FOR_SHRINK:
        if (MonIconHelper_IsIconAnimDone(bcGraphics->monIconHelper, bcGraphics->monIcon)) {
            bcGraphics->animPhase++;
        }
        break;
    case RELEASE_ANIM_CHECK_CAN_RELEASE:
        if (BoxAppMan_HasCheckedCanReleaseMon(baManagers)) {
            if (BoxAppMan_CanReleaseMon(baManagers)) {
                Sprite_SetAnim(bcGraphics->cursorSprite, 0);
                BoxCursorGraphics_ClearHeldMonIcons(bcGraphics);
                return TRUE;
            } else {
                MonIconHelper_SetIconAnim(bcGraphics->monIconHelper, bcGraphics->monIcon, MON_ICON_ANIM_RELEASE_REJECTED);
                bcGraphics->animPhase++;
            }
        }
        break;
    case RELEASE_ANIM_WAIT_FOR_RETURN:
        if (MonIconHelper_IsIconAnimDone(bcGraphics->monIconHelper, bcGraphics->monIcon)) {
            Sprite_SetAnim(bcGraphics->cursorSprite, 2);
            return TRUE;
        }

        break;
    }

    return FALSE;
}

void BoxCursorGraphics_RaisePriority(BoxCursorGraphics *bcGraphics)
{
    Sprite_SetExplicitPriority(bcGraphics->cursorSprite, 1);

    if (bcGraphics->hasHeldMonIcon) {
        Sprite_SetExplicitPriority(bcGraphics->monIcon->sprite, 1);
    }

    if (bcGraphics->isHoldingItem) {
        BoxItemIconGraphics_SetHeldIconBgPriority(bcGraphics->itemIconGraphics, ITEM_ICON_PARTY_BG_PRIORITY);
    }
}

void BoxCursorGraphics_RestorePriority(BoxCursorGraphics *bcGraphics)
{
    Sprite_SetExplicitPriority(bcGraphics->cursorSprite, 2);

    if (bcGraphics->hasHeldMonIcon) {
        Sprite_SetExplicitPriority(bcGraphics->monIcon->sprite, 2);
    }

    if (bcGraphics->isHoldingItem) {
        BoxItemIconGraphics_SetHeldIconBgPriority(bcGraphics->itemIconGraphics, ITEM_ICON_BOX_BG_PRIORITY);
    }
}

void BoxCursorGraphics_UpdateMarkingsIcon(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->hasHeldMonIcon) {
        u32 markings = BoxApp_GetPreviewedMonMarkings(bcGraphics->boxApp);
        MonIconHelper_SetMarkings(bcGraphics->monIconHelper, bcGraphics->monIcon, markings);
    }
}

void BoxCursorGraphics_UpdateHeldMonTransparency(BoxCursorGraphics *bcGraphics)
{
    u32 mask = BoxApp_GetMonSpriteTransparencyMask(bcGraphics->boxApp);

    if (bcGraphics->monIcon->sprite != NULL) {
        MonIconHelper_UpdateTransparency(bcGraphics->monIconHelper, bcGraphics->monIcon, mask);
    }
}

void BoxCursorGraphics_UpdateHeldItemIcon(BoxCursorGraphics *bcGraphics, u32 item);

void BoxCursorGraphics_UpdateFastModePalette(BoxCursorGraphics *bcGraphics);

void BoxGraphics_OpenMultiSelectCursor(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_GetPosition(BoxCursorGraphics *bcGraphics, VecFx32 *pos);

enum TakeItemAnimationPhase {
    TAKE_ITEM_ANIM_START = 0,
    TAKE_ITEM_ANIM_WAIT_FOR_ICON
};

void BoxCursorGraphics_StartTakeItemAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsAnimationDone3(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_TakeItemAnimationTask(SysTask *task, void *param);

enum GiveItemAnimationPhase {
    GIVE_ITEM_ANIM_START = 0,
    GIVE_ITEM_ANIM_WAIT_FOR_ICON
};

void BoxCursorGraphics_StartGiveItemAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsAnimationDone4(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_GiveItemAnimationTask(SysTask *task, void *param);

enum SwitchItemAnimationPhase {
    SWITCH_ITEM_ANIM_START = 0,
    SWITCH_ITEM_ANIM_WAIT_FOR_ICON
};

void BoxCursorGraphics_StartSwitchItemAnimation(BoxCursorGraphics *bcGraphics);

BOOL BoxCursorGraphics_IsAnimationDone5(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_SwitchItemAnimationTask(SysTask *task, void *param);

void BoxCursorGraphics_ShowReachingPose(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ClearHeldItem(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_GetTargetPosition(s32 *targetX, s32 *targetY, u8 *cursorLocation, BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_SetPosition(BoxCursorGraphics *bcGraphics, VecFx32 *newPos);

void BoxCursorGraphics_LoadHeldMonIcons(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_FinishPickUpMonIcons(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_RestorePlacedMonIcons(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_FinishShiftMonIcons(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ClearHeldMonIconFlag(BoxCursorGraphics *bcGraphics);

void BoxCursorGraphics_ClearHeldMonIcons(BoxCursorGraphics *bcGraphics);

Sprite *BoxCursorGraphics_GetSpriteUnderCursor(BoxCursorGraphics *bcGraphics);
