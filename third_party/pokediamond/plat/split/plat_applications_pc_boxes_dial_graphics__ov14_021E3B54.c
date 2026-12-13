#include "applications/pc_boxes/dial_graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/popup_graphics.h"

#include "bg_window.h"
#include "coordinates.h"
#include "enums.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "pc_boxes.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

typedef struct DialRotateAnim DialRotateAnim;

typedef struct DialSpriteMove {
    DialRotateAnim *rotateAnim;
    Sprite *sprite;
    fx32 pathPos;
    fx32 targetPathPos;
    fx32 pathStep;
    u16 framesLeft;
    u16 delayFrames;
    BOOL hasSecondMove;
    fx32 nextPathPos;
    fx32 nextTargetPathPos;
    fx32 nextPathStep;
    u16 nextFramesLeft;
    u16 nextDelayFrames;
} DialSpriteMove;

struct DialRotateAnim {
    BoxDialGraphics *dialGraphics;
    Sprite **sprites;
    DialSpriteMove spriteMoves[10];
    u8 unused_1C0[10];
    u8 appearedCount;
    u8 activeMoveCount;
    u8 state;
    u8 appearDelay;
};

void BoxDialGraphics_InitFadeBlendTables(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_CreateTabSprites(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_LoadSpriteResources(BoxDialGraphics *dialGraphics);
SysTask *BoxDialGraphics_StartAnimTask(BoxDialGraphics *dialGraphics, SysTaskFunc taskFunc, void *taskData);
void BoxDialGraphics_FinishAnimTask(BoxDialGraphics *dialGraphics);
BOOL BoxDialGraphics_IsAnimTaskDone(BoxDialGraphics *dialGraphics);
void DialSwitchAnim_OpenTask(SysTask *task, void *param);
void DialSwitchAnim_SwitchTask(SysTask *task, void *param);
void DialSwitchAnim_CloseTask(SysTask *unused, void *param);
void BoxDialGraphics_UpdateThumbnailRotation(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_UpdateMarkingButtonRotation(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_CreateThumbnailSprites(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_LoadIncomingThumbnails(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_DeleteThumbnailSprites(BoxDialGraphics *dialGraphics);
u32 GetMarkingButtonAnimID(u32 button, u32 mask);
void BoxDialGraphics_CreateMarkingButtonSprites(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_DeleteMarkingButtonSprites(BoxDialGraphics *dialGraphics);
void DialSpriteMove_Task(SysTask *task, void *param);
void DialSpriteMove_MirroredTask(SysTask *task, void *param);
void DialSpriteMove_Finish(SysTask *task, DialSpriteMove *dialSpriteMove);
void DialRotateAnim_StartSpriteMove(DialRotateAnim *dialRotateAnim, Sprite *sprite, DialSpriteMove *dialSpriteMove, u32 startRingPos, u32 endRingPos, u32 frames, u32 delay, BOOL isMirrored);
void DialRotateAnim_QueueSecondMove(DialRotateAnim *unused, DialSpriteMove *dialSpriteMove, u32 delay, u32 startRingPos, u32 endRingPos);
void DialRotateAnim_ThumbnailsAppearTask(SysTask *unused, void *param);
void DialRotateAnim_Free(void *param);
void BoxDialGraphics_StartThumbnailsAppear(BoxDialGraphics *dialGraphics);
void DialRotateAnim_ThumbnailsRotateTask(SysTask *unused, void *param);
void BoxDialGraphics_StartThumbnailsRotate(BoxDialGraphics *dialGraphics);
void DialRotateAnim_MarkingButtonsAppearTask(SysTask *unused, void *param);
void BoxDialGraphics_StartMarkingButtonsAppear(BoxDialGraphics *dialGraphics);
void DialRotateAnim_MarkingButtonsRotateTask(SysTask *unused, void *param);
void BoxDialGraphics_StartMarkingButtonsRotate(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_HideBoxNames(BoxDialGraphics *unused);
void BoxDialGraphics_ShowBoxNames(BoxDialGraphics *unused);
void BoxDialGraphics_DrawBoxNames(BoxDialGraphics *dialGraphics);

extern const fx32 sDialPanelXOffsets[3];

extern const int sDialContentXOffsets[3];

extern const CoordinatesS16 sDialArcPath[144];

extern const u16 sDialRingPathPositions[8];

BOOL BoxDialGraphics_Init(BoxDialGraphics **outDialGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxDialGraphics_InitFadeBlendTables(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_Free(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_LoadGraphics(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_CreateTabSprites(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_LoadSpriteResources(BoxDialGraphics *dialGraphics);

SysTask *BoxDialGraphics_StartAnimTask(BoxDialGraphics *dialGraphics, SysTaskFunc taskFunc, void *taskData);

void BoxDialGraphics_FinishAnimTask(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsAnimTaskDone(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_SwitchDial(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsSwitchDone(BoxDialGraphics *dialGraphics);

void DialSwitchAnim_OpenTask(SysTask *task, void *param);

void DialSwitchAnim_SwitchTask(SysTask *task, void *param);

void DialSwitchAnim_CloseTask(SysTask *unused, void *param);

void BoxDialGraphics_PopulateDial(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        switch (dialGraphics->shownDial) {
        case DIALS_BOX_JUMP:
            BoxDialGraphics_CreateThumbnailSprites(dialGraphics);
            BoxDialGraphics_StartThumbnailsAppear(dialGraphics);
            break;
        case DIALS_MARKINGS:
            BoxDialGraphics_CreateMarkingButtonSprites(dialGraphics);
            BoxDialGraphics_StartMarkingButtonsAppear(dialGraphics);
            break;
        }
    }
}

BOOL BoxDialGraphics_IsPopulateDone(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        if (BoxDialGraphics_IsAnimTaskDone(dialGraphics)) {
            if (dialGraphics->shownDial == DIALS_BOX_JUMP) {
                BoxDialGraphics_DrawBoxNames(dialGraphics);
            }

            return TRUE;
        }

        return FALSE;
    } else {
        return TRUE;
    }
}

void BoxDialGraphics_RotateDial(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        switch (dialGraphics->shownDial) {
        case DIALS_BOX_JUMP:
            BoxDialGraphics_HideBoxNames(dialGraphics);
            BoxDialGraphics_LoadIncomingThumbnails(dialGraphics);
            BoxDialGraphics_StartThumbnailsRotate(dialGraphics);
            break;
        case DIALS_MARKINGS:
            BoxDialGraphics_StartMarkingButtonsRotate(dialGraphics);
            break;
        }
    }
}

void BoxDialGraphics_UpdateThumbnailRotation(BoxDialGraphics *dialGraphics)
{
    int leadingSlot, direction, scrollDelta;

    scrollDelta = BoxApp_GetDialScrollDelta(dialGraphics->boxApp);

    if (scrollDelta > 0) {
        leadingSlot = dialGraphics->dialRotation + (DIAL_VISIBLE_BUTTONS - 1);

        if (leadingSlot >= DIAL_THUMBNAIL_COUNT) {
            leadingSlot -= DIAL_THUMBNAIL_COUNT;
        }

        direction = -1;

        dialGraphics->dialRotation -= scrollDelta;

        if (dialGraphics->dialRotation < 0) {
            dialGraphics->dialRotation += DIAL_THUMBNAIL_COUNT;
        }
    } else {
        leadingSlot = dialGraphics->dialRotation;
        direction = 1;

        dialGraphics->dialRotation -= scrollDelta;

        if (dialGraphics->dialRotation >= DIAL_THUMBNAIL_COUNT) {
            dialGraphics->dialRotation -= DIAL_THUMBNAIL_COUNT;
        }
    }
}

void BoxDialGraphics_UpdateMarkingButtonRotation(BoxDialGraphics *dialGraphics)
{
    int scrollDelta = BoxApp_GetDialScrollDelta(dialGraphics->boxApp);
    dialGraphics->dialRotation += scrollDelta;

    if (dialGraphics->dialRotation < 0) {
        dialGraphics->dialRotation += PC_MARKINGS_BUTTON_COUNT;
    } else if (dialGraphics->dialRotation >= PC_MARKINGS_BUTTON_COUNT) {
        dialGraphics->dialRotation -= PC_MARKINGS_BUTTON_COUNT;
    }
}

BOOL BoxDialGraphics_IsRotateDone(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        if (BoxDialGraphics_IsAnimTaskDone(dialGraphics)) {
            if (dialGraphics->shownDial == DIALS_BOX_JUMP) {
                BoxDialGraphics_DrawBoxNames(dialGraphics);
                BoxDialGraphics_UpdateThumbnailRotation(dialGraphics);
            } else {
                BoxDialGraphics_UpdateMarkingButtonRotation(dialGraphics);
            }

            return TRUE;
        }

        return FALSE;
    } else {
        return TRUE;
    }
}

void BoxDialGraphics_CreateThumbnailSprites(BoxDialGraphics *dialGraphics)
{
    SpriteResourcesHeader srHeader;
    BoxPopupGraphics *popupGraphics;
    NNSG2dImageProxy imageProxy;
    int i, offset;

    popupGraphics = BoxGraphics_GetPopupGraphics(dialGraphics->boxGraphics);
    offset = BoxApp_GetDialOffset(dialGraphics->boxApp) + 3;

    if (offset >= MAX_PC_BOXES) {
        offset -= MAX_PC_BOXES;
    }

    for (i = 0; i < DIAL_THUMBNAIL_COUNT; i++) {
        NNS_G2dInitImageProxy(&imageProxy);
        BoxPopupGraphics_LoadBoxThumbnail(popupGraphics, offset, DIAL_SPRITE_TILE_BASE + i * BOX_THUMBNAIL_TILE_COUNT, NNS_G2D_VRAM_TYPE_2DSUB, &imageProxy);
        SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, &dialGraphics->plttProxy, BoxPopupGraphics_GetThumbnailCellBank(popupGraphics), NULL, 2);

        dialGraphics->thumbnailSprites[i] = BoxGraphics_CreateSprite(dialGraphics->spriteList, &srHeader, 16, 368, 48, NNS_G2D_VRAM_TYPE_2DSUB);

        GF_ASSERT(dialGraphics->thumbnailSprites[i] != NULL);

        offset--;

        if (offset < 0) {
            offset = MAX_PC_BOXES - 1;
        }
    }

    dialGraphics->dialRotation = 0;
}

void BoxDialGraphics_LoadIncomingThumbnails(BoxDialGraphics *dialGraphics)
{
    BoxPopupGraphics *popupGraphics;
    int i, count, boxID, direction, startX, startY, slot;

    popupGraphics = BoxGraphics_GetPopupGraphics(dialGraphics->boxGraphics);
    boxID = BoxApp_GetDialOffset(dialGraphics->boxApp);

    if (dialGraphics->boxApp->dialHelper.scrollDelta > 0) {
        boxID = (boxID - dialGraphics->boxApp->dialHelper.scrollDelta) + (3 + 1);

        if (boxID >= MAX_PC_BOXES) {
            boxID -= MAX_PC_BOXES;
        }

        direction = 1;
        slot = dialGraphics->dialRotation - 1;

        if (slot < 0) {
            slot += DIAL_THUMBNAIL_COUNT;
        }

        count = dialGraphics->boxApp->dialHelper.scrollDelta;
        startX = 16;
        startY = 368;
    } else {
        boxID = (boxID - dialGraphics->boxApp->dialHelper.scrollDelta) - (2 + 1);

        if (boxID < 0) {
            boxID += MAX_PC_BOXES;
        }

        direction = -1;
        slot = dialGraphics->dialRotation + DIAL_VISIBLE_BUTTONS;

        if (slot >= DIAL_THUMBNAIL_COUNT) {
            slot -= DIAL_THUMBNAIL_COUNT;
        }

        count = dialGraphics->boxApp->dialHelper.scrollDelta * -1;
        startX = 106;
        startY = 592;
    }

    dialGraphics->thumbnailsToUpdate = count;

    for (i = 0; i < count; i++) {
        BoxPopupGraphics_LoadBoxThumbnail(popupGraphics, boxID, DIAL_SPRITE_TILE_BASE + slot * BOX_THUMBNAIL_TILE_COUNT, NNS_G2D_VRAM_TYPE_2DSUB, NULL);

        boxID += direction;

        if (boxID < 0) {
            boxID = MAX_PC_BOXES - 1;
        } else if (boxID >= MAX_PC_BOXES) {
            boxID = 0;
        }

        slot -= direction;

        if (slot < 0) {
            slot = DIAL_THUMBNAIL_COUNT - 1;
        } else if (slot >= DIAL_THUMBNAIL_COUNT) {
            slot = 0;
        }
    }
}

void BoxDialGraphics_DeleteThumbnailSprites(BoxDialGraphics *dialGraphics)
{
    for (int i = 0; i < DIAL_THUMBNAIL_COUNT; i++) {
        if (dialGraphics->thumbnailSprites[i] != NULL) {
            Sprite_Delete(dialGraphics->thumbnailSprites[i]);
            dialGraphics->thumbnailSprites[i] = NULL;
        }
    }
}

u32 GetMarkingButtonAnimID(u32 button, u32 mask)
{
    if (button == 0) {
        return (mask == 0) ? 1 : 0;
    }

    if (mask & (1 << (button - 1))) {
        return button * 2 + 1;
    } else {
        return button * 2;
    }
}

void BoxDialGraphics_CreateMarkingButtonSprites(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_DeleteMarkingButtonSprites(BoxDialGraphics *dialGraphics);

void DialSpriteMove_Task(SysTask *task, void *param);

void DialSpriteMove_MirroredTask(SysTask *task, void *param);

void DialSpriteMove_Finish(SysTask *task, DialSpriteMove *dialSpriteMove);

void DialRotateAnim_StartSpriteMove(DialRotateAnim *dialRotateAnim, Sprite *sprite, DialSpriteMove *dialSpriteMove, u32 startRingPos, u32 endRingPos, u32 frames, u32 delay, BOOL isMirrored);

void DialRotateAnim_QueueSecondMove(DialRotateAnim *unused, DialSpriteMove *dialSpriteMove, u32 delay, u32 startRingPos, u32 endRingPos);

void DialRotateAnim_ThumbnailsAppearTask(SysTask *unused, void *param);

void DialRotateAnim_Free(void *param);

void BoxDialGraphics_StartThumbnailsAppear(BoxDialGraphics *dialGraphics);

void DialRotateAnim_ThumbnailsRotateTask(SysTask *unused, void *param);

void BoxDialGraphics_StartThumbnailsRotate(BoxDialGraphics *dialGraphics);

void DialRotateAnim_MarkingButtonsAppearTask(SysTask *unused, void *param);

void BoxDialGraphics_StartMarkingButtonsAppear(BoxDialGraphics *dialGraphics);

void DialRotateAnim_MarkingButtonsRotateTask(SysTask *unused, void *param);

void BoxDialGraphics_StartMarkingButtonsRotate(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_UpdateMarkingButtons(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_HideBoxNames(BoxDialGraphics *unused);

void BoxDialGraphics_ShowBoxNames(BoxDialGraphics *unused);

void BoxDialGraphics_DrawBoxNames(BoxDialGraphics *dialGraphics);
