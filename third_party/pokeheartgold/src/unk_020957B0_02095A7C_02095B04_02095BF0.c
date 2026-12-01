#include "global.h"

#include "unk_020957B0.h"

// Asm-only on the DS (asm/unk_020957B0_02095A7C_02095B04_02095BF0.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
// Moves the cursor by (dx, dy) inside its area. Returns 0 when it moved, else why it left the area:
// 1 = off the left edge, 2 = off the right edge / past the last slot, 3 = off the top, 4 = off the bottom / past the last slot.
s32 sub_02095BF0(CursorNav *nav, CursorNavPos *pos, const CursorNavAreaInfo *info, s32 dx, s8 dy) {
    s32 kind = 0;
    s8 x;
    s8 y;
    u8 cols = info->cols;
    u8 rows = info->rows;

    if (dx != 0) {
        x = pos->x + dx;
        y = pos->y;
        if (x < 0) {
            kind = 1;
        } else if (x >= cols) {
            kind = 2;
        } else if ((u8)(x + y * cols) >= info->count) {
            kind = 2;
        }
        if (kind != 0) {
            return kind;
        }
        pos->x = x;
        pos->index = x + y * cols;
    }
    if (dy != 0) {
        x = pos->x;
        y = pos->y + dy;
        if (y < 0) {
            kind = 3;
        } else if (y >= rows) {
            kind = 4;
        } else if ((u8)(x + y * cols) >= info->count) {
            kind = 4;
        }
        if (kind != 0) {
            return kind;
        }
        pos->y = y;
        pos->index = x + y * cols;
    }
    return 0;
}
#endif
