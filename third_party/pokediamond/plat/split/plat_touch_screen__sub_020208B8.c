#include "touch_screen.h"

#include <nitro.h>
#include <string.h>

#include "system.h"

int CheckRectangleTouch(const TouchScreenRect rects[], u32 touchX, u32 touchY);
BOOL IsTouchInCircle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);
BOOL IsTouchInRectangle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);

int CheckRectangleTouch(const TouchScreenRect rects[], u32 touchX, u32 touchY)
{
    for (int i = 0; rects[i].rect.top != TOUCHSCREEN_TABLE_TERMINATOR; i++) {
        if ((touchX - rects[i].rect.left < rects[i].rect.right - rects[i].rect.left) & (touchY - rects[i].rect.top < rects[i].rect.bottom - rects[i].rect.top)) {
            return i;
        }
    }

    return TOUCHSCREEN_INPUT_NONE;
}

BOOL IsTouchInCircle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY)
{
    touchX = (hitTable->circle.x - touchX) * (hitTable->circle.x - touchX);
    touchY = (hitTable->circle.y - touchY) * (hitTable->circle.y - touchY);

    if (touchX + touchY < (hitTable->circle.r * hitTable->circle.r)) {
        return TRUE;
    }

    return FALSE;
}

BOOL IsTouchInRectangle(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY)
{
    if ((touchX - hitTable->rect.left < hitTable->rect.right - hitTable->rect.left) & (touchY - hitTable->rect.top < hitTable->rect.bottom - hitTable->rect.top)) {
        return TRUE;
    }

    return FALSE;
}

int TouchScreen_CheckRectangleHeld(const TouchScreenRect rects[])
{
    if (gSystem.touchHeld) {
        return CheckRectangleTouch(rects, gSystem.touchX, gSystem.touchY);
    }

    return TOUCHSCREEN_INPUT_NONE;
}

int TouchScreen_CheckRectanglePressed(const TouchScreenRect rects[])
{
    if (gSystem.touchPressed) {
        return CheckRectangleTouch(rects, gSystem.touchX, gSystem.touchY);
    }

    return TOUCHSCREEN_INPUT_NONE;
}

int TouchScreen_CheckHeldHitTableID(const TouchScreenHitTable *hitTable);

int TouchScreen_CheckPressedHitTableID(const TouchScreenHitTable *hitTable);

BOOL TouchScreen_LocationHeld(const TouchScreenHitTable *hitTable);

BOOL TouchScreen_LocationPressed(const TouchScreenHitTable *hitTable);

BOOL TouchScreen_Touched(void);

BOOL TouchScreen_Tapped(void);

BOOL TouchScreen_GetHoldState(u32 *x, u32 *y);

BOOL TouchScreen_GetTapState(u32 *x, u32 *y);

int TouchScreen_CheckTouchedHitTableID(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);

BOOL TouchScreen_IsTouchInHitTable(const TouchScreenHitTable *hitTable, u32 touchX, u32 touchY);
