#include "global.h"

#include "sprite.h"
#include "overlay_96_sprite_res_man.h"


int ov96_021EAD78(Ov96SpriteSetElem *elem);

int ov96_021EAD78(Ov96SpriteSetElem *elem) {
    return Sprite_IsAnimated(ov96_021E8BAC(elem->entry));
}
