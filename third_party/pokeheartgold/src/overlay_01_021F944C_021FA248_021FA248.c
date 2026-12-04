#include "global.h"
#include "map_object.h"

#include "error_handling.h"
#include "overlay_01_021F944C.h"

extern const BillboardSpriteInfo ov01_02207318[];

extern ObjectEventGraphicsInfo ov01_022074A8[];

const BillboardSpriteInfo *sub_021FA248(s32 arg0) {
    ObjectEventGraphicsInfo *v1;
    u32 v0;

    v1 = ov01_022074A8;
loop_1:
    if (v1->spriteId == arg0) {
        v0 = v1->unk4_10;
        if (v0 == 0xFF) {
            if (v0 == 0xFF) {
                GF_AssertFail();
            }
            return &ov01_02207318[0];
        }
        return &ov01_02207318[v0];
    }
    v1++;
    if (v1->spriteId == 0xFFFF) {
        GF_AssertFail();
        return NULL;
    }
    goto loop_1;
}
