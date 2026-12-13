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

void BoxCursorGraphics_ShowHeldMonIcon(BoxCursorGraphics *bcGraphics)
{
    VecFx32 cursorPos;
    s32 iconX, iconY;

    cursorPos = *Sprite_GetPosition(bcGraphics->cursorSprite);
    iconX = (cursorPos.x >> FX32_SHIFT) - CURSOR_HELD_ICON_OFFSET_X;
    iconY = (cursorPos.y >> FX32_SHIFT) - CURSOR_HELD_ICON_OFFSET_Y;

    MonIconHelper_InitIcons(bcGraphics->monIconHelper, bcGraphics->monIcon, 1);
    MonIconHelper_CreateIcon(bcGraphics->monIconHelper, BoxApp_GetPreviewedBoxMon(bcGraphics->boxApp), iconX, iconY, Sprite_GetExplicitPriority(bcGraphics->cursorSprite), 2, CURSOR_ICON_TILE_BASE, bcGraphics->monIcon);

    bcGraphics->heldIconOffsets[0].x = CURSOR_HELD_ICON_OFFSET_X * FX32_ONE;
    bcGraphics->heldIconOffsets[0].y = CURSOR_HELD_ICON_OFFSET_Y * FX32_ONE;
    bcGraphics->heldIconCount = 1;
    bcGraphics->hasHeldMonIcon = TRUE;
}

void BoxCursorGraphics_Free(BoxCursorGraphics *bcGraphics)
{
    if (bcGraphics->cellBankBuffer) {
        Heap_Free(bcGraphics->cellBankBuffer);
        bcGraphics->cellBankBuffer = NULL;
    }

    if (bcGraphics->animBankBuffer) {
        Heap_Free(bcGraphics->animBankBuffer);
        bcGraphics->animBankBuffer = NULL;
    }

    if (bcGraphics->cursorSprite != NULL) {
        Sprite_Delete(bcGraphics->cursorSprite);
        bcGraphics->cursorSprite = NULL;
    }

    if (bcGraphics->shadowSprite != NULL) {
        Sprite_Delete(bcGraphics->shadowSprite);
        bcGraphics->shadowSprite = NULL;
    }

    if (bcGraphics->leftArrowSprite != NULL) {
        Sprite_Delete(bcGraphics->leftArrowSprite);
        bcGraphics->leftArrowSprite = NULL;
    }

    if (bcGraphics->rightArrowSprite != NULL) {
        Sprite_Delete(bcGraphics->rightArrowSprite);
        bcGraphics->rightArrowSprite = NULL;
    }
}

void BoxCursorGraphics_CheckWraparound(const BoxCursorGraphics *bcGraphics, BOOL *wrapX, BOOL *wrapY)
{
    *wrapX = *wrapY = FALSE;

    switch (bcGraphics->cursorLocation) {
    case CURSOR_IN_BOX:
        if (bcGraphics->newCursorLocation == CURSOR_IN_BOX) {
            u32 col = BoxApp_GetCursorBoxCol(bcGraphics->boxApp);

            if ((bcGraphics->boxCol == 0) && (col == MAX_PC_COLS - 1) || (bcGraphics->boxCol == MAX_PC_COLS - 1) && (col == 0)) {
                *wrapX = TRUE;
            }
        }
        break;
    case CURSOR_ON_BOX_HEADER:
        if ((bcGraphics->newCursorLocation == CURSOR_ON_CLOSE_BUTTON) || (bcGraphics->newCursorLocation == CURSOR_ON_PARTY_BUTTON)) {
            *wrapY = TRUE;
        }
        break;
    case CURSOR_ON_CLOSE_BUTTON:
    case CURSOR_ON_PARTY_BUTTON:
        if (bcGraphics->newCursorLocation == CURSOR_ON_BOX_HEADER) {
            *wrapY = TRUE;
        }
        break;
    }
}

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
