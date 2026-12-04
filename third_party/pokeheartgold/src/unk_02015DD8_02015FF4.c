#include "global.h"
#include "field/overlay_01_02204004.h"
#include "software_sprite.h"

void sub_02015FF4(MapPropAnimation *arg0, s32 arg1);

int sub_02015FF8(const SoftwareSprite *sprite);

void sub_02015FF4(MapPropAnimation *arg0, s32 arg1) {
    *((s32 *)&arg0->active) = arg1;
}

int sub_02015FF8(const SoftwareSprite *sprite) {
    return sprite->priority;
}
