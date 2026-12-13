/* BoxCursorGraphics_StartMove: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pc_boxes/cursor_graphics.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "inlines.h"
#include "nitro/fx/fx.h"
#include "sprite.h"
#include "sys_task_manager.h"

void BoxCursorGraphics_GetTargetPosition(s32 *targetX, s32 *targetY, u8 *cursorLocation, BoxCursorGraphics *bcGraphics);
void BoxCursorGraphics_CheckWraparound(const BoxCursorGraphics *bcGraphics, BOOL *wrapX, BOOL *wrapY);
void BoxCursorGraphics_MoveTask(SysTask *param0, void *param1);

#define CURSOR_WRAP_RIGHT_X  272
#define CURSOR_WRAP_LEFT_X   70
#define CURSOR_WRAP_BOTTOM_Y 208
#define CURSOR_WRAP_TOP_Y    -24

#define CURSOR_MOVE_WRAP_STEPS   12
#define CURSOR_MOVE_NORMAL_STEPS 6

void BoxCursorGraphics_StartMove(BoxCursorGraphics *bcGraphics)
{
    BOOL wrapX, wrapY;
    s32 newX, newY;
    s32 deltaX, deltaY;
    s32 numSteps;

    BoxCursorGraphics_GetTargetPosition(&(bcGraphics->targetX), &(bcGraphics->targetY), &(bcGraphics->newCursorLocation), bcGraphics);
    BoxCursorGraphics_CheckWraparound(bcGraphics, &wrapX, &wrapY);

    if (bcGraphics->newCursorLocation != CURSOR_IN_BOX) {
        Sprite_SetDrawFlag(bcGraphics->shadowSprite, FALSE);
    }

    bcGraphics->animX = bcGraphics->posX << FX32_SHIFT;
    bcGraphics->animY = bcGraphics->posY << FX32_SHIFT;

    newX = bcGraphics->targetX << FX32_SHIFT;
    newY = bcGraphics->targetY << FX32_SHIFT;

    if (wrapX == 0) {
        deltaX = newX - bcGraphics->animX;
    } else {
        if (newX > bcGraphics->animX) {
            deltaX = -((CURSOR_WRAP_RIGHT_X - bcGraphics->targetX) + (bcGraphics->posX - CURSOR_WRAP_LEFT_X));
        } else {
            deltaX = (CURSOR_WRAP_RIGHT_X - bcGraphics->posX) + (bcGraphics->targetX - CURSOR_WRAP_LEFT_X);
        }

        deltaX <<= FX32_SHIFT;
    }

    if (wrapY == 0) {
        deltaY = newY - bcGraphics->animY;
    } else {
        if (newY > bcGraphics->animY) {
            deltaY = -((CURSOR_WRAP_BOTTOM_Y - bcGraphics->targetY) + (bcGraphics->posY - CURSOR_WRAP_TOP_Y));
        } else {
            deltaY = (CURSOR_WRAP_BOTTOM_Y - bcGraphics->posY) + (bcGraphics->targetY - CURSOR_WRAP_TOP_Y);
        }

        deltaY <<= FX32_SHIFT;
    }

    if (wrapX || wrapY) {
        numSteps = CURSOR_MOVE_WRAP_STEPS;
    } else {
        numSteps = CURSOR_MOVE_NORMAL_STEPS;
    }

    bcGraphics->stepX = deltaX / numSteps;
    bcGraphics->stepY = deltaY / numSteps;
    bcGraphics->moveStepsRemaining = numSteps;

    BoxGraphics_StartVBlankTask(BoxCursorGraphics_MoveTask, bcGraphics, 0);
}
