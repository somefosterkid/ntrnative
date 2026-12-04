#include "global.h"

#include "overlay_112_pokewalker_app.h"

void ov112_021F3140(Ov112Record *arg0, UnkStruct_ov112_021ED7DC_Bits *arg1);

void ov112_021F3140(Ov112Record *arg0, UnkStruct_ov112_021ED7DC_Bits *arg1) {
    s32 i;

    for (i = 0; i < 24; i++, arg0++) {
        if (arg0->kind == 0x1D) {
            arg0->speciesB = arg1->val;
            arg0->bitsB.lo = arg1->b;
            arg0->bitsB.mid = arg1->c;
            arg0->bitsB.hi = arg1->d;
        }
    }
}
