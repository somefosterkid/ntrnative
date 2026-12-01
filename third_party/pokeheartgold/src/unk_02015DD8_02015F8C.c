#include "global.h"

#include "error_handling.h"
#include "software_sprite.h"
#include "unk_02015DD8.h"
#include "constants/heap.h"
#include "field/overlay_01_02204004.h"

SoftwareSprite *sub_020160EC(struct SoftwareSpriteManager *softSpriteMan);

void sub_0201630C(SoftwareSprite *sprite, const SoftwareSpriteTemplate *template);

void sub_02015FB0(SoftwareSprite *sprite, BOOL visible);

void sub_02015FC4(SoftwareSprite *sprite, s16 x, s16 y);

SoftwareSprite *sub_02015F8C(const SoftwareSpriteTemplate *template) {
    SoftwareSprite *v0;

    v0 = sub_020160EC(template->softSpriteMan);
    if (v0 == NULL) {
        GF_AssertFail();
    }
    sub_0201630C(v0, template);
    v0->inUse = TRUE;
    v0->visible = TRUE;
    return v0;
}

void sub_02015FB0(SoftwareSprite *sprite, BOOL visible) {
    ((sprite) ? (void)0 : GF_AssertFail());
    sprite->visible = visible;
}

void sub_02015FC4(SoftwareSprite *sprite, s16 x, s16 y) {
    sprite->position.x = x;
    sprite->position.y = y;
}
