#include "global.h"

#include "error_handling.h"
#include "heap.h"
#include "overlay_07_bg_scroll_context.h"
#include "overlay_80_0223AC24.h"

#include "overlay_80_0223AC24.h"
#include "overlay_80_unk_struct_ov104_0223f174.h"

void ov80_0223B4A0(VBlankDMAController *, void *, VBlankDMAFunc, VBlankDMAFunc);

BufferManager *sub_02014A08(enum HeapID, void *, void *);

UnkStruct_ov104_0223F174 *ov80_0223B544(void *arg0, UnkStruct_ov104_0223F1B4 *arg1, enum HeapID arg2);

UnkStruct_ov104_0223F174 *ov80_0223B544(void *arg0, UnkStruct_ov104_0223F1B4 *arg1, enum HeapID arg2) {
    UnkStruct_ov104_0223F174 *sp0;
    s32 var_r5;
    UnkStruct_ov104_0223F174 *temp_r0;

    temp_r0 = Heap_Alloc(arg2, sizeof(UnkStruct_ov104_0223F174));
    sp0 = temp_r0;
    memset(temp_r0, 0, sizeof(UnkStruct_ov104_0223F174));
    if (temp_r0 == NULL) {
        GF_AssertFail();
    }
    sp0->bufferManager = sub_02014A08(arg2, sp0->unk_20, sp0->unk_1820);
    if (sp0->bufferManager == NULL) {
        GF_AssertFail();
    }
    sp0->unk_3020 = arg0;
    for (var_r5 = 0; var_r5 < 0xC0; var_r5++) {
        sp0->unk_20[var_r5] = *arg1;
        sp0->unk_1820[var_r5] = *arg1;
    }
    ov80_0223B4A0(&sp0->dmaController, sp0, ov80_0223B528, ov80_0223B53C);
    return sp0;
}
