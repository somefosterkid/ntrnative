#include "global.h"
#include "overlay_07_bg_scroll_context.h"

#include "overlay_80_0223AC24.h"
#include "overlay_80_unk_struct_ov104_0223f174.h"

void sub_02014AA0(void);

void ov80_0223B504(UnkStruct_ov104_0223F174 *arg0);

void ov80_0223B504(UnkStruct_ov104_0223F174 *arg0) {
    const void *v0;

    v0 = sub_02014A60(arg0->bufferManager);
    sub_02014AA0();
    sub_02014AB0(v0, arg0->unk_3020, 0x20, BUFFER_MANAGER_DMA_TYPE_32BIT);
}

s32 sub_02014A8C(void *);

void ov80_0223B528(void *param) {
    UnkStruct_ov104_0223F174 *arg0 = param;

    sub_02014A8C(arg0->bufferManager);
    ov80_0223B504(arg0);
}
