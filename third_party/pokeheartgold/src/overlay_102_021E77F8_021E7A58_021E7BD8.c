#include "global.h"

#include "touchscreen.h"

extern TouchscreenHitbox ov102_021EC610;

int ov102_021E7BD8(void *unused0);

int ov102_021E7BD8(void *unused0) {
    return TouchscreenHitbox_FindRectAtTouchNew(&ov102_021EC610);
}

extern TouchscreenHitbox ov102_021EC620;

int ov102_021E7BE8(void *unused0);

int ov102_021E7BE8(void *unused0) {
    return TouchscreenHitbox_FindRectAtTouchNew(&ov102_021EC620);
}
