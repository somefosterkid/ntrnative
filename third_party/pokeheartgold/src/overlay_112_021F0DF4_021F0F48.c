#include "global.h"

#include "overlay_112_sprite_app.h"

u32 ov112_021F0F48(Ov112Record *arg0, s32 arg1);

u32 ov112_021F0F48(Ov112Record *arg0, s32 arg1) {
    if (arg1 != 0) {
        return arg0->bitsA.hi;
    }
    return arg0->bitsB.hi;
}
