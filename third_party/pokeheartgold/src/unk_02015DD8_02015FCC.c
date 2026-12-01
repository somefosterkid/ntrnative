#include "global.h"

#include "software_sprite.h"
#include "unk_02015DD8.h"


void sub_02015FD8(SoftwareSprite *sprite, s16 x, s16 y);
void sub_02015FE0(SoftwareSprite *sprite, s16 x, s16 y);

NNSG2dSVec2 sub_02015FCC(SoftwareSprite *sprite) {
    return sprite->position;
}

void sub_02015FD8(SoftwareSprite *sprite, s16 x, s16 y) {
    sprite->center.x = x;
    sprite->center.y = y;
}

void sub_02015FE0(SoftwareSprite *sprite, s16 x, s16 y) {
    sprite->dimensions.x = x;
    sprite->dimensions.y = y;
}
