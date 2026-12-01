#include "global.h"

#include "overlay_96_obstacle_shape.h"
#include "unk_02020E80.h"

s32 ov96_021FF0BC(void *, s32, void **, void **, void *, s32 *);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021FF1E0(s32 offset, const u32 *packed, Ov96ObstacleShape *out);
#else
s32 ov96_021FF1E0(s32, void *, Ov96ObstacleShape *);
#endif

s32 ov96_021FF2A0(VecFx32 *a, VecFx32 *b, s32 radius, Ov96ObstacleShape *shape, VecFx32 *out);

fx32 ov96_021FF67C(VecFx32 *, VecFx32 *, VecFx32 *, s32);

s32 ov96_021FF574(VecFx32 *, Ov96ObstacleShape *);

u16 ov96_021FF5A8(void *arg0, s32 arg1, s32 arg2, VecFx32 *arg3, VecFx32 *arg4, void *arg5);

u16 ov96_021FF5A8(void *arg0, s32 arg1, s32 arg2, VecFx32 *arg3, VecFx32 *arg4, void *arg5) {
    void *sp164[30];
    void *spEC[30];
    Ov96ObstacleShape sp88;
    Ov96ObstacleShape sp24;
    VecFx32 sp18;
    u8 sp14[4];
    u8 sp10;
    u8 spC;
    s32 sp8;
    void **var_r4_2;
    s32 temp_r0;
    s32 var_r4;
    s32 var_r5_2;

    sp8 = arg1;
    ov96_021FF0BC(arg0, arg3->x, sp164, spEC, &sp14[1], (s32 *)sp14);
    var_r4 = 0;
    sp10 = 0;
    if ((s32) * (u8 *)((s32 *)sp14) > 0) {
        void **var_r5;
        var_r5 = spEC;
loop_2:
        ov96_021FF1E0(arg2, *var_r5, &sp88);
        if (ov96_021FF574(arg3, &sp88) != 0) {
            sp10 = 1;
        } else {
            var_r4 += 1;
            var_r5 += 1;
            if (var_r4 < (s32) * (u8 *)((s32 *)sp14)) {
                goto loop_2;
            }
        }
    }
    spC = 0;
    var_r5_2 = 0;
    if ((s32) * (u8 *)((u8 *)((s32 *)sp14) + 1) > 0) {
        var_r4_2 = sp164;
        do {
            ov96_021FF1E0(arg2, *var_r4_2, &sp24);
            temp_r0 = ov96_021FF2A0(arg3, arg4, arg2, &sp24, &sp18);
            if (temp_r0 != 0) {
                if (temp_r0 >= 0xA) {
                    *(s32 *)arg5 = sp18.x;
                    *(s32 *)((u8 *)arg5 + 4) = sp18.y;
                    *(s32 *)((u8 *)arg5 + 8) = 0;
                } else if (temp_r0 != sp8) {
                    *(s32 *)arg5 = sp18.x;
                    *(s32 *)((u8 *)arg5 + 4) = sp18.y;
                    *(s32 *)((u8 *)arg5 + 8) = 0;
                }
                spC = temp_r0;
                break;
            }
            var_r5_2 += 1;
            var_r4_2 += 1;
        } while (var_r5_2 < (s32) * (u8 *)((u8 *)((s32 *)sp14) + 1));
    }
    return (u16)((sp10 << 8) + spC);
}

// asm-only on the DS (overlay_96_021FD128_021FDE7C_021FE550_021FEECC_021FF1E0.s); C body for the port.
// Unpacks an obstacle word (kind, y, x) into out[]: kind, then the corner points of its hit square and the
// edge segments (each a point pair), the latter shifted by offset.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021FF1E0(s32 offset, const u32 *packed, Ov96ObstacleShape *shape) {
    u32 v = *packed;
    s32 kind = (u8)v;
    s32 y = (u8)(v >> 8) + 0x20;
    s32 x = (u16)(v >> 16);
    s32 size;
    s32 half;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    Vec2D *pt = shape->pt;

    shape->kind = kind;
    if (kind == 3) {
        pt[0].x = x - 0x20;
        pt[0].y = y - 0x20;
        return;
    }
    size = (kind == 1) ? 0x30 : 0x20;
    half = size >> 1;
    x0 = x - half;
    y0 = y - half;
    x1 = x0 + size;
    y1 = y0 + size;
    pt[0].x = x0;
    pt[0].y = y0;
    pt[1].x = x1;
    pt[1].y = y0;
    pt[2].x = x1;
    pt[2].y = y1;
    pt[3].x = x0;
    pt[3].y = y1;
    pt[4] = pt[0];
    pt[5] = pt[1];
    pt[6] = pt[1];
    pt[7] = pt[2];
    pt[8] = pt[2];
    pt[9] = pt[3];
    pt[10] = pt[3];
    pt[11] = pt[0];
    pt[4].y -= offset;
    pt[5].y -= offset;
    pt[6].x += offset;
    pt[7].x += offset;
    pt[8].y += offset;
    pt[9].y += offset;
    pt[10].x -= offset;
    pt[11].x -= offset;
}
#endif

// asm-only on the DS (overlay_96_021FD128_021FDE7C_021FE550_021FEECC_021FF1E0.s); C body for the port.
// Collides the move a -> b (fx32, radius in pixels) with one obstacle shape. Returns 0 for no hit, 2..5 for a
// side hit (the hit point goes to out) or 6..9 for a corner hit, 0xA..0xD when b ended up inside the square
// (out is b pushed out through the nearest side: 0xA top, 0xB right, 0xC bottom, 0xD left).
#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov96_021FF2A0(VecFx32 *a, VecFx32 *b, s32 radius, Ov96ObstacleShape *shape, VecFx32 *out) {
    Vec2D pa;
    Vec2D pb;
    Vec2D hit;
    VecFx32 corner;
    VecFx32 toCorner;
    VecFx32 move;
    VecFx32 point;
    s32 i;
    s32 dxl;
    s32 dxr;
    s32 dyt;
    s32 dyb;
    s32 xCode;
    s32 yCode;
    BOOL onEdge;

    if (shape->kind == 3) {
        return 0;
    }
    pa.x = a->x / FX32_ONE;
    pa.y = a->y / FX32_ONE;
    pb.x = b->x / FX32_ONE;
    pb.y = b->y / FX32_ONE;

    for (i = 0; i < 4; i++) {
        Vec2D *e0 = &shape->pt[4 + 2 * i];
        Vec2D *e1 = &shape->pt[5 + 2 * i];

        if (sub_02020F4C(e0, e1, &pa, &pb, &hit)) {
            out->x = hit.x << 12;
            out->y = hit.y << 12;
            out->z = 0;
            return 2 + i;
        }
        onEdge = FALSE;
        if (pa.x == e0->x) {
            s32 lo = e0->y;
            s32 hi = e1->y;

            if (lo >= hi) {
                lo = e1->y;
                hi = e0->y;
            }
            if (lo <= pa.y && pa.y <= hi) {
                onEdge = TRUE;
            }
        }
        if (onEdge) {
            *out = *a;
            return 2 + i;
        }
    }

    for (i = 0; i < 4; i++) {
        corner.x = shape->pt[i].x << 12;
        corner.y = shape->pt[i].y << 12;
        corner.z = 0;
        VEC_Subtract(b, &corner, &toCorner);
        if (VEC_Mag(&toCorner) <= radius << 12) {
            fx32 t = ov96_021FF67C(a, b, &corner, radius << 12);

            VEC_Subtract(b, a, &move);
            VEC_MultAdd(t, &move, a, &point);
            out->x = point.x;
            out->y = point.y;
            out->z = 0;
            return 6 + i;
        }
    }

    if (shape->pt[0].x << 12 > b->x || b->x > shape->pt[2].x << 12 || b->y < shape->pt[0].y << 12 || b->y > shape->pt[2].y << 12) {
        return 0;
    }

    *out = *b;
    dxl = (shape->pt[0].x << 12) - b->x;
    dxr = (shape->pt[2].x << 12) - b->x;
    if (dxl < 0) {
        dxl = -dxl;
    }
    if (dxr < 0) {
        dxr = -dxr;
    }
    if (dxl < dxr) {
        xCode = 0xD;
    } else {
        dxl = dxr;
        xCode = 0xB;
    }
    dyt = (shape->pt[0].y << 12) - b->y;
    dyb = (shape->pt[2].y << 12) - b->y;
    if (dyt < 0) {
        dyt = -dyt;
    }
    if (dyb < 0) {
        dyb = -dyb;
    }
    if (dyt < dyb) {
        yCode = 0xA;
    } else {
        dyt = dyb;
        yCode = 0xC;
    }
    if (dxl <= dyt) {
        if (xCode == 0xD) {
            out->x = (shape->pt[0].x - radius) << 12;
        } else {
            out->x = (shape->pt[2].x + radius) << 12;
        }
        return xCode;
    }
    if (yCode == 0xA) {
        out->y = (shape->pt[0].y - radius) << 12;
    } else {
        out->y = (shape->pt[2].y + radius) << 12;
    }
    return yCode;
}
#endif
