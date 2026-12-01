#include "global.h"

#include "bg_window.h"
#include "render_window.h"
#include "overlay_82.h"
#include "yes_no_prompt.h"

void ov82_0223FD78(Window *arg0, u8 arg1);

void ov82_0223FDC0(YesNoPrompt *yesno);

void ov82_0223FD78(Window *window, u8 frame) {
    LoadUserFrameGfx2(window->bgConfig, (enum GFBgLayer)GetWindowBgId(window), 0x3D9U, 0xAU, (u8)(s32)frame, HEAP_ID_105);
    FillWindowPixelBuffer(window, 0xFU);
    DrawFrameAndWindow2(window, 0, 0x3D9U, 0xAU);
}

YesNoPrompt *ov82_0223FDB8(enum HeapID heapID) {
    return YesNoPrompt_Create(heapID);
}

void ov82_0223FDC0(YesNoPrompt *yesno) {
    YesNoPrompt_Destroy(yesno);
}
