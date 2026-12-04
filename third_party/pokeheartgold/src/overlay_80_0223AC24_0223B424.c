#include "global.h"

#include "overlay_80_0223AC24.h"
#include "overlay_07_bg_scroll_context.h"
#include "constants/heap.h"
#include "pm_string.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "screen_scroll_manager.h"
#include "screen_shake_effect.h"
#include "overlay_07_bg_scroll_context.h"

SysTask *ov80_0223B3EC(ScreenShakeEffect *screenShake);

ScreenScrollManager *sub_02014AD8(enum HeapID heapID);

struct ScreenScrollManager;
void sub_02014B08(ScreenScrollManager *screenScrollMgr, u8 start, u8 end, u16 angleIncrement, fx32 amplitude, s16 speed, void *bg, u32 initValue, u32 priority);
void sub_02014AA0(void);
void ov80_0223B440(ScreenShakeEffect *screenShake, u8 startX, u8 endX, u16 angleIncrement, fx32 amplitude, s16 shakeSpeed, void *bg, u32 defaultValue, u32 priority);
void ov80_0223B4A0(VBlankDMAController *param0, void *param1, VBlankDMAFunc param2, VBlankDMAFunc param3);
void ov80_0223B4E0(VBlankDMAController *param0);

void ov80_0223B424(ScreenShakeEffect *screenShake, enum HeapID heapID) {
    screenShake->screenScrollMgr = sub_02014AD8(heapID);
    screenShake->dmaCounter = 0;
    screenShake->dmaTransferTask = ov80_0223B3EC(screenShake);
}

void ov80_0223B440(ScreenShakeEffect *screenShake, u8 startX, u8 endX, u16 angleIncrement, fx32 amplitude, s16 shakeSpeed, void *bg, u32 defaultValue, u32 priority) {
    sub_02014B08(screenShake->screenScrollMgr, startX, endX, angleIncrement, amplitude, shakeSpeed, bg, defaultValue, priority);
}

void ov80_0223B468(SysTask *param0, void *param1) {
    VBlankDMAController *v0 = param1;

    if (v0->doDMA) {
        v0->swapBuffers = 1;

        v0->dmaFunc(v0->param);
    } else {
        sub_02014AA0();
    }
}

void ov80_0223B484(SysTask *param0, void *param1) {
    VBlankDMAController *v0 = param1;

    if (v0->doDMA && v0->swapBuffers) {
        v0->swapBufferFunc(v0->param);

        v0->swapBuffers = 0;
    }
}

void ov80_0223B4A0(VBlankDMAController *param0, void *param1, VBlankDMAFunc param2, VBlankDMAFunc param3) {
    ((param0) ? (void)0 : GF_AssertFail());

    param0->doDMA = 1;
    param0->swapBuffers = 0;
    param0->param = param1;
    param0->dmaFunc = param2;
    param0->swapBufferFunc = param3;
    param0->postVBlankTask = SysTask_CreateOnVWaitQueue(ov80_0223B468, param0, 0);
    param0->onVBlankTask = SysTask_CreateOnVBlankQueue(ov80_0223B484, param0, 0);
}

void ov80_0223B4E0(VBlankDMAController *param0) {
    ((param0) ? (void)0 : GF_AssertFail());

    if (param0->postVBlankTask != 0L) {
        SysTask_Destroy(param0->postVBlankTask);
    }

    if (param0->onVBlankTask != 0L) {
        SysTask_Destroy(param0->onVBlankTask);
    }

    sub_02014AA0();
}
