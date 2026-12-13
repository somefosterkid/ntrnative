#include "names/plat_applications_pc_boxes_cursor_graphics__ov14_021DF324.h"
#include "error_handling.h"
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


/* D/P ov14_021DF07C: Platinum BoxCursorGraphics_Init; D/P loads by NARC id (18 = graphic/box), no open NARC handle */
BOOL ov14_021DF07C(BoxCursorGraphics *bcGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, SpriteList *spriteList)
{
    bcGraphics->boxGraphics = boxGraphics;
    bcGraphics->boxApp = boxApp;
    bcGraphics->spriteList = spriteList;
    bcGraphics->box = BoxGraphics_GetBoxView(boxGraphics);
    bcGraphics->party = BoxGraphics_GetPartyGraphics(boxGraphics);
    bcGraphics->monIconHelper = BoxGraphics_GetMonIconHelper(boxGraphics);
    bcGraphics->cursorLocation = BoxApp_GetCursorLocation(boxApp);
    bcGraphics->boxCol = BoxApp_GetCursorBoxCol(boxApp);
    bcGraphics->boxRow = BoxApp_GetCursorBoxRow(boxApp);
    bcGraphics->partyPosition = BoxApp_GetCursorPartyPosition(boxApp);
    bcGraphics->cursorSprite = NULL;
    bcGraphics->shadowSprite = NULL;
    bcGraphics->leftArrowSprite = NULL;
    bcGraphics->rightArrowSprite = NULL;
    bcGraphics->heldIconCount = 0;
    bcGraphics->shadowFollowsCursor = 1;
    bcGraphics->cellBankBuffer = Graphics_GetCellBank(18, 13, TRUE, &bcGraphics->cellBank, HEAP_ID_BOX_GRAPHICS);
    bcGraphics->animBankBuffer = Graphics_GetAnimBank(18, 14, TRUE, &bcGraphics->animBank, HEAP_ID_BOX_GRAPHICS);

    if (bcGraphics->cellBankBuffer == NULL || bcGraphics->animBankBuffer == NULL) {
        return FALSE;
    }

    return TRUE;
}

/* D/P ov14_021DF144: Platinum BoxCursorGraphics_Load; D/P loads by NARC id (18 = graphic/box), no open NARC handle */
void ov14_021DF144(BoxCursorGraphics *bcGraphics)
{
    SpriteResourcesHeader srHeader;
    u32 cursorLocation, pcMode;
    int leftX, rightX;

    NNS_G2dInitImageProxy(&(bcGraphics->imageProxy));

    Graphics_LoadImageMapping(18, 12, TRUE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, HEAP_ID_BOX_GRAPHICS, &bcGraphics->imageProxy);
    SpriteResourcesHeader_InitFromProxies(&srHeader, &(bcGraphics->imageProxy), BoxGraphics_GetImagePaletteProxy(bcGraphics->boxGraphics), bcGraphics->cellBank, bcGraphics->animBank, ((bcGraphics->cursorLocation == CURSOR_IN_PARTY) ? 1 : 2));
    BoxCursorGraphics_GetTargetPosition(&bcGraphics->posX, &bcGraphics->posY, &bcGraphics->cursorLocation, bcGraphics);

    bcGraphics->cursorSprite = BoxGraphics_CreateSprite(bcGraphics->spriteList, &srHeader, bcGraphics->posX, bcGraphics->posY, 1, NNS_G2D_VRAM_TYPE_2DMAIN);
    bcGraphics->shadowSprite = BoxGraphics_CreateSprite(bcGraphics->spriteList, &srHeader, bcGraphics->posX, bcGraphics->posY + CURSOR_SHADOW_OFFSET_Y, 42, NNS_G2D_VRAM_TYPE_2DMAIN);

    cursorLocation = BoxApp_GetCursorLocation(bcGraphics->boxApp);
    pcMode = BoxApp_GetBoxMode(bcGraphics->boxApp);

    if (pcMode != PC_MODE_COMPARE) {
        leftX = CURSOR_LEFT_ARROW_X;
        rightX = CURSOR_RIGHT_ARROW_X;
    } else {
        leftX = CURSOR_LEFT_ARROW_X + BOX_GRAPHICS_COMPARE_MODE_X_OFFSET;
        rightX = CURSOR_RIGHT_ARROW_X + BOX_GRAPHICS_COMPARE_MODE_X_OFFSET;
    }

    srHeader.priority = 2;
    bcGraphics->leftArrowSprite = BoxGraphics_CreateSprite(bcGraphics->spriteList, &srHeader, leftX, CURSOR_ARROW_Y, 43, NNS_G2D_VRAM_TYPE_2DMAIN);
    bcGraphics->rightArrowSprite = BoxGraphics_CreateSprite(bcGraphics->spriteList, &srHeader, rightX, CURSOR_ARROW_Y, 43, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetAnim(bcGraphics->shadowSprite, 5);
    Sprite_SetExplicitPriority(bcGraphics->shadowSprite, 2);

    cursorLocation = BoxApp_GetCursorLocation(bcGraphics->boxApp);

    if (cursorLocation != CURSOR_ON_BOX_HEADER) {
        Sprite_SetAnim(bcGraphics->leftArrowSprite, 6);
        Sprite_SetAnim(bcGraphics->rightArrowSprite, 7);
    } else {
        Sprite_SetAnim(bcGraphics->leftArrowSprite, 8);
        Sprite_SetAnim(bcGraphics->rightArrowSprite, 9);
    }

    if (cursorLocation != CURSOR_IN_BOX) {
        Sprite_SetDrawFlag(bcGraphics->shadowSprite, FALSE);
    }

    if (pcMode != PC_MODE_MOVE_ITEMS) {
        if (BoxApp_GetPreviewMonSource(bcGraphics->boxApp) == PREVIEW_MON_UNDER_CURSOR) {
            Sprite_SetAnim(bcGraphics->cursorSprite, 0);
            MonIconHelper_InitIcons(bcGraphics->monIconHelper, bcGraphics->monIcon, MAX_MONS_PER_BOX);
            bcGraphics->hasHeldMonIcon = FALSE;
        } else {
            Sprite_SetAnim(bcGraphics->cursorSprite, 2);
            BoxCursorGraphics_ShowHeldMonIcon(bcGraphics);
            bcGraphics->hasHeldMonIcon = TRUE;
        }

        bcGraphics->isHoldingItem = 0;
    } else {
        if (BoxApp_GetCursorItem(bcGraphics->boxApp) == ITEM_NONE) {
            Sprite_SetAnim(bcGraphics->cursorSprite, 0);
            bcGraphics->isHoldingItem = 0;
        } else {
            Sprite_SetAnim(bcGraphics->cursorSprite, 2);
            bcGraphics->isHoldingItem = 1;
        }

        MonIconHelper_InitIcons(bcGraphics->monIconHelper, bcGraphics->monIcon, MAX_MONS_PER_BOX);
        bcGraphics->hasHeldMonIcon = FALSE;
    }

    bcGraphics->itemIconGraphics = BoxGraphics_GetItemIconGraphics(bcGraphics->boxGraphics);

    BoxCursorGraphics_UpdateFastModePalette(bcGraphics);
}
