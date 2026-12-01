#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"

#include "error_handling.h"
#include "sprite.h"


void ov96_021EB52C(struct Ov96Obj *obj, s32 arg1, s32 arg2) {
    Sprite *sprite;
    if (obj->inUse != 0) {
        if (arg1 != 0) {
            obj->unk_2 = 1;
            sprite = obj->sprite;
            if (arg2 != 0) {
                Sprite_SetDrawFlag(obj->sprite, 1);
                return;
            }
            Sprite_SetDrawFlag(obj->sprite, 0);
            return;
        }
        obj->unk_2 = 0;
        Sprite_SetDrawFlag(obj->sprite, 0);
        return;
    }
    GF_AssertFail();
}
