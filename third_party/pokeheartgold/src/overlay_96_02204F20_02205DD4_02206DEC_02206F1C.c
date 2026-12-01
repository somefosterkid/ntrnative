#include "global.h"

#include "overlay_96_ov96hurdle_work.h"

void ov96_02206F1C(Ov96HurdleWork *arg0, s32 arg1, s32 arg2, Ov96HurdlePoint **arg3, u8 *arg4);

void ov96_02206F1C(Ov96HurdleWork *arg0, s32 arg1, s32 arg2, Ov96HurdlePoint **arg3, u8 *arg4) {
    s32 i;
    s32 x;
    s32 y;
    s32 sx;
    s32 sy;

    for (i = 0; i < 20; i++) {
        arg3[i] = NULL;
    }
    sx = arg1 / 4096;
    sy = arg2 / 4096;
    *arg4 = 0;
    for (i = 0; i < 20; i++) {
        if (arg0->cells[i].active == 0) {
            break;
        }
        x = (arg0->cells[i].x - sx) + 0x80;
        y = (arg0->cells[i].y - sy) + 0x60;
        if (x >= -0x20 && x <= 0x120 && y >= -0x20 && y <= 0xE0) {
            arg3[(*arg4)++] = &arg0->points_61C[i];
        }
    }
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "unk_02020E80.h"

extern s32 ov96_0221CB00[4];
extern s32 ov96_0221CAE0[4];

fx32 ov96_02207390(VecFx32 *param_1, VecFx32 *param_2, VecFx32 *param_3, s32 param_4);
void ov96_02206FA4(s32 arg0, Ov96HurdlePoint *center, Vec2D *out);
s32 ov96_0220703C(VecFx32 *from, VecFx32 *to, s32 radius, Vec2D *poly, VecFx32 *out);

// poly[0..3]: the corners of the hurdle box (+-16 around center); poly[4..11]: its four edges as point pairs,
// the second pair of each edge shifted by arg0 along the edge's normal.
void ov96_02206FA4(s32 arg0, Ov96HurdlePoint *center, Vec2D *out) {
    s32 x = center->x;
    s32 y = center->y;

    out[0].x = x - 16;
    out[0].y = y - 16;
    out[1].x = x + 16;
    out[1].y = y - 16;
    out[2].x = x + 16;
    out[2].y = y + 16;
    out[3].x = x - 16;
    out[3].y = y + 16;
    out[4] = out[0];
    out[5] = out[1];
    out[6] = out[1];
    out[7] = out[2];
    out[8] = out[2];
    out[9] = out[3];
    out[10] = out[3];
    out[11] = out[0];
    out[4].y -= arg0;
    out[5].y -= arg0;
    out[6].x += arg0;
    out[7].x += arg0;
    out[8].y += arg0;
    out[9].y += arg0;
    out[10].x -= arg0;
    out[11].x -= arg0;
}

s32 ov96_0220703C(VecFx32 *from, VecFx32 *to, s32 radius, Vec2D *poly, VecFx32 *out) {
    Vec2D a;
    Vec2D b;
    Vec2D hit;
    VecFx32 pt;
    VecFx32 diff;
    VecFx32 dir;
    VecFx32 sum;
    fx32 t;
    s32 i;

    a.x = from->x / 4096;
    a.y = from->y / 4096;
    b.x = to->x / 4096;
    b.y = to->y / 4096;

    for (i = 0; i < 4; i++) {
        Vec2D *p0 = &poly[4 + i * 2];
        Vec2D *p1 = &poly[5 + i * 2];
        BOOL onEdge = FALSE;

        if (sub_02020F4C(p0, p1, &a, &b, &hit)) {
            out->x = hit.x << 12;
            out->y = hit.y << 12;
            out->z = 0;
            return ov96_0221CB00[i];
        }
        // The original also had a horizontal-edge test for i == 0 / 2 here, but guarded it with
        // (i == 0 && i == 2), so only the vertical-edge test below is reachable.
        if (a.x == p0->x) {
            s32 lo = p0->y;
            s32 hi = p1->y;
            if (lo >= hi) {
                lo = p1->y;
                hi = p0->y;
            }
            if (!(lo > a.y || a.y > hi)) {
                onEdge = TRUE;
            }
        }
        if (onEdge) {
            *out = *from;
            return ov96_0221CB00[i];
        }
    }

    for (i = 0; i < 4; i++) {
        pt.x = poly[i].x << 12;
        pt.y = poly[i].y << 12;
        pt.z = 0;
        VEC_Subtract(to, &pt, &diff);
        if (VEC_Mag(&diff) <= radius << 12) {
            t = ov96_02207390(from, to, &pt, radius << 12);
            VEC_Subtract(to, from, &dir);
            VEC_MultAdd(t, &dir, from, &sum);
            out->x = sum.x;
            out->y = sum.y;
            out->z = 0;
            return ov96_0221CAE0[i];
        }
    }

    if ((poly[0].x << 12) > to->x || to->x > (poly[2].x << 12) || (poly[0].y << 12) > to->y || to->y > (poly[2].y << 12)) {
        return 0;
    }

    {
        s32 left = poly[0].x;
        s32 right = poly[2].x;
        s32 top = poly[0].y;
        s32 bottom = poly[2].y;
        s32 dl = (left << 12) - to->x;
        s32 dr = (right << 12) - to->x;
        s32 dt = (top << 12) - to->y;
        s32 db = (bottom << 12) - to->y;
        s32 dx;
        s32 dy;
        s32 codeX;
        s32 codeY;

        *out = *to;
        dl = MATH_ABS(dl);
        dr = MATH_ABS(dr);
        if (dl < dr) {
            dx = dl;
            codeX = 12;
        } else {
            dx = dr;
            codeX = 10;
        }
        dt = MATH_ABS(dt);
        db = MATH_ABS(db);
        if (dt < db) {
            dy = dt;
            codeY = 9;
        } else {
            dy = db;
            codeY = 11;
        }
        if (dx <= dy) {
            if (codeX == 12) {
                out->x = (left - radius) << 12;
            } else {
                out->x = (right + radius) << 12;
            }
            return codeX;
        }
        if (codeY == 9) {
            out->y = (top - radius) << 12;
        } else {
            out->y = (bottom + radius) << 12;
        }
        return codeY;
    }
}
#endif
