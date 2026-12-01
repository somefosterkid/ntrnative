#include "global.h"

#include "field_types_def.h"
#include "unk_02054648.h"

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in port/nonmatching/ov02_0224E828.c (tools/pokehg_abi.py)
u32 ov02_0224E828(FieldSystem *param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s16 *param_6, s16 *param_7, s32 arg7);
#else
u32 ov02_0224E828(FieldSystem *param_1, s16 param_2, s32 param_3, s32 param_4, s32 param_5, s16 *param_6, s16 *param_7, s32 arg7);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in port/nonmatching/ov02_0224EB48.c (tools/pokehg_abi.py)
u32 ov02_0224EB48(FieldSystem *param_1, s32 param_2, s16 param_3, s32 param_4, s32 param_5, s16 *param_6, s16 *param_7, int param_8);
#else
u32 ov02_0224EB48(FieldSystem *param_1, s32 param_2, s16 param_3, s32 param_4, s32 param_5, s16 *param_6, s16 *param_7, u8 param_8);
#endif

extern u8 ov02_02253A4C[];

BOOL ov02_0224EE4C(FieldSystem *fieldSystem, s16 x, s16 y, u8 dir, s32 param_5, s16 *outX, s16 *outY, u8 param_8);

BOOL ov02_0224EE4C(FieldSystem *fieldSystem, s16 x, s16 y, u8 dir, s32 param_5, s16 *outX, s16 *outY, u8 param_8) {
    s8 offsets[2];
    int i;

    offsets[0] = ov02_02253A4C[4];
    offsets[1] = ov02_02253A4C[5];
    *outX = x;
    *outY = y;
    switch (dir) {
    case 0:
    case 1:
        if (ov02_0224E828(fieldSystem, x, y, dir, param_5, outX, outY, param_8)) {
            for (i = 0; i < 2; i++) {
                if (ov02_0224E828(fieldSystem, x + offsets[i], y, dir, param_5, outX, outY, param_8)) {
                    *outX = x - i;
                    if (dir == 0) {
                        *outY = y - 1;
                    } else {
                        *outY = y + 2;
                    }
                    return TRUE;
                }
            }
        }
        break;
    case 2:
    case 3:
        if (ov02_0224EB48(fieldSystem, x, y, dir, param_5, outX, outY, param_8)) {
            for (i = 0; i < 2; i++) {
                if (ov02_0224EB48(fieldSystem, x, y - offsets[i], dir, param_5, outX, outY, param_8)) {
                    if (dir == 2) {
                        *outX = x - 2;
                    } else {
                        *outX = x + 1;
                    }
                    *outY = y + i;
                    return TRUE;
                }
            }
        }
        break;
    }
    return FALSE;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
BOOL ov02_0224EF6C(u8 tile, s32 arg1, s32 arg2);
const fx32 sub_02054774(const FieldSystem *fieldSystem, fx32 objectHeight, fx32 objectX, fx32 objectZ, u8 *newObjectHeightSourceOut);

// Whether the tile at (x, z) passes the ov02_0224EF6C check and its terrain height source is 1 at the given height.
static BOOL ov02_0224E828_TileOk(FieldSystem *fieldSystem, s32 x, s32 z, fx32 height, u8 arg8) {
    u8 behavior = GetMetatileBehavior(fieldSystem, x, z);
    BOOL attr = sub_020548C0(fieldSystem, x, z);
    u8 heightSource;
    fx32 resultHeight;

    if (!ov02_0224EF6C(behavior, attr, arg8)) {
        return FALSE;
    }
    resultHeight = sub_02054774(fieldSystem, height, FX32_CONST(x * 16 + 8), FX32_CONST(z * 16 + 8), &heightSource);
    return heightSource == 1 && resultHeight == height;
}

// Horizontal placement check (dir 0/1: z steps by the offsets in table[2..3]; dir 2/3: x steps by them).
u32 ov02_0224E828(FieldSystem *param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s16 *param_6, s16 *param_7, s32 arg7) {
    s8 offsets[2];
    s32 x = param_2;
    s32 z = param_3;
    s32 step;
    s32 k;
    u8 count;

    offsets[0] = ov02_02253A4C[2];
    offsets[1] = ov02_02253A4C[3];
    *param_6 = x;
    *param_7 = z;

    switch (param_4) {
    case 0:
    case 1:
        count = 0;
        step = offsets[param_4 != 0];
        for (k = 0; k < 2; k++) {
            if (ov02_0224E828_TileOk(param_1, x, (s16)(z + step * (k + 1)), param_5, arg7)) {
                count++;
            }
        }
        if (count == 2) {
            *param_6 = x;
            if (param_4 == 0) {
                *param_7 = z - 1;
            } else {
                *param_7 = z + 2;
            }
            return TRUE;
        }
        break;
    case 2:
    case 3:
        x = (s16)(x + offsets[param_4 != 2]);
        if (ov02_0224E828_TileOk(param_1, x, z, param_5, arg7)) {
            for (k = 0; k < 2; k++) {
                if (ov02_0224E828_TileOk(param_1, x, (s16)(z + offsets[k]), param_5, arg7)) {
                    *param_6 = x;
                    *param_7 = z + k;
                    return TRUE;
                }
            }
        }
        break;
    }
    return FALSE;
}

// Vertical placement check (dir 0/1: y steps by table[0..1]; dir 2/3: x range start-1..start+0 scanned).
u32 ov02_0224EB48(FieldSystem *param_1, s32 param_2, s16 param_3, s32 param_4, s32 param_5, s16 *param_6, s16 *param_7, int param_8) {
    s8 offsets[2];
    s32 x = param_2;
    s32 y = param_3;
    s32 start;
    s32 k;
    u8 count;

    offsets[0] = ov02_02253A4C[0];
    offsets[1] = ov02_02253A4C[1];
    *param_6 = x;
    *param_7 = y;

    switch (param_4) {
    case 0:
    case 1:
        y = (s16)(y + offsets[param_4 != 0]);
        if (!ov02_0224E828_TileOk(param_1, x, y, param_5, param_8)) {
            return FALSE;
        }
        for (k = 0; k < 2; k++) {
            if (ov02_0224E828_TileOk(param_1, (s16)(x - offsets[k]), y, param_5, param_8)) {
                *param_6 = x - k;
                *param_7 = y;
                return TRUE;
            }
        }
        break;
    case 2:
    case 3:
        count = 0;
        if (param_4 == 2) {
            start = (s16)(x - 2);
        } else {
            start = (s16)(x + 1);
        }
        for (k = 0; k < 2; k++) {
            if (ov02_0224E828_TileOk(param_1, (s16)(start + k), y, param_5, param_8)) {
                count++;
            }
        }
        if (count == 2) {
            *param_6 = start;
            *param_7 = y;
            return TRUE;
        }
        break;
    }
    return FALSE;
}
#endif
