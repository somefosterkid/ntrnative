#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "sys_task.h"
#include "overlay_07_bg_scroll_context.h"
#include "overlay_80_unk_struct_ov104_0223f174.h"

void sub_02014A38(BufferManager *bufferManager);

void ov80_0223B4E0(VBlankDMAController *param0);
void *sub_02014A4C(const BufferManager *bufferManager);

void ov80_0223B5E8(UnkStruct_ov104_0223F174 *param0);
void *ov80_0223B60C(const UnkStruct_ov104_0223F174 *param0);

void ov80_0223B5E8(UnkStruct_ov104_0223F174 *param0) {
    ((param0) ? (void)0 : GF_AssertFail());

    ov80_0223B4E0(&param0->dmaController);

    if (param0->bufferManager != 0L) {
        sub_02014A38(param0->bufferManager);
    }

    Heap_Free(param0);
}

void *ov80_0223B60C(const UnkStruct_ov104_0223F174 *param0) {
    ((param0) ? (void)0 : GF_AssertFail());

    return sub_02014A4C(param0->bufferManager);
}
