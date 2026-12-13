#include "applications/pc_boxes/dial.h"

#include <nitro.h>

#include "touch_screen.h"

static void BoxDial_RegisterAction(BoxDial *dial, int (*action)(BoxDial *, BOOL, BOOL));
static int BoxDial_TrySetInitialTouchAction(BoxDial *dial, BOOL touchInBounds, BOOL isNewTouch);
static int BoxDial_WaitForReleaseAction(BoxDial *dial, BOOL touchInBounds, BOOL isNewTouch);
static u16 BoxDial_GetTouchAngle(const BoxDial *dial, u32 x, u32 y);
int BoxDial_CalcScrollAmountFromAngle(const BoxDial *dial, u16 initialAngle, u16 currentAngle);

void BoxDial_Init(BoxDial *dial, int circleX, int circleY, int innerRadius, int outerRadius);

int BoxDial_HandleAction(BoxDial *dial);

void BoxDial_RegisterAction(BoxDial *dial, int (*action)(BoxDial *, BOOL, BOOL));

int BoxDial_TrySetInitialTouchAction(BoxDial *dial, BOOL touchInBounds, BOOL isNewTouch);

int BoxDial_WaitForReleaseAction(BoxDial *dial, BOOL touchInBounds, BOOL isNewTouch);

int BoxDial_CalcScrollAmount(const BoxDial *dial);

u16 BoxDial_GetTouchAngle(const BoxDial *dial, u32 x, u32 y);

int BoxDial_CalcScrollAmountFromAngle(const BoxDial *dial, u16 initialAngle, u16 currentAngle)
{
    static const u16 angleBreakpoints[] = {
        FX_DEG_TO_IDX(FX32_CONST(4.219)), // minimum turn to scroll 1 step
        FX_DEG_TO_IDX(FX32_CONST(33.75)), // minimum turn to scroll 2 steps
    };
    int angleChange, i;

    angleChange = currentAngle - initialAngle;

    int angleChangeDirection;
    if (angleChange < 0) {
        angleChangeDirection = -1;
        angleChange *= -1;
    } else {
        angleChangeDirection = 1;
    }

    for (i = 0; i < NELEMS(angleBreakpoints); i++) {
        if (angleChange < angleBreakpoints[i]) {
            break;
        }
    }

    return i * angleChangeDirection * dial->scrollSign;
}
