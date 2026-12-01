#include "global.h"

#include "overlay_104_ov104_app.h"

s32 ov104_021E5E78(ov104_Slot *arg0, s32 arg1);

s32 ov104_021E5E78(ov104_Slot *arg0, s32 arg1) {
    NNSG3dAnmObj *temp_r2;

    if ((s32)(arg1 + 1) >= 3) {
        if ((arg0->animObjs[0]->frame + 0x1000) == 0xCD000) {
            return 1;
        }
    } else {
        temp_r2 = arg0->animObjs[0];
        if ((temp_r2->frame + 0x1000) == (*(u16 *)((u8 *)temp_r2->resAnm + 4) << 0xC)) {
            return 1;
        }
    }
    return 0;
}
