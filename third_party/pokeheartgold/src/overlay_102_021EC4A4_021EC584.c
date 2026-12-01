#include "global.h"

#include "error_handling.h"
#include "overlay_102_easy_chat_key_table.h"


s32 ov102_021EC584(u32 index);

s32 ov102_021EC584(u32 index) {
    if (index >= 0x1BU) {
        GF_AssertFail();
    }
    return ov102_021EC820[index].bottom;
}
