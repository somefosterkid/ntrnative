#ifndef DP_NOTWIN_SCREEN_FADE_WINDOW_DP_H
#define DP_NOTWIN_SCREEN_FADE_WINDOW_DP_H

// D/P window-fade parameter record (UNK_02105B48/B78 in unk_0200E850, 0x30 bytes): two rectangles, flags, the
// scanline table pointer at +0x24 and the fade timing. Same layout as the local UnkStruct_0201006C of
// notwin/screen_fade_funcs_dp_* (those pieces keep their local copy; do not include both).
#include "constants/graphics.h"

#include "enums.h"
#include "hardware_window.h"
#include "heap.h"
#include "screen_fade.h"
#include "screen_fade_work.h"

typedef struct {
    UnkStruct_0200FD8C_DP unk_00;
    UnkStruct_0200FD8C_DP unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_0200F980;

typedef struct {
    UnkStruct_0200F980 unk_00;
    UnkStruct_0200FE6C_DP unk_0C;
    fx32 unk_14;
} UnkStruct_0201006C;

#endif
