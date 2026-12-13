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

SysTask *BoxDialGraphics_StartAnimTask(BoxDialGraphics *dialGraphics, SysTaskFunc taskFunc, void *taskData)
{
    dialGraphics->animTask = BoxGraphics_StartVBlankTask(taskFunc, taskData, 0);
    return dialGraphics->animTask;
}

void BoxDialGraphics_FinishAnimTask(BoxDialGraphics *dialGraphics)
{
    SysTask_Done(dialGraphics->animTask);
    dialGraphics->animTask = NULL;
}

BOOL BoxDialGraphics_IsAnimTaskDone(BoxDialGraphics *dialGraphics)
{
    return dialGraphics->animTask == NULL;
}

void BoxDialGraphics_SwitchDial(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        u32 selectedDialID = dialGraphics->boxApp->dialHelper.selectedDial;

        if (dialGraphics->shownDial != selectedDialID) {
            SysTaskFunc taskFunc;
            DialSwitchAnim *switchAnim = &dialGraphics->switchAnim;

            switchAnim->dialGraphics = dialGraphics;
            switchAnim->tabSprite = NULL;
            switchAnim->state = 0;

            switch (selectedDialID) {
            case DIALS_NONE:
                switchAnim->slideFramesLeft = DIAL_SLIDE_FRAMES;
                taskFunc = DialSwitchAnim_CloseTask;
                BoxDialGraphics_DeleteThumbnailSprites(dialGraphics);
                BoxDialGraphics_DeleteMarkingButtonSprites(dialGraphics);
                BoxDialGraphics_HideBoxNames(dialGraphics);
                break;
            case DIALS_BOX_JUMP:
                switchAnim->slideFramesLeft = DIAL_SLIDE_FRAMES;

                if (dialGraphics->shownDial == 0) {
                    taskFunc = DialSwitchAnim_OpenTask;
                } else {
                    taskFunc = DialSwitchAnim_SwitchTask;
                    switchAnim->slideFramesLeft += DIAL_SLIDE_FRAMES;
                }

                BoxDialGraphics_DeleteMarkingButtonSprites(dialGraphics);
                switchAnim->tabSprite = dialGraphics->boxJumpTabSprite;
                break;
            case DIALS_MARKINGS:
                switchAnim->slideFramesLeft = DIAL_SLIDE_FRAMES;

                if (dialGraphics->shownDial == 0) {
                    taskFunc = DialSwitchAnim_OpenTask;
                } else {
                    taskFunc = DialSwitchAnim_SwitchTask;
                    switchAnim->slideFramesLeft += DIAL_SLIDE_FRAMES;
                }

                switchAnim->tabSprite = dialGraphics->markingsTabSprite;
                BoxDialGraphics_DeleteThumbnailSprites(dialGraphics);
                BoxDialGraphics_HideBoxNames(dialGraphics);
                break;
            default:
                Heap_Free(switchAnim);
                return;
            }

            dialGraphics->shownDial = selectedDialID;
            switchAnim->bgXOffset = (Bg_GetXOffset(dialGraphics->bgConfig, 5) * FX32_ONE);
            switchAnim->bgXStep = (sDialPanelXOffsets[selectedDialID] - switchAnim->bgXOffset) / switchAnim->slideFramesLeft;
            switchAnim->targetBgXOffset = sDialPanelXOffsets[selectedDialID] >> FX32_SHIFT;

            if (switchAnim->tabSprite != NULL) {
                Sprite_SetAnim(switchAnim->tabSprite, 1);
            }

            BoxDialGraphics_StartAnimTask(dialGraphics, taskFunc, switchAnim);
        }
    }
}

BOOL BoxDialGraphics_IsSwitchDone(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        return BoxDialGraphics_IsAnimTaskDone(dialGraphics);
    } else {
        return TRUE;
    }
}

void DialSwitchAnim_OpenTask(SysTask *task, void *param)
{
    DialSwitchAnim *switchAnim = (DialSwitchAnim *)param;
    BoxDialGraphics *dialGraphics = switchAnim->dialGraphics;

    switch (switchAnim->state) {
    case DIAL_OPEN_STATE_WAIT_TAB:
        if (Sprite_IsAnimated(switchAnim->tabSprite) == 0) {
            switchAnim->state++;
        }
        break;
    case DIAL_OPEN_STATE_SLIDE:
        if (switchAnim->slideFramesLeft) {
            switchAnim->bgXOffset += switchAnim->bgXStep;
            Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_1, 0, (switchAnim->bgXOffset >> FX32_SHIFT));
            switchAnim->slideFramesLeft--;
        } else {
            Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_1, 0, switchAnim->targetBgXOffset);
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            switchAnim->state++;
        }
        break;
    case DIAL_OPEN_STATE_SET_CONTENT:
        Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_2, 0, sDialContentXOffsets[dialGraphics->shownDial]);
        switchAnim->fadeStep = 0;
        switchAnim->state++;
        break;
    case DIAL_OPEN_STATE_FADE_IN:
        G2S_ChangeBlendAlpha(dialGraphics->fadeBlendA[switchAnim->fadeStep], dialGraphics->fadeBlendB[switchAnim->fadeStep]);

        if (++switchAnim->fadeStep >= DIAL_FADE_STEPS) {
            Sprite_SetAnim(switchAnim->tabSprite, 0);
            BoxDialGraphics_FinishAnimTask(dialGraphics);
        }
        break;
    }
}

void DialSwitchAnim_SwitchTask(SysTask *task, void *param)
{
    DialSwitchAnim *switchAnim = (DialSwitchAnim *)param;
    BoxDialGraphics *dialGraphics = switchAnim->dialGraphics;

    switch (switchAnim->state) {
    case DIAL_SWITCH_STATE_WAIT_TAB:
        if (Sprite_IsAnimated(switchAnim->tabSprite) == 0) {
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 16, 0);
            switchAnim->fadeStep = DIAL_FADE_STEPS - 1;
            switchAnim->state++;
        }
        break;
    case DIAL_SWITCH_STATE_FADE_OUT:
        switchAnim->fadeStep--;
        G2S_ChangeBlendAlpha(dialGraphics->fadeBlendA[switchAnim->fadeStep], dialGraphics->fadeBlendB[switchAnim->fadeStep]);

        if (switchAnim->fadeStep == 0) {
            Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_2, 0, sDialContentXOffsets[dialGraphics->shownDial]);
            switchAnim->state++;
        }
        break;
    case DIAL_SWITCH_STATE_SLIDE:
        if (switchAnim->slideFramesLeft) {
            switchAnim->bgXOffset += switchAnim->bgXStep;
            Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_1, 0, (switchAnim->bgXOffset >> FX32_SHIFT));
            switchAnim->slideFramesLeft--;
        } else {
            Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_1, 0, switchAnim->targetBgXOffset);
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            switchAnim->state++;
        }
        break;
    case DIAL_SWITCH_STATE_SET_CONTENT:
        Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_2, 0, sDialContentXOffsets[dialGraphics->shownDial]);
        switchAnim->fadeStep = 0;
        switchAnim->state++;
        break;
    case DIAL_SWITCH_STATE_FADE_IN:
        G2S_ChangeBlendAlpha(dialGraphics->fadeBlendA[switchAnim->fadeStep], dialGraphics->fadeBlendB[switchAnim->fadeStep]);

        if (++switchAnim->fadeStep >= DIAL_FADE_STEPS) {
            Sprite_SetAnim(switchAnim->tabSprite, 0);
            BoxDialGraphics_FinishAnimTask(dialGraphics);
        }
        break;
    }
}

void DialSwitchAnim_CloseTask(SysTask *unused, void *param);

void BoxDialGraphics_PopulateDial(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsPopulateDone(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_RotateDial(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_UpdateThumbnailRotation(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_UpdateMarkingButtonRotation(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsRotateDone(BoxDialGraphics *dialGraphics);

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

void BoxDialGraphics_UpdateMarkingButtons(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_HideBoxNames(BoxDialGraphics *unused);

void BoxDialGraphics_ShowBoxNames(BoxDialGraphics *unused);

void BoxDialGraphics_DrawBoxNames(BoxDialGraphics *dialGraphics);
