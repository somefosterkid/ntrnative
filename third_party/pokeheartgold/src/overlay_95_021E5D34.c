#include "global.h"

#include "bg_window.h"

void ov95_021E5D34(Window *window);

void ov95_021E5D34(Window *window) {
    ClearWindowTilemapAndCopyToVram(window);
    RemoveWindow(window);
}
