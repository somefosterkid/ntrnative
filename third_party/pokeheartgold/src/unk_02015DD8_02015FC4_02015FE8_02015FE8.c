#include "global.h"

#include "software_sprite.h"

s32 sub_02015FE8(SoftwareSprite *arg0);

s32 sub_02015FE8(SoftwareSprite *arg0) {
    return ((u16)arg0->dimensions.y << 0x10) | (u16)arg0->dimensions.x;
}
