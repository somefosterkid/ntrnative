#include "global.h"
#include "overlay_102_easy_chat_key_table.h"

u32 ov102_021EC5A0(u32 arg0, u32 arg1);

u32 ov102_021EC5A0(u32 arg0, u32 arg1) {
    u32 i;
    u8 x;
    u8 y;

    for (i = 0; i < EASY_CHAT_KEY_COUNT; i++) {
        x = ov102_021EC820[i].x;
        if (x <= arg0 && arg0 < x + 0x10) {
            y = ov102_021EC820[i].y;
            if (y <= arg1 && arg1 < y + 0x10) {
                return i;
            }
        }
    }
    return -1;
}
