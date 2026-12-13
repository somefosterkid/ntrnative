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

void DialSpriteMove_Finish(SysTask *task, DialSpriteMove *dialSpriteMove)
{
    DialRotateAnim *dialRotateAnim = dialSpriteMove->rotateAnim;

    GF_ASSERT(dialRotateAnim->activeMoveCount);
    dialRotateAnim->activeMoveCount--;
    SysTask_Done(task);
}

void DialRotateAnim_StartSpriteMove(DialRotateAnim *dialRotateAnim, Sprite *sprite, DialSpriteMove *dialSpriteMove, u32 startRingPos, u32 endRingPos, u32 frames, u32 delay, BOOL isMirrored)
{
    SysTaskFunc taskFunc;

    GF_ASSERT(sprite != NULL);

    if (delay) {
        delay--;
    }

    dialSpriteMove->rotateAnim = dialRotateAnim;
    dialSpriteMove->sprite = sprite;
    dialSpriteMove->framesLeft = frames;
    dialSpriteMove->delayFrames = delay;

    taskFunc = (isMirrored) ? DialSpriteMove_MirroredTask : DialSpriteMove_Task;

    dialSpriteMove->pathPos = sDialRingPathPositions[startRingPos] << FX32_SHIFT;
    dialSpriteMove->targetPathPos = sDialRingPathPositions[endRingPos] << FX32_SHIFT;
    dialSpriteMove->pathStep = (dialSpriteMove->targetPathPos - dialSpriteMove->pathPos) / (s32)frames;
    dialSpriteMove->hasSecondMove = FALSE;

    if (BoxGraphics_StartVBlankTask(taskFunc, dialSpriteMove, 0) != NULL) {
        dialRotateAnim->activeMoveCount++;
    }
}

void DialRotateAnim_QueueSecondMove(DialRotateAnim *unused, DialSpriteMove *dialSpriteMove, u32 delay, u32 startRingPos, u32 endRingPos)
{
    int frames;

    dialSpriteMove->hasSecondMove = TRUE;
    dialSpriteMove->nextDelayFrames = delay;

    if (delay) {
        dialSpriteMove->nextDelayFrames--;
    }

    frames = endRingPos - startRingPos;

    if (frames < 0) {
        frames *= -1;
    }

    frames *= DIAL_FRAMES_PER_STEP;

    dialSpriteMove->nextFramesLeft = frames;
    dialSpriteMove->nextPathPos = sDialRingPathPositions[startRingPos] << FX32_SHIFT;
    dialSpriteMove->nextTargetPathPos = sDialRingPathPositions[endRingPos] << FX32_SHIFT;
    dialSpriteMove->nextPathStep = (dialSpriteMove->nextTargetPathPos - dialSpriteMove->nextPathPos) / (s32)frames;
}

void DialRotateAnim_ThumbnailsAppearTask(SysTask *unused, void *param)
{
    DialRotateAnim *dialRotateAnim = (DialRotateAnim *)param;
    BoxDialGraphics *dialGraphics = dialRotateAnim->dialGraphics;

    switch (dialRotateAnim->state) {
    case THUMBNAILS_APPEAR_STATE_LAUNCH:
        int slot;

        dialRotateAnim->appearedCount++;
        slot = DIAL_VISIBLE_BUTTONS - dialRotateAnim->appearedCount;
        DialRotateAnim_StartSpriteMove(dialRotateAnim, dialGraphics->thumbnailSprites[slot], &dialRotateAnim->spriteMoves[slot], 0, DIAL_LAST_RING_POS - dialRotateAnim->appearedCount, (slot + 1) * DIAL_FRAMES_PER_STEP, 0, FALSE);
        dialRotateAnim->appearDelay = 6 - (1 * 2);

        if (dialRotateAnim->appearedCount >= DIAL_VISIBLE_BUTTONS) {
            dialRotateAnim->state = THUMBNAILS_APPEAR_STATE_WAIT_MOVES;
        } else {
            if (dialRotateAnim->appearDelay) {
                dialRotateAnim->state = THUMBNAILS_APPEAR_STATE_WAIT_DELAY;
            }
        }
        break;
    case THUMBNAILS_APPEAR_STATE_WAIT_DELAY:
        dialRotateAnim->appearDelay -= (1 * 2);

        if (dialRotateAnim->appearDelay == 0) {
            dialRotateAnim->state = THUMBNAILS_APPEAR_STATE_LAUNCH;
        }
        break;
    case THUMBNAILS_APPEAR_STATE_WAIT_MOVES:
        if (dialRotateAnim->activeMoveCount == 0) {
            dialRotateAnim->state++;
            BoxGraphics_DeferFree(dialRotateAnim, DialRotateAnim_Free, dialGraphics);
        }
        break;
    }
}

void DialRotateAnim_Free(void *param)
{
    BoxDialGraphics *dialGraphics = param;
    BoxDialGraphics_FinishAnimTask(dialGraphics);
}

void BoxDialGraphics_StartThumbnailsAppear(BoxDialGraphics *dialGraphics)
{
    DialRotateAnim *dialRotateAnim = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(DialRotateAnim));

    if (dialRotateAnim != NULL) {
        dialRotateAnim->dialGraphics = dialGraphics;
        dialRotateAnim->state = THUMBNAILS_APPEAR_STATE_LAUNCH;
        dialRotateAnim->appearedCount = 0;
        dialRotateAnim->activeMoveCount = 0;

        for (int i = 0; i < 8; i++) {
            dialRotateAnim->unused_1C0[i] = 0;
        }

        if (BoxDialGraphics_StartAnimTask(dialGraphics, DialRotateAnim_ThumbnailsAppearTask, dialRotateAnim) == NULL) {
            Heap_Free(dialRotateAnim);
        }
    }
}

void DialRotateAnim_ThumbnailsRotateTask(SysTask *unused, void *param)
{
    DialRotateAnim *dialRotateAnim = (DialRotateAnim *)param;
    BoxDialGraphics *dialGraphics = dialRotateAnim->dialGraphics;

    switch (dialRotateAnim->state) {
    case DIAL_ROTATE_STATE_START_MOVES:
        int i, count, slot, direction, startPos, endPos;

        if (dialGraphics->boxApp->dialHelper.scrollDelta > 0) {
            slot = dialGraphics->dialRotation + DIAL_VISIBLE_BUTTONS - 1;

            if (slot >= DIAL_THUMBNAIL_COUNT) {
                slot -= DIAL_THUMBNAIL_COUNT;
            }

            direction = -1;
            startPos = DIAL_VISIBLE_BUTTONS;
            endPos = DIAL_LAST_RING_POS;
        } else {
            slot = dialGraphics->dialRotation;
            direction = 1;
            startPos = 1;
            endPos = 0;
        }

        for (i = 0; i < dialGraphics->thumbnailsToUpdate; i++) {
            DialRotateAnim_StartSpriteMove(dialRotateAnim, dialRotateAnim->sprites[slot], &dialRotateAnim->spriteMoves[slot], startPos, endPos, (i + 1) * DIAL_FRAMES_PER_STEP, 0, FALSE);

            startPos += direction;
            slot += direction;

            if (slot >= DIAL_THUMBNAIL_COUNT) {
                slot = 0;
            } else if (slot < 0) {
                slot = DIAL_THUMBNAIL_COUNT - 1;
            }
        }

        count = (DIAL_VISIBLE_BUTTONS - dialGraphics->thumbnailsToUpdate);

        for (i = 0; i < count; i++) {
            endPos = startPos - (direction * dialGraphics->thumbnailsToUpdate);

            DialRotateAnim_StartSpriteMove(dialRotateAnim, dialRotateAnim->sprites[slot], &dialRotateAnim->spriteMoves[slot], startPos, endPos, dialGraphics->thumbnailsToUpdate * DIAL_FRAMES_PER_STEP, 0, FALSE);

            startPos += direction;
            slot += direction;

            if (slot >= DIAL_THUMBNAIL_COUNT) {
                slot = 0;
            } else if (slot < 0) {
                slot = DIAL_THUMBNAIL_COUNT - 1;
            }
        }

        if (dialGraphics->boxApp->dialHelper.scrollDelta > 0) {
            startPos = 0;
            endPos = dialGraphics->thumbnailsToUpdate;
        } else {
            startPos = DIAL_LAST_RING_POS;
            endPos = startPos - dialGraphics->thumbnailsToUpdate;
        }

        count = dialGraphics->thumbnailsToUpdate;

        for (i = 0; i < count; i++) {
            DialRotateAnim_StartSpriteMove(dialRotateAnim, dialRotateAnim->sprites[slot], &dialRotateAnim->spriteMoves[slot], startPos, endPos, (dialGraphics->thumbnailsToUpdate - i) * DIAL_FRAMES_PER_STEP, (i + 1) * DIAL_FRAMES_PER_STEP, FALSE);

            endPos += direction;
            slot += direction;

            if (slot >= DIAL_THUMBNAIL_COUNT) {
                slot -= DIAL_THUMBNAIL_COUNT;
            } else if (slot < 0) {
                slot += DIAL_THUMBNAIL_COUNT;
            }
        }

        dialRotateAnim->state++;
        break;
    case DIAL_ROTATE_STATE_WAIT_MOVES:
        if (dialRotateAnim->activeMoveCount == 0) {
            dialRotateAnim->state++;
            BoxGraphics_DeferFree(dialRotateAnim, DialRotateAnim_Free, dialGraphics);
        }
        break;
    }
}

void BoxDialGraphics_StartThumbnailsRotate(BoxDialGraphics *dialGraphics)
{
    DialRotateAnim *dialRotateAnim = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(DialRotateAnim));

    if (dialRotateAnim != NULL) {
        dialRotateAnim->dialGraphics = dialGraphics;
        dialRotateAnim->sprites = dialGraphics->thumbnailSprites;
        dialRotateAnim->state = DIAL_ROTATE_STATE_START_MOVES;
        dialRotateAnim->appearedCount = 0;
        dialRotateAnim->activeMoveCount = 0;

        for (int i = 0; i < DIAL_THUMBNAIL_COUNT; i++) {
            dialRotateAnim->unused_1C0[i] = 0;
        }

        if (BoxDialGraphics_StartAnimTask(dialGraphics, DialRotateAnim_ThumbnailsRotateTask, dialRotateAnim) == NULL) {
            Heap_Free(dialRotateAnim);
        }
    }
}

void DialRotateAnim_MarkingButtonsAppearTask(SysTask *unused, void *param)
{
    DialRotateAnim *dialRotateAnim = (DialRotateAnim *)param;
    BoxDialGraphics *dialGraphics = dialRotateAnim->dialGraphics;

    switch (dialRotateAnim->state) {
    case DIAL_ROTATE_STATE_START_MOVES:
        int i, slot, endPos;

        endPos = DIAL_VISIBLE_BUTTONS;
        slot = dialGraphics->dialRotation;

        for (i = 0; i < DIAL_VISIBLE_BUTTONS; i++) {
            DialRotateAnim_StartSpriteMove(dialRotateAnim, dialGraphics->markingButtonSprites[slot], &dialRotateAnim->spriteMoves[slot], 0, endPos, DIAL_FRAMES_PER_STEP * endPos, DIAL_FRAMES_PER_STEP * i, TRUE);

            endPos--;

            if (++slot >= PC_MARKINGS_BUTTON_COUNT) {
                slot = 0;
            }
        }

        dialRotateAnim->state++;
        break;
    case DIAL_ROTATE_STATE_WAIT_MOVES:
        if (dialRotateAnim->activeMoveCount == 0) {
            dialRotateAnim->state++;
            BoxGraphics_DeferFree(dialRotateAnim, DialRotateAnim_Free, dialGraphics);
        }
        break;
    }
}

void BoxDialGraphics_StartMarkingButtonsAppear(BoxDialGraphics *dialGraphics)
{
    DialRotateAnim *dialRotateAnim = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(DialRotateAnim));

    if (dialRotateAnim != NULL) {
        dialRotateAnim->dialGraphics = dialGraphics;
        dialRotateAnim->state = DIAL_ROTATE_STATE_START_MOVES;
        dialRotateAnim->appearedCount = 0;
        dialRotateAnim->activeMoveCount = 0;

        for (int i = 0; i < PC_MARKINGS_BUTTON_COUNT; i++) {
            dialRotateAnim->unused_1C0[i] = 0;
        }

        if (BoxDialGraphics_StartAnimTask(dialGraphics, DialRotateAnim_MarkingButtonsAppearTask, dialRotateAnim) == NULL) {
            Heap_Free(dialRotateAnim);
        }
    }
}

void DialRotateAnim_MarkingButtonsRotateTask(SysTask *unused, void *param)
{
    DialRotateAnim *dialRotateAnim = (DialRotateAnim *)param;
    BoxDialGraphics *dialGraphics = dialRotateAnim->dialGraphics;

    switch (dialRotateAnim->state) {
    case DIAL_ROTATE_STATE_START_MOVES:
        int slot, scrollDelta, direction, i, startPos, endPos, queueEnd, steps, delay;

        scrollDelta = BoxApp_GetDialScrollDelta(dialGraphics->boxApp);
        slot = dialGraphics->dialRotation;

        if (scrollDelta < 0) {
            slot += DIAL_VISIBLE_BUTTONS - 1;

            if (slot >= PC_MARKINGS_BUTTON_COUNT) {
                slot -= PC_MARKINGS_BUTTON_COUNT;
            }

            direction = -1;
            steps = -scrollDelta;
            startPos = 1;
            endPos = 0;
        } else {
            direction = 1;
            steps = scrollDelta;
            startPos = DIAL_LAST_RING_POS - 1;
            endPos = DIAL_LAST_RING_POS;
        }

        queueEnd = DIAL_VISIBLE_BUTTONS + steps;

        for (i = 0; i < steps; i++) {
            DialRotateAnim_StartSpriteMove(dialRotateAnim, dialGraphics->markingButtonSprites[slot], &dialRotateAnim->spriteMoves[slot], startPos, endPos, DIAL_FRAMES_PER_STEP * (i + 1), 0, TRUE);

            startPos -= direction;
            slot += direction;

            if (slot < 0) {
                slot += PC_MARKINGS_BUTTON_COUNT;
            } else if (slot >= PC_MARKINGS_BUTTON_COUNT) {
                slot -= PC_MARKINGS_BUTTON_COUNT;
            }
        }

        delay = 0;

        for (; i < PC_MARKINGS_BUTTON_COUNT; i++) {
            endPos -= direction;

            DialRotateAnim_StartSpriteMove(dialRotateAnim, dialGraphics->markingButtonSprites[slot], &dialRotateAnim->spriteMoves[slot], startPos, endPos, DIAL_FRAMES_PER_STEP * steps, delay, TRUE);

            if (startPos != 0 && startPos != DIAL_LAST_RING_POS) {
                startPos -= direction;
            } else {
                delay += DIAL_FRAMES_PER_STEP;
            }

            slot += direction;

            if (slot < 0) {
                slot += PC_MARKINGS_BUTTON_COUNT;
            } else if (slot >= PC_MARKINGS_BUTTON_COUNT) {
                slot -= PC_MARKINGS_BUTTON_COUNT;
            }
        }

        if (scrollDelta < 0) {
            startPos = DIAL_LAST_RING_POS;
            endPos = startPos - (steps - 2);
        } else {
            startPos = 0;
            endPos = startPos + (steps - 2);
        }

        for (; i < queueEnd; i++) {
            DialRotateAnim_QueueSecondMove(dialRotateAnim, &dialRotateAnim->spriteMoves[slot], DIAL_FRAMES_PER_STEP, startPos, endPos);

            endPos -= direction;
            slot += direction;

            if (slot < 0) {
                slot += PC_MARKINGS_BUTTON_COUNT;
            } else if (slot >= PC_MARKINGS_BUTTON_COUNT) {
                slot -= PC_MARKINGS_BUTTON_COUNT;
            }
        }

        dialRotateAnim->state++;
        break;
    case DIAL_ROTATE_STATE_WAIT_MOVES:
        if (dialRotateAnim->activeMoveCount == 0) {
            dialRotateAnim->state++;
            BoxGraphics_DeferFree(dialRotateAnim, DialRotateAnim_Free, dialGraphics);
        }
        break;
    }
}

void BoxDialGraphics_StartMarkingButtonsRotate(BoxDialGraphics *dialGraphics)
{
    DialRotateAnim *dialRotateAnim = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(DialRotateAnim));

    if (dialRotateAnim != NULL) {
        dialRotateAnim->dialGraphics = dialGraphics;
        dialRotateAnim->state = DIAL_ROTATE_STATE_START_MOVES;
        dialRotateAnim->appearedCount = 0;
        dialRotateAnim->activeMoveCount = 0;

        for (int i = 0; i < PC_MARKINGS_BUTTON_COUNT; i++) {
            dialRotateAnim->unused_1C0[i] = 0;
        }

        if (BoxDialGraphics_StartAnimTask(dialGraphics, DialRotateAnim_MarkingButtonsRotateTask, dialRotateAnim) == NULL) {
            Heap_Free(dialRotateAnim);
        }
    }
}

void BoxDialGraphics_UpdateMarkingButtons(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        if (dialGraphics->markingButtonSprites[0] != NULL) {
            u32 mask = BoxApp_GetMonSpriteTransparencyMask(dialGraphics->boxApp);

            for (int i = 0; i < PC_MARKINGS_BUTTON_COUNT; i++) {
                Sprite_SetAnim(dialGraphics->markingButtonSprites[i], GetMarkingButtonAnimID(i, mask));
            }
        }
    }
}

void BoxDialGraphics_HideBoxNames(BoxDialGraphics *unused)
{
    Bg_ToggleLayer(BG_LAYER_SUB_0, FALSE);
}

void BoxDialGraphics_ShowBoxNames(BoxDialGraphics *unused)
{
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_ALL, 14, 2);
    Bg_ToggleLayer(BG_LAYER_SUB_0, TRUE);
}

void BoxDialGraphics_DrawBoxNames(BoxDialGraphics *dialGraphics);
