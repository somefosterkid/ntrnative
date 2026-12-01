#include "global.h"

#include "overlay_07_bg_scroll_context.h"

s32 sub_02014AA0();

void ov07_02222BA4(CustomBgScrollContext *ctx);

void ov07_02222BA4(CustomBgScrollContext *ctx) {
    const void *v0;

    v0 = sub_02014A60(ctx->bufferManager);
    sub_02014AA0();
    sub_02014AB0(v0, ctx->offsetReg, 4, BUFFER_MANAGER_DMA_TYPE_32BIT);
}

s32 sub_02014A8C(BufferManager *);

void ov07_02222BC8(CustomBgScrollContext *ctx);

void ov07_02222BC8(CustomBgScrollContext *ctx) {
    sub_02014A8C(ctx->bufferManager);
    ov07_02222BA4(ctx);
}
