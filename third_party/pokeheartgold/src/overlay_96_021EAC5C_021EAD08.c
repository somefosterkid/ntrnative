#include "global.h"

#include "error_handling.h"
#include "sprite.h"
#include "overlay_96_sprite_res_man.h"


void ov96_021EAD08(Ov96SpriteSetElem *elem, s32 param_2);

void ov96_021EAD08(Ov96SpriteSetElem *elem, s32 param_2) {
    Sprite *sprite;
    u32 seq;

    sprite = ov96_021E8BAC(elem->entry);
    switch (param_2) {
    case 0:
        elem->unk_38 = 0;
        break;
    case 20:
        elem->unk_38 = 4;
        break;
    case 21:
        elem->unk_38 = 5;
        break;
    default:
        return;
    }
    if (param_2 != 0x14 && param_2 != 0x15) {
        switch (elem->unk_34) {
        case 1:
            seq = 0;
            break;
        case 2:
            seq = 1;
            break;
        case 3:
            seq = 2;
            break;
        case 4:
            seq = 3;
            break;
        default:
            GF_AssertFail();
            return;
        }
    } else {
        seq = elem->unk_38 & 0xff;
    }
    Sprite_TryChangeAnimSeq(sprite, seq);
}
