/* WiFiEarth_HandleRotationInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/wifi_earth_data.h"
#include "nitro/pad/common/pad.h"

BOOL WiFiEarth_HandleRotationInput(WiFiEarthData *wifiEarth, int pressedKeys, int heldKeys)
{
    u16 yStep;
    u16 xStep;
    s16 currentX;
    s16 currentY;
    BOOL handled = FALSE;

    currentX = wifiEarth->rotationAngle.x;
    currentY = wifiEarth->rotationAngle.y;

    if ((pressedKeys & PAD_BUTTON_A) || (wifiEarth->touchKeys & PAD_BUTTON_A)) {
        if (wifiEarth->canRotateFreely == TRUE) {
            if (wifiEarth->zoomMode == WIFI_EARTH_ZOOM_OUT) {
                wifiEarth->zoomMode = WIFI_EARTH_ZOOM_IN;
            } else {
                wifiEarth->zoomMode = WIFI_EARTH_ZOOM_OUT;
            }
        }

        handled = TRUE;
        return handled;
    }

    if (wifiEarth->zoomMode == WIFI_EARTH_ZOOM_OUT) {
        if ((wifiEarth->touchDragX) || (wifiEarth->touchDragY)) {
            yStep = 512 / 8 * wifiEarth->touchDragX;
            xStep = 512 / 8 * wifiEarth->touchDragY;
        } else {
            yStep = 512;
            xStep = 512;
        }
    } else {
        if ((wifiEarth->touchDragX) || (wifiEarth->touchDragY)) {
            yStep = 32 / 8 * wifiEarth->touchDragX;
            xStep = 32 / 8 * wifiEarth->touchDragY;
        } else {
            yStep = 32;
            xStep = 32;
        }
    }

    if ((heldKeys & PAD_KEY_LEFT) || (wifiEarth->touchKeys & PAD_KEY_LEFT)) {
        if (wifiEarth->canRotateFreely == TRUE) {
            wifiEarth->rotationAngle.y += yStep;
        } else {
            if (currentY < (s16)55328) {
                wifiEarth->rotationAngle.y += yStep;
            }
        }

        handled = TRUE;
    }

    if ((heldKeys & PAD_KEY_RIGHT) || (wifiEarth->touchKeys & PAD_KEY_RIGHT)) {
        if (wifiEarth->canRotateFreely == TRUE) {
            wifiEarth->rotationAngle.y -= yStep;
        } else {
            if (currentY > (s16)52352) {
                wifiEarth->rotationAngle.y -= yStep;
            }
        }

        handled = TRUE;
    }

    if ((heldKeys & PAD_KEY_UP) || (wifiEarth->touchKeys & PAD_KEY_UP)) {
        if (wifiEarth->canRotateFreely == TRUE) {
            if ((currentX + xStep) < (16384 - 512)) {
                wifiEarth->rotationAngle.x += xStep;
            } else {
                wifiEarth->rotationAngle.x = (16384 - 512);
            }
        } else {
            if (currentX < (s16)8224) {
                wifiEarth->rotationAngle.x += xStep;
            }
        }

        handled = TRUE;
    }

    if ((heldKeys & PAD_KEY_DOWN) || (wifiEarth->touchKeys & PAD_KEY_DOWN)) {
        if (wifiEarth->canRotateFreely == TRUE) {
            if ((currentX - xStep) > (-16384 + 512)) {
                wifiEarth->rotationAngle.x -= xStep;
            } else {
                wifiEarth->rotationAngle.x = (-16384 + 512);
            }
        } else {
            if (currentX > (s16)4864) {
                wifiEarth->rotationAngle.x -= xStep;
            }
        }

        handled = TRUE;
    }

    return handled;
}
