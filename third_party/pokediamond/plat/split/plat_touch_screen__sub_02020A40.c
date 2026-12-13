#include "touch_screen.h"

#include <nitro.h>
#include <string.h>

#include "system.h"

int CheckRectangleTouch(const TouchScreenRect rects[], u32 touchX, u32 touchY);
BOOL IsTouchInCircle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);
BOOL IsTouchInRectangle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);

int CheckRectangleTouch(const TouchScreenRect rects[], u32 touchX, u32 touchY);

BOOL IsTouchInCircle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);

BOOL IsTouchInRectangle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);

int TouchScreen_CheckRectangleHeld(const TouchScreenRect rects[]);

int TouchScreen_CheckRectanglePressed(const TouchScreenRect rects[]);

int TouchScreen_CheckHeldHitTableID(const TouchScreenHitTable *hitTable);

int TouchScreen_CheckPressedHitTableID(const TouchScreenHitTable *hitTable);

BOOL TouchScreen_LocationHeld(const TouchScreenHitTable *hitTable)
{
    if (gSystem.touchHeld) {
        if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
            return IsTouchInCircle(hitTable, gSystem.touchX, gSystem.touchY);
        } else {
            return IsTouchInRectangle(hitTable, gSystem.touchX, gSystem.touchY);
        }
    }

    return FALSE;
}

BOOL TouchScreen_LocationPressed(const TouchScreenHitTable *hitTable)
{
    if (gSystem.touchPressed) {
        if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
            return IsTouchInCircle(hitTable, gSystem.touchX, gSystem.touchY);
        } else {
            return IsTouchInRectangle(hitTable, gSystem.touchX, gSystem.touchY);
        }
    }

    return FALSE;
}

BOOL TouchScreen_Touched(void)
{
    return gSystem.touchHeld;
}

BOOL TouchScreen_Tapped(void)
{
    return gSystem.touchPressed;
}

BOOL TouchScreen_GetHoldState(u32 *x, u32 *y)
{
    if (gSystem.touchHeld) {
        *x = gSystem.touchX;
        *y = gSystem.touchY;
        return TRUE;
    }

    return FALSE;
}

BOOL TouchScreen_GetTapState(u32 *x, u32 *y)
{
    if (gSystem.touchPressed) {
        *x = gSystem.touchX;
        *y = gSystem.touchY;
        return TRUE;
    }

    return FALSE;
}

int TouchScreen_CheckTouchedHitTableID(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);

BOOL TouchScreen_IsTouchInHitTable(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY)
{
    if (hitTable->circle.code == TOUCHSCREEN_USE_CIRCLE) {
        return IsTouchInCircle(hitTable, touchX, touchY);
    } else {
        return IsTouchInRectangle(hitTable, touchX, touchY);
    }

    return FALSE;
}
