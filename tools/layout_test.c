// Unit test of the screen layout math (libntr libraries/sim/src/sim_layout.c): built and run by tools/layout_tests.py.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sim_layout.h"

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int near(float a, float b, float e) { return fabsf(a - b) <= e; }
static float W(const SimRect * r) { return r->x1 - r->x0; }
static float H(const SimRect * r) { return r->y1 - r->y0; }
static int empty(const SimRect * r) { return r->x0 == 0 && r->y0 == 0 && r->x1 == 0 && r->y1 == 0; }
static int inside(const SimRect * in, float x0, float y0, float x1, float y1) {
    return in->x0 >= x0 - 0.01f && in->y0 >= y0 - 0.01f && in->x1 <= x1 + 0.01f && in->y1 <= y1 + 0.01f;
}
static int overlap(const SimRect * a, const SimRect * b) {
    return a->x0 < b->x1 - 0.01f && b->x0 < a->x1 - 0.01f && a->y0 < b->y1 - 0.01f && b->y0 < a->y1 - 0.01f;
}

#define one(...) onew(256, __VA_ARGS__)
// wt: the top screen's width in DS pixels (256 = the DS's; wider = widescreen, docs/widescreen.md)
static void onew(int wt, int layout, int swap, int integer, int w, int h, int bar, const float * safe, float panel) {
    SimLayoutOut o;
    SimLayout_FitW(layout, swap, wt, integer, w, h, bar, safe, panel, &o);
    float s[4] = {0, 0, 0, 0};
    if (safe) for (int i = 0; i < 4; i++) s[i] = safe[i];
    char tag[160];
    snprintf(tag, sizeof tag, "layout %d swap %d wt %d int %d win %dx%d bar %d safe %.0f,%.0f,%.0f,%.0f panel %.0f", layout, swap, wt,
             integer, w, h, bar, s[0], s[1], s[2], s[3], panel);
    // everything inside the area (window less bar and insets)
    CHECK(inside(&o.view, s[0], bar + s[1], w - s[2], h - s[3]), "%s: view outside the area", tag);
    CHECK(inside(&o.top, o.box.x0, o.box.y0, o.box.x1, o.box.y1), "%s: top outside the box", tag);
    // each screen keeps the DS's 4:3
    CHECK(near(W(&o.top) / H(&o.top), (float)wt / 192.0f, 0.02f * (float)wt / 256.0f), "%s: top is %.1fx%.1f", tag, W(&o.top), H(&o.top));
    if (o.layout == SIML_TOP) {
        CHECK(empty(&o.touch), "%s: top only has a touch rectangle", tag);
        CHECK(near(W(&o.top), W(&o.box), 0.01f) && near(H(&o.top), H(&o.box), 0.01f), "%s: top does not fill the box", tag);
    } else {
        CHECK(!empty(&o.touch), "%s: no touch rectangle", tag);
        CHECK(inside(&o.touch, o.box.x0, o.box.y0, o.box.x1, o.box.y1), "%s: touch outside the box", tag);
        CHECK(near(W(&o.touch) / H(&o.touch), 4.0f / 3.0f, 0.02f), "%s: touch is %.1fx%.1f", tag, W(&o.touch), H(&o.touch));
        if (o.layout == SIML_PIP)   // picture in picture: the touch screen over the top's lower right corner
            CHECK(near(o.touch.x1, o.top.x1, 0.01f) && near(o.touch.y1, o.top.y1, 0.01f) && near(W(&o.touch), W(&o.top) * 256.0f / (float)wt * SIML_PIP_SCALE, 0.01f),
                  "%s: picture in picture touch %.1f,%.1f %.1fx%.1f", tag, o.touch.x0, o.touch.y0, W(&o.touch), H(&o.touch));
        else
            CHECK(!overlap(&o.top, &o.touch), "%s: the screens overlap", tag);
    }
    if (integer && o.scale >= 1.0f) CHECK(near(o.scale, floorf(o.scale), 0.001f), "%s: integer scale %.3f", tag, o.scale);
    if (o.layout == SIML_STACKED && !empty(&o.touch)) {   // the touch screen is centred under (over) the wide top
        CHECK(near(o.touch.x0 + W(&o.touch) * 0.5f, o.box.x0 + W(&o.box) * 0.5f, 0.01f), "%s: touch not centred under the top", tag);
        CHECK(near(W(&o.top), W(&o.box), 0.01f), "%s: the top does not fill its row", tag);
    }
    {   // the box has the layout's aspect (the units are the unscaled sizes)
        float uw, uh;
        SimLayout_UnitsW(o.layout, swap, wt, &uw, &uh);
        CHECK(near(W(&o.box) / H(&o.box), uw / uh, 0.02f * uw / 256.0f), "%s: box %.1fx%.1f, units %.0fx%.0f", tag, W(&o.box), H(&o.box), uw, uh);
    }
    {   // the quads of a wide picture: the top screen is the whole upper half of the picture, the touch screen its middle 256 columns
        float q[12 * 4];
        const int n = SimLayout_WideQuads(o.layout, swap, wt, q);
        CHECK(n == (o.layout == SIML_TOP ? 6 : 12), "%s: %d quad vertices", tag, n);
        for (int sc = 0; sc * 6 < n; sc++) {
            const float * v = q + sc * 24;   // 6 vertices x 4
            float xl = v[0], xr = v[8], yb = v[1], yt = v[5], s0 = v[2], s1 = v[10], t0 = v[3], t1 = v[7];
            CHECK(xr > xl && yt > yb && xl >= -1.0001f && xr <= 1.0001f && yb >= -1.0001f && yt <= 1.0001f, "%s: quad %d box", tag, sc);
            if (sc == 0) {
                CHECK(near(s0, 0.0f, 1e-5f) && near(s1, 1.0f, 1e-5f) && near(t0, 0.5f, 1e-5f) && near(t1, 1.0f, 1e-5f), "%s: top uv", tag);
                // the quad's NDC box is the top rectangle (box fractions)
                CHECK(near((xl + 1) * 0.5f, (o.top.x0 - o.box.x0) / W(&o.box), 1e-4f) && near((xr + 1) * 0.5f, (o.top.x1 - o.box.x0) / W(&o.box), 1e-4f), "%s: top quad x", tag);
            } else {
                const float m = (float)(wt - 256) * 0.5f / (float)wt;
                CHECK(near(s0, m, 1e-5f) && near(s1, 1.0f - m, 1e-5f) && near(t0, 0.0f, 1e-5f) && near(t1, 0.5f, 1e-5f), "%s: touch uv %.4f %.4f", tag, s0, s1);
                CHECK(near((xl + 1) * 0.5f, (o.touch.x0 - o.box.x0) / W(&o.box), 1e-4f) && near((1 - yt) * 0.5f, (o.touch.y0 - o.box.y0) / H(&o.box), 1e-4f), "%s: touch quad pos", tag);
            }
        }
    }
    if (wt > 256 && !empty(&o.top)) {   // mirror (a capture effect's frames): the top screen is three quads, the sides flipped copies of the DS's 256 next to them
        float q[24 * 4];
        const int n = SimLayout_WideQuadsM(o.layout, swap, wt, 1, q);
        float q0[12 * 4];
        const int n0 = SimLayout_WideQuads(o.layout, swap, wt, q0);
        CHECK(n == n0 + 12, "%s: mirror %d quad vertices (not %d + 12)", tag, n, n0);
        if (n == n0 + 12) {
            const float m = (float)(wt - 256) * 0.5f / (float)wt;
            const float * l = q, * c = q + 24, * r = q + 48;   // left strip, middle, right strip
            CHECK(near(l[2], 2 * m, 1e-5f) && near(l[10], m, 1e-5f), "%s: mirror left uv %.4f %.4f", tag, l[2], l[10]);
            CHECK(near(r[2], 1 - m, 1e-5f) && near(r[10], 1 - 2 * m, 1e-5f), "%s: mirror right uv %.4f %.4f", tag, r[2], r[10]);
            CHECK(near(c[2], m, 1e-5f) && near(c[10], 1 - m, 1e-5f) && near(l[8], c[0], 1e-6f) && near(c[8], r[0], 1e-6f), "%s: mirror middle", tag);
            // 2 (Wide edges Black and Off): the top screen is the middle quad alone, the strips left black
            float qb[24 * 4];
            const int nb = SimLayout_WideQuadsM(o.layout, swap, wt, 2, qb);
            CHECK(nb == n0, "%s: black sides %d quad vertices (not %d)", tag, nb, n0);
            CHECK(nb == n0 && !memcmp(qb, c, 24 * sizeof(float)) && !memcmp(qb + 24, q0 + 24, (size_t)(n0 - 6) * 4 * sizeof(float)),
                  "%s: black sides: not the middle quad (and the touch screen's)", tag);
        }
    }
    // centred in the area (within a pixel)
    float aw = w - s[0] - s[2], ah = h - bar - s[1] - s[3];
    CHECK(near((o.view.x0 - s[0]) * 2 + W(&o.view), aw, 1.01f), "%s: not centred in x", tag);
    CHECK(near((o.view.y0 - bar - s[1]) * 2 + H(&o.view), ah, 1.01f), "%s: not centred in y", tag);
    // the biggest fit: touching the area in one direction (the fit; not for integer)
    if (!integer) CHECK(near(W(&o.view), aw, 1.01f) || near(H(&o.view), ah, 1.01f), "%s: neither dimension fills the area", tag);
}

// whole pixels at any scale (2026-12): the drawable's pixels per window unit are an iPhone's nativeScale (3, 2; 2.88 on a 12 / 13
// mini, 2.608 on a Plus, 2.34375 and 3.44 under Display Zoom), 1 on Android and the desktops, 1.5 / 2.625 for good measure. Every
// layout's rectangles in a box of whole window units (sim_touch.cpp rounds its box; the desktop's FitW is whole), snapped as the
// present and the touch layer do: each edge on a whole pixel, the touch screen exactly 4n x 3n pixels inside the edge-wise snap (at
// most 5 pixels less on a side: the edges' rounding leaves it up to a pixel off 4:3 either way) and against the top screen, and the rectangles mapped into the viewport as sim_main.cpp ScreenQuads does land on whole pixels again
static int whole(float v) { return fabsf(v - floorf(v + 0.5f)) < 2e-3f; }
static void snap_tests(void) {
    static const float scales[] = {1.0f, 2.0f, 3.0f, 2.88f, 2.608f, 2.34375f, 3.44f, 1.5f, 2.625f};
    static const int wts[] = {256, 342, 448, 600};
    unsigned seed = 12345u;
    int bad = 0, n = 0;
    for (unsigned si = 0; si < sizeof scales / sizeof scales[0]; si++)
        for (int l = 0; l < SIML_COUNT; l++)
            for (int sw = 0; sw < 2; sw++)
                for (unsigned wi = 0; wi < sizeof wts / sizeof wts[0]; wi++)
                    for (int k = 0; k < 60; k++) {
                        const float s = scales[si];
                        seed = seed * 1103515245u + 12345u;
                        const float bx = (float)(seed >> 8 & 255), by = (float)(seed >> 16 & 127), bw = (float)(120 + (seed >> 4 & 1023));
                        float uw, uh;
                        SimLayout_UnitsW(l, sw, wts[wi], &uw, &uh);
                        const SimRect box = {bx, by, bx + bw, by + floorf(bw * uh / uw + 0.5f)};
                        SimRect top, touch;
                        SimLayout_RectsW(l, sw, wts[wi], &box, &top, &touch);
                        const SimRect t = SimLayout_Snap(&top, s, s), u = SimLayout_Snap43(&touch, &t, s, s), e = SimLayout_Snap(&touch, s, s);
                        const SimRect vp = SimLayout_Px(&box, s, s);
                        const float vw = vp.x1 - vp.x0, vh = vp.y1 - vp.y0;
                        n++;
                        int ok = whole(t.x0 * s) && whole(t.y0 * s) && whole(t.x1 * s) && whole(t.y1 * s);
                        // (the quads: the rectangle in the unit box of the viewport, then back to pixels as the rasterizer does)
                        ok = ok && whole(vp.x0 + (t.x0 * s - vp.x0) / vw * vw) && whole(vp.y0 + (t.y1 * s - vp.y0) / vh * vh);
                        if (!empty(&touch)) {
                            const float wp = W(&u) * s, hp = H(&u) * s;
                            ok = ok && whole(u.x0 * s) && whole(u.y0 * s) && whole(wp) && whole(hp) && whole(wp / 4.0f) && near(wp * 3.0f, hp * 4.0f, 0.01f);
                            ok = ok && inside(&u, e.x0, e.y0, e.x1, e.y1) && W(&e) * s - wp < 5.01f && H(&e) * s - hp < 5.01f;
                            ok = ok && whole(vp.y0 + (u.y0 * s - vp.y0) / vh * vh);
                            // against the top screen: stacked's touch screen starts where the top ends (swapped: ends where it starts), big top's
                            // small one and side's touch screen start at the top's right edge, picture in picture keeps the corner
                            if (l == SIML_STACKED) ok = ok && near(sw ? u.y1 : u.y0, sw ? t.y0 : t.y1, 1e-3f);
                            if ((l == SIML_BIG || l == SIML_SIDE) && !sw) ok = ok && near(u.x0, t.x1, 1e-3f);
                            if (l == SIML_PIP) ok = ok && near(u.x1, t.x1, 1e-3f) && near(u.y1, t.y1, 1e-3f);
                        }
                        if (!ok && bad++ < 5) {
                            printf("FAIL snap scale %.5f layout %d swap %d wt %d box %.0f %.0f %.0f %.0f: top %.4f %.4f %.4f %.4f touch %.4f %.4f %.4f %.4f (edge-wise %.4f %.4f %.4f %.4f)\n",
                                   s, l, sw, wts[wi], box.x0, box.y0, box.x1, box.y1, t.x0 * s, t.y0 * s, t.x1 * s, t.y1 * s, u.x0 * s, u.y0 * s, u.x1 * s, u.y1 * s,
                                   e.x0 * s, e.y0 * s, e.x1 * s, e.y1 * s);
                        }
                    }
    CHECK(bad == 0, "snap: %d of %d rectangles not on whole pixels or not 4:3", bad, n);
}

// the layout editor's places (sim_layout.h SimLayout_Place*): the ini value round trip, clamping into the safe area, the free place
// the menu, layout and fast-forward buttons move to (SimLayout_FreeSpot), the touch screen's size limits
static void place_tests(void) {
    SimPlace p, q;
    char buf[400];
    for (int n = 0; n < 2000; n++) {   // round trip: every item set or not, any share
        memset(&p, 0, sizeof p);
        for (int i = 0; i < SIMP_COUNT; i++) {
            if ((n * 7 + i * 3) % 5 == 0) continue;
            p.set |= 1u << i;
            p.x[i] = (float)((n * 37 + i * 1013) % 10001) / 10000.0f;
            p.y[i] = (float)((n * 91 + i * 577) % 10001) / 10000.0f;
        }
        p.size = n % 3 == 0 ? 0.0f : (float)(1 + (n * 13) % 10000) / 10000.0f;
        p.flush = (unsigned)(n % 17) & 15u;   // (2026-12-04: the screen's flush edges, with the layout's size too)
        const int len = SimLayout_PlaceFormat(&p, buf, sizeof buf);
        CHECK(len == (int)strlen(buf) && len < 300, "place format %d: length %d", n, len);   // (TouchPlaceLandscapeStacked= + it < ini.h's 512)
        SimLayout_PlaceParse(buf, &q);
        // (the format's units exactly: a share off by one unit, 1e-4, is a place a point off on a 10000-point side)
        int same = q.set == p.set;
        for (int i = 0; i < SIMP_COUNT && same; i++) {
            if (p.set >> i & 1u) same = lroundf(q.x[i] * 10000.0f) == (n * 37 + i * 1013) % 10001 && lroundf(q.y[i] * 10000.0f) == (n * 91 + i * 577) % 10001;
        }
        if (p.set & 1u) same = same && lroundf(q.size * 10000.0f) == (n % 3 == 0 ? 0 : 1 + (n * 13) % 10000) && q.flush == ((unsigned)(n % 17) & 15u);
        else same = same && q.flush == 0u;
        if (p.set & 1u) {   // (an older build reads the screen's first three numbers alone: the same place and size)
            const char * sc = strstr(buf, "screen:");
            int x = -1, y = -1, z = 0;
            same = same && sc != NULL && sscanf(sc + 7, "%d,%d,%d", &x, &y, &z) >= 2 && x == (n * 37 + 1013 * 0) % 10001 &&
                   z == (n % 3 == 0 ? 0 : 1 + (n * 13) % 10000);
        }
        CHECK(same, "place round trip %d: '%s'", n, buf);
    }
    SimLayout_PlaceParse("screen:abc dpad:1200,3400 face:20000,5 junk l:5000 ff:5000,6000,7000 menu:-1,5", &q);
    CHECK(q.set == (1u << SIMP_DPAD | 1u << SIMP_FF) && near(q.x[SIMP_DPAD], 0.12f, 1e-6f) && q.size == 0.0f, "place parse of bad items: set %x", q.set);
    SimLayout_PlaceParse("", &q);
    CHECK(q.set == 0 && SimLayout_PlaceFormat(&q, buf, sizeof buf) == 0 && buf[0] == 0, "place: empty");
    // (2026-12-02) the touch screen's centre outside the safe area (it may go to the display's edges): kept, and written back the same;
    // the controls' still only 0..10000, and the screen's beyond -10000..20000 skipped
    SimLayout_PlaceParse("screen:-123,10456,4000 dpad:-1,5000 menu:10001,5000", &q);
    CHECK(q.set == 1u && near(q.x[SIMP_SCREEN], -0.0123f, 1e-6f) && near(q.y[SIMP_SCREEN], 1.0456f, 1e-6f), "place: screen outside the safe area: set %x", q.set);
    SimLayout_PlaceFormat(&q, buf, sizeof buf);
    CHECK(strcmp(buf, "screen:-123,10456,4000") == 0, "place: screen outside the safe area written '%s'", buf);
    SimLayout_PlaceParse("screen:8100,7400,0,4", &q);   // (2026-12-04: flush right at the layout's size)
    SimLayout_PlaceFormat(&q, buf, sizeof buf);
    CHECK(q.set == 1u && q.size == 0.0f && q.flush == 4u && strcmp(buf, "screen:8100,7400,0,4") == 0, "place: flush at the layout's size '%s'", buf);
    SimLayout_PlaceParse("screen:8100,7400,4200,0", &q);
    SimLayout_PlaceFormat(&q, buf, sizeof buf);
    CHECK(q.flush == 0u && strcmp(buf, "screen:8100,7400,4200") == 0, "place: no flush edges written as before '%s'", buf);
    SimLayout_PlaceParse("screen:-10001,5000 face:5000,20001", &q);
    CHECK(q.set == 0, "place: screen far outside skipped: set %x", q.set);
    // PlaceIn: the item keeps its size, lies inside the safe area, and sits at the asked centre wherever it fits there
    static const SimRect safes[] = {{62, 0, 894, 419}, {0, 59, 440, 922}, {0, 0, 520, 320}, {0, 0, 320, 520}, {48, 20, 1400, 800}};
    int bad = 0, moved = 0;
    for (unsigned si = 0; si < sizeof safes / sizeof safes[0]; si++) {
        const SimRect * s = &safes[si];
        for (int wi = 1; wi <= 12; wi++)
            for (int fx = -2; fx <= 22; fx++)
                for (int fy = -2; fy <= 22; fy++) {
                    const SimRect r = {0, 0, 22.0f * (float)wi, 17.0f * (float)wi};
                    const float cx = s->x0 + (s->x1 - s->x0) * (float)fx / 20.0f, cy = s->y0 + (s->y1 - s->y0) * (float)fy / 20.0f;
                    const SimRect o = SimLayout_PlaceIn(&r, cx, cy, s);
                    const int fits = cx - W(&r) / 2 >= s->x0 && cx + W(&r) / 2 <= s->x1 && cy - H(&r) / 2 >= s->y0 && cy + H(&r) / 2 <= s->y1;
                    if (!near(W(&o), W(&r), 1e-3f) || !near(H(&o), H(&r), 1e-3f) || !inside(&o, s->x0, s->y0, s->x1, s->y1)) bad++;
                    if (fits && (!near(o.x0 + W(&o) / 2, cx, 1e-3f) || !near(o.y0 + H(&o) / 2, cy, 1e-3f))) bad++;
                    if (!fits) moved++;
                }
    }
    CHECK(bad == 0 && moved > 0, "place in: %d items outside the safe area, off their centre or resized (%d clamped)", bad, moved);
    // PlaceHalf (2026-12): past the sides in `past` by at most half its size (the rest inside on each axis), inside on the others, the
    // asked centre where that allows, its size kept; with no sides, PlaceIn. SnapEdges: an edge within d of the bounds' edge (inside
    // or past) lands on it, the nearer one on an axis where both are, size kept; none moved farther than d; the mask says which
    bad = moved = 0;
    int half = 0, snapped = 0;
    for (unsigned si = 0; si < sizeof safes / sizeof safes[0]; si++) {
        const SimRect * s = &safes[si];
        for (unsigned past = 0; past < 16; past++)
            for (int wi = 2; wi <= 12; wi += 2)
                for (int fx = -12; fx <= 32; fx++)
                    for (int fy = -12; fy <= 32; fy += 2) {
                        const SimRect r = {0, 0, 22.0f * (float)wi, 17.0f * (float)wi};
                        const float w = W(&r), h = H(&r);
                        const float cx = s->x0 + (s->x1 - s->x0) * (float)fx / 20.0f, cy = s->y0 + (s->y1 - s->y0) * (float)fy / 20.0f;
                        const SimRect o = SimLayout_PlaceHalf(&r, cx, cy, s, past);
                        const float lx0 = past & 1u ? s->x0 - w / 2 : s->x0, ly0 = past & 2u ? s->y0 - h / 2 : s->y0;
                        const float lx1 = past & 4u ? s->x1 + w / 2 : s->x1, ly1 = past & 8u ? s->y1 + h / 2 : s->y1;
                        const int fits = cx - w / 2 >= lx0 && cx + w / 2 <= lx1 && cy - h / 2 >= ly0 && cy + h / 2 <= ly1;
                        if (!near(W(&o), w, 1e-3f) || !near(H(&o), h, 1e-3f) || !inside(&o, lx0 - 1e-3f, ly0 - 1e-3f, lx1 + 1e-3f, ly1 + 1e-3f)) bad++;
                        if (w <= s->x1 - s->x0 && h <= s->y1 - s->y0) {   // (at least half of it inside on each axis)
                            const float vx = fminf(o.x1, s->x1) - fmaxf(o.x0, s->x0), vy = fminf(o.y1, s->y1) - fmaxf(o.y0, s->y0);
                            if (vx < w / 2 - 1e-3f || vy < h / 2 - 1e-3f) bad++;
                            if (vx < w - 1e-3f || vy < h - 1e-3f) half++;
                        }
                        if (fits && (!near(o.x0 + w / 2, cx, 1e-3f) || !near(o.y0 + h / 2, cy, 1e-3f))) bad++;
                        if (!fits) moved++;
                        if (past == 0) {
                            const SimRect q = SimLayout_PlaceIn(&r, cx, cy, s);
                            if (!near(q.x0, o.x0, 1e-4f) || !near(q.y0, o.y0, 1e-4f)) bad++;
                        }
                        unsigned m = 99;
                        const SimRect n = SimLayout_SnapEdges(&o, s, 10.0f, 0u, 10.0f, &m);
                        const float dl = o.x0 - s->x0, dr = o.x1 - s->x1, dt = o.y0 - s->y0, db = o.y1 - s->y1;
                        const int wl = fabsf(dl) <= 10.0f && fabsf(dl) <= fabsf(dr), wr = !wl && fabsf(dr) <= 10.0f;
                        const int wt = fabsf(dt) <= 10.0f && fabsf(dt) <= fabsf(db), wb = !wt && fabsf(db) <= 10.0f;
                        const unsigned want = (wl ? 1u : 0u) | (wt ? 2u : 0u) | (wr ? 4u : 0u) | (wb ? 8u : 0u);
                        if (m != want || !near(W(&n), w, 1e-3f) || !near(H(&n), h, 1e-3f) || fabsf(n.x0 - o.x0) > 10.0f + 1e-3f ||
                            fabsf(n.y0 - o.y0) > 10.0f + 1e-3f) bad++;
                        if ((wl && n.x0 != s->x0) || (wr && n.x1 != s->x1) || (wt && n.y0 != s->y0) || (wb && n.y1 != s->y1)) bad++;
                        if (!wl && !wr && n.x0 != o.x0) bad++;
                        if (!wt && !wb && n.y0 != o.y0) bad++;
                        if (want) snapped++;
                    }
    }
    CHECK(bad == 0 && moved > 0 && half > 0 && snapped > 0, "place half / snap edges: %d bad (%d clamped, %d partly past, %d snapped)", bad, moved,
          half, snapped);
    {   // the cases asked for: the Pro Max's display (956 x 440) but the island's inset on the left (62): a 229 x 172 screen dragged
        // past the lower right corner stops half on; 6 points short of it, it snaps flush to both edges; past the left it stops at 62
        const SimRect d = {62, 0, 956, 440}, r = {0, 0, 229, 172};
        SimRect o = SimLayout_PlaceHalf(&r, 2000, 2000, &d, 15u & ~1u);
        CHECK(near(o.x0, 956 - 114.5f, 1e-3f) && near(o.y0, 440 - 86, 1e-3f), "half past the corner: %.1f %.1f", o.x0, o.y0);
        o = SimLayout_PlaceHalf(&r, -500, 200, &d, 15u & ~1u);
        CHECK(near(o.x0, 62, 1e-3f), "the island's side: %.1f", o.x0);
        unsigned m = 0;
        const SimRect a = {956 - 229 - 6, 440 - 172 - 6, 956 - 6, 440 - 6};
        o = SimLayout_SnapEdges(&a, &d, 10, 0u, 10, &m);
        CHECK(m == 12u && o.x1 == 956 && o.y1 == 440, "snap into the corner: %u %.1f %.1f", m, o.x1, o.y1);
        const SimRect b2 = {956 - 229 + 9, 440 - 172 + 9, 956 + 9, 440 + 9};
        o = SimLayout_SnapEdges(&b2, &d, 10, 0u, 10, &m);
        CHECK(m == 12u && o.x1 == 956 && o.y1 == 440, "snap from past the corner: %u %.1f %.1f", m, o.x1, o.y1);
        const SimRect c = {956 - 229 + 11, 200, 956 + 11, 372};
        o = SimLayout_SnapEdges(&c, &d, 10, 0u, 10, &m);
        CHECK(m == 0u && o.x0 == c.x0, "11 points past: no snap (%u)", m);
        const SimRect box = {0, 0, 300, 200}, wl = {3, 50, 295, 120}, wr = {6, 50, 298, 120};   // (within 10 of both sides: the nearer)
        o = SimLayout_SnapEdges(&wl, &box, 10, 0u, 10, &m);
        CHECK(m == 1u && o.x0 == 0, "both sides near, the left nearer: %u %.1f", m, o.x0);
        o = SimLayout_SnapEdges(&wr, &box, 10, 0u, 10, &m);
        CHECK(m == 4u && o.x1 == 300, "both sides near, the right nearer: %u %.1f", m, o.x1);
        // (2026-12-04) the hold: an edge snapped already stays snapped up to 15 points off (a finger resting at 10 does not flip it), a
        // new one still at 10; a finger trembling about 10 points from the right edge snaps once, and leaves past 15
        const SimRect r12 = {956 - 229 - 12, 200, 956 - 12, 372}, r16 = {956 - 229 - 16, 200, 956 - 16, 372};
        o = SimLayout_SnapEdges(&r12, &d, 10, 0u, 15, &m);
        CHECK(m == 0u && o.x0 == r12.x0, "12 points off, not snapped: no snap (%u)", m);
        o = SimLayout_SnapEdges(&r12, &d, 10, 4u, 15, &m);
        CHECK(m == 4u && o.x1 == 956, "12 points off, snapped: held (%u %.1f)", m, o.x1);
        o = SimLayout_SnapEdges(&r16, &d, 10, 4u, 15, &m);
        CHECK(m == 0u && o.x0 == r16.x0, "16 points off, snapped: let go (%u)", m);
        o = SimLayout_SnapEdges(&r12, &d, 10, 1u, 15, &m);
        CHECK(m == 0u, "12 points off the right, the left held: no snap (%u)", m);
        static const float gaps[] = {11, 9.5f, 10.5f, 9.5f, 10.5f, 12, 14.9f, 9, 15.5f, 10.5f, 10};
        static const unsigned masks[] = {0, 4, 4, 4, 4, 4, 4, 4, 0, 0, 4};
        unsigned held = 0;
        int news = 0, wrong = 0;
        for (int k = 0; k < (int)(sizeof gaps / sizeof gaps[0]); k++) {
            const SimRect g = {956 - 229 - gaps[k], 200, 956 - gaps[k], 372};
            o = SimLayout_SnapEdges(&g, &d, 10, held, 15, &m);
            if (m != masks[k] || (m && o.x1 != 956) || (!m && o.x1 != g.x1)) wrong++;
            if (m & ~held) news++;
            held = m;
        }
        CHECK(wrong == 0 && news == 2, "a finger trembling at the threshold: %d wrong, %d new snaps (2)", wrong, news);
        const SimRect h12 = {12, 50, 289, 120};   // (the left held 12 off, the right 11 off and new: the left kept)
        o = SimLayout_SnapEdges(&h12, &box, 10, 1u, 15, &m);
        CHECK(m == 1u && o.x0 == 0, "the left held, the right nearer but past 10: %u %.1f", m, o.x0);
        o = SimLayout_SnapEdges(&h12, &box, 10, 0u, 15, &m);
        CHECK(m == 0u, "neither held, both past 10: %u", m);
        o = SimLayout_SnapEdges(&h12, &box, 10, 0u, 0, &m);   // (a hold under d is d)
        CHECK(m == 0u, "hold 0: %u", m);
    }
    // FreeSpot: as it is when it overlaps nothing; else a place inside the area, the gap off each rectangle, and none on the whole-point
    // grid nearer (all edges are whole points here, so the grid holds every candidate); 0 only when the grid has no free place
    bad = 0;
    int pushed = 0, nofit = 0;
    unsigned seed = 12345;
    for (int t = 0; t < 800; t++) {
        const SimRect s = {0, 0, 100.0f + (float)(t % 5) * 20.0f, 80.0f + (float)(t % 3) * 20.0f};
        SimRect av[6], r, o;
        const int n = 1 + t % 6;
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245u + 12345u;
            const float aw = (float)(10 + (seed >> 8) % 50), ah = (float)(10 + (seed >> 16) % 40);
            seed = seed * 1103515245u + 12345u;
            const float ax = (float)((seed >> 8) % (unsigned)(W(&s) - aw + 1)), ay = (float)((seed >> 16) % (unsigned)(H(&s) - ah + 1));
            av[i] = (SimRect){ax, ay, ax + aw, ay + ah};
        }
        const float w = (float)(16 + (t % 3) * 8), h = (float)(14 + (t % 4) * 6);
        seed = seed * 1103515245u + 12345u;
        r.x0 = (float)((seed >> 8) % (unsigned)(W(&s) - w + 1)); r.y0 = (float)((seed >> 16) % (unsigned)(H(&s) - h + 1));
        r.x1 = r.x0 + w; r.y1 = r.y0 + h;
        const int got = SimLayout_FreeSpot(&r, av, n, &s, 4.0f, &o);
        int over = 0;
        for (int i = 0; i < n; i++) over |= r.x0 < av[i].x1 && av[i].x0 < r.x1 && r.y0 < av[i].y1 && av[i].y0 < r.y1;
        if (!over) {
            if (!got || o.x0 != r.x0 || o.y0 != r.y0 || o.x1 != r.x1 || o.y1 != r.y1) bad++;
            continue;
        }
        float bd = -1.0f;
        for (float y = s.y0; y + h <= s.y1; y += 1.0f)
            for (float x = s.x0; x + w <= s.x1; x += 1.0f) {
                int fr = 1;
                for (int i = 0; i < n && fr; i++) fr = !(x < av[i].x1 + 4 && av[i].x0 - 4 < x + w && y < av[i].y1 + 4 && av[i].y0 - 4 < y + h);
                const float d = (x - r.x0) * (x - r.x0) + (y - r.y0) * (y - r.y0);
                if (fr && (bd < 0 || d < bd)) bd = d;
            }
        if (bd < 0) {
            nofit++;
            if (got) bad++;
            continue;
        }
        int fr = got && near(W(&o), w, 1e-3f) && near(H(&o), h, 1e-3f) && inside(&o, s.x0, s.y0, s.x1, s.y1);
        for (int i = 0; i < n && fr; i++) fr = !(o.x0 < av[i].x1 + 3.99f && av[i].x0 - 3.99f < o.x1 && o.y0 < av[i].y1 + 3.99f && av[i].y0 - 3.99f < o.y1);
        if (!fr || (o.x0 - r.x0) * (o.x0 - r.x0) + (o.y0 - r.y0) * (o.y0 - r.y0) > bd + 1e-3f) bad++;
        pushed++;
    }
    CHECK(bad == 0 && pushed > 100 && nofit > 0, "free spot: %d wrong (%d moved, %d with no room)", bad, pushed, nofit);
    // PlaceTouchH: within [min, max], the max leaving a strip of room beside or under it, growing with the share
    bad = 0;
    for (unsigned si = 0; si < sizeof safes / sizeof safes[0]; si++) {
        const SimRect * s = &safes[si];
        float last = 0;
        for (int k = 0; k <= 100; k++) {
            const float h = SimLayout_PlaceTouchH((float)k / 50.0f, s, 96.0f, 64.0f), w = h * 4.0f / 3.0f;
            if (h < 96.0f - 1e-3f || w > W(s) + 1e-3f || h > H(s) + 1e-3f || h < last - 1e-3f) bad++;
            if (W(s) - w < 64.0f - 1e-3f && H(s) - h < 64.0f - 1e-3f) bad++;
            last = h;
        }
    }
    CHECK(bad == 0, "touch h: %d sizes outside the limits", bad);
}

int main(void) {
    // Effective: only big top has a condition
    CHECK(SimLayout_Effective(SIML_BIG, 1920, 1080) == SIML_BIG, "big top in landscape");
    CHECK(SimLayout_Effective(SIML_BIG, 1080, 2400) == SIML_STACKED, "big top in portrait falls back");
    CHECK(SimLayout_Effective(SIML_BIG, 1000, 1000) == SIML_STACKED, "big top in a square window falls back");
    CHECK(SimLayout_Effective(SIML_TOP, 1080, 2400) == SIML_TOP, "top only stays in portrait");
    CHECK(SimLayout_Effective(SIML_SIDE, 1080, 2400) == SIML_SIDE, "side stays");
    CHECK(SimLayout_Effective(9, 10, 10) == SIML_STACKED && SimLayout_Effective(-1, 10, 10) == SIML_STACKED, "junk layout");
    CHECK(SimLayout_Next(SIML_STACKED) == SIML_BIG && SimLayout_Next(SIML_TOP) == SIML_STACKED &&
          SimLayout_Next(SIML_SIDE) == SIML_STACKED, "the hotkey loop");
    // (2026-12: upright stacked -> top only -> stacked, no corner; a corner or big top found there goes on to top only)
    CHECK(SimLayout_Next(SIML_BIG) == SIML_PIP && SimLayout_Next(SIML_PIP) == SIML_TOP && SimLayout_NextIn(SIML_STACKED, 0) == SIML_TOP &&
          SimLayout_NextIn(SIML_STACKED, 1) == SIML_SIDE && SimLayout_NextIn(SIML_SIDE, 1) == SIML_BIG && SimLayout_NextIn(SIML_SIDE, 0) == SIML_STACKED &&
          SimLayout_NextIn(SIML_TOP, 1) == SIML_STACKED && SimLayout_NextIn(SIML_PIP, 0) == SIML_TOP && SimLayout_NextIn(SIML_TOP, 0) == SIML_STACKED &&
          SimLayout_NextIn(SIML_BIG, 0) == SIML_TOP && SimLayout_NextIn(SIML_BIG, 1) == SIML_PIP && SimLayout_NextIn(SIML_PIP, 1) == SIML_TOP,
          "the layout button's loops");
    for (int l = 0, k = SIML_STACKED; l < 6; l++) {   // (upright, from stacked: never the corner, big top nor side by side)
        k = SimLayout_NextIn(k, 0);
        CHECK(k == SIML_STACKED || k == SIML_TOP, "upright loop step %d: layout %d", l, k);
    }
    {   // (landscape, from stacked: every layout once in five presses, back at stacked; 2026-12: side by side second)
        int k = SIML_STACKED, seen = 0;
        for (int l = 0; l < 5; l++) { k = SimLayout_NextIn(k, 1); seen |= 1 << k; }
        CHECK(k == SIML_STACKED && seen == 31, "landscape loop: back at %d, seen %x", k, seen);
    }
    CHECK(SimLayout_Effective(SIML_PIP, 1080, 2400) == SIML_PIP, "picture in picture stays in portrait");
    {   // the snapped rectangle: each edge on the nearest whole pixel (a box 343 high: big top's small screen began at 171.5); at 2.88
        // pixels a point (a 12 mini) 171.5 is 493.92 pixels: 494, 171.53 points
        SimRect r = {0.4f, 171.5f, 100.49f, 342.6f}, q = SimLayout_Snap(&r, 1.0f, 1.0f);
        CHECK(q.x0 == 0.0f && q.y0 == 172.0f && q.x1 == 100.0f && q.y1 == 343.0f, "snap %.1f %.1f %.1f %.1f", q.x0, q.y0, q.x1, q.y1);
        q = SimLayout_Snap(&r, 2.88f, 2.88f);
        CHECK(near(q.y0 * 2.88f, 494.0f, 1e-3f) && near(q.x1 * 2.88f, 289.0f, 1e-3f), "snap at 2.88: %.4f %.4f", q.y0 * 2.88f, q.x1 * 2.88f);
        const SimRect p = SimLayout_Px(&r, 2.88f, 2.88f);
        CHECK(p.x0 == 1.0f && p.y0 == 494.0f && p.x1 == 289.0f && p.y1 == 987.0f, "px at 2.88: %.0f %.0f %.0f %.0f", p.x0, p.y0, p.x1, p.y1);
    }
    snap_tests();

    static const int sizes[][2] = {{1920, 1080}, {2560, 1080}, {1080, 2400}, {1280, 720}, {512, 768}, {844, 390}, {390, 844},
                                   {1000, 1000}, {300, 200}, {200, 300}, {3440, 1440}, {256, 384}};
    static const float insetsL[4] = {62, 0, 62, 21};   // a landscape phone
    static const float insetsP[4] = {0, 62, 0, 34};    // an upright phone
    for (int l = 0; l < SIML_COUNT; l++)
        for (int sw = 0; sw < 2; sw++)
            for (int in = 0; in < 2; in++)
                for (unsigned i = 0; i < sizeof sizes / sizeof sizes[0]; i++) {
                    const int w = sizes[i][0], h = sizes[i][1];
                    one(l, sw, in, w, h, 0, NULL, 0);
                    one(l, sw, in, w, h, 24, NULL, 0);               // the desktop's menu bar
                    one(l, sw, in, w, h, 0, w > h ? insetsL : insetsP, 0);
                    one(l, sw, in, w, h, 0, NULL, 0.625f * 384);     // the input panel (a stacked box is 384 high)
                }

    // numbers: a 1920x1080 stacked window = 720x1080 box in the middle; the default layout
    SimLayoutOut o;
    SimLayout_Fit(SIML_STACKED, 0, 0, 1920, 1080, 0, NULL, 0, &o);
    CHECK(o.layout == SIML_STACKED && near(W(&o.box), 720, 1) && near(H(&o.box), 1080, 1) && near(o.box.x0, 600, 1), "stacked 1920x1080: box %.0fx%.0f at %.0f", W(&o.box), H(&o.box), o.box.x0);
    CHECK(near(o.top.y0, 0, 0.01f) && near(o.top.y1, 540, 1) && near(o.touch.y0, 540, 1) && near(o.touch.y1, 1080, 1), "stacked: touch is the lower half");
    // top only at 1920x1080: the 4:3 picture fills the height, 1440x1080
    SimLayout_Fit(SIML_TOP, 0, 0, 1920, 1080, 0, NULL, 0, &o);
    CHECK(near(W(&o.top), 1440, 1) && near(H(&o.top), 1080, 1) && empty(&o.touch), "top only 1920x1080: %.0fx%.0f", W(&o.top), H(&o.top));
    // top only in the portrait phone shape: full width, 1080x810
    SimLayout_Fit(SIML_TOP, 0, 0, 1080, 2400, 0, NULL, 0, &o);
    CHECK(near(W(&o.top), 1080, 1) && near(H(&o.top), 810, 1), "top only 1080x2400: %.0fx%.0f", W(&o.top), H(&o.top));
    // 2560x1080 with the large layout: the height decides (2.8125 per DS pixel); the 4:3 top is 1440x1080 and the small one 720x540
    SimLayout_Fit(SIML_BIG, 0, 0, 2560, 1080, 0, NULL, 0, &o);
    CHECK(o.layout == SIML_BIG && near(W(&o.top), 1440, 1) && near(H(&o.top), 1080, 1), "big top 2560x1080: top %.0fx%.0f", W(&o.top), H(&o.top));
    CHECK(near(W(&o.touch), 720, 1) && near(o.touch.y1, 1080, 1) && near(o.touch.x1, o.box.x1, 0.01f), "big top: touch %.0fx%.0f bottom right", W(&o.touch), H(&o.touch));
    // big top in portrait is stacked
    SimLayout_Fit(SIML_BIG, 0, 0, 1080, 2400, 0, NULL, 0, &o);
    CHECK(o.layout == SIML_STACKED && near(W(&o.top), 1080, 1), "big top 1080x2400 falls back to stacked");
    // swap in big top: the touch screen is the big one
    SimLayout_Fit(SIML_BIG, 1, 0, 2560, 1080, 0, NULL, 0, &o);
    CHECK(near(W(&o.touch), 1440, 1) && near(W(&o.top), 720, 1) && near(o.top.y1, 1080, 1), "swapped big top");
    // integer scale: 1920x1080 stacked -> 2x of 256x384 = 512x768 (1x1080/384 = 2.8 -> 2)
    SimLayout_Fit(SIML_STACKED, 0, 1, 1920, 1080, 0, NULL, 0, &o);
    CHECK(near(o.scale, 2, 0.001f) && near(W(&o.box), 512, 0.01f) && near(H(&o.box), 768, 0.01f), "integer 2x");
    // a window under 1x falls back to the fit
    SimLayout_Fit(SIML_STACKED, 0, 1, 128, 192, 0, NULL, 0, &o);
    CHECK(near(o.scale, 0.5f, 0.001f), "under 1x: fit");
    // a safe area narrows the picture and keeps it out of the notch
    {
        const float s[4] = {62, 0, 62, 21};
        SimLayout_Fit(SIML_TOP, 0, 0, 844, 390, 0, s, 0, &o);
        CHECK(near(H(&o.top), 369, 1) && o.top.x0 >= 62 && o.top.x1 <= 844 - 62, "safe area: top %.0f..%.0f x %.0f", o.top.x0, o.top.x1, H(&o.top));
    }

    // touch mapping
    SimLayout_Fit(SIML_STACKED, 0, 0, 1920, 1080, 0, NULL, 0, &o);
    int x = -1, y = -1;
    CHECK(SimLayout_TouchAt(&o.touch, o.touch.x0 + 0.5f, o.touch.y0 + 0.5f, &x, &y) && x == 0 && y == 0, "corner 0,0: %d,%d", x, y);
    CHECK(SimLayout_TouchAt(&o.touch, o.touch.x1 - 0.5f, o.touch.y1 - 0.5f, &x, &y) && x == 255 && y == 191, "corner 255,191: %d,%d", x, y);
    CHECK(SimLayout_TouchAt(&o.touch, (o.touch.x0 + o.touch.x1) / 2, (o.touch.y0 + o.touch.y1) / 2, &x, &y) && near(x, 128, 1) && near(y, 96, 1), "centre %d,%d", x, y);
    CHECK(!SimLayout_TouchAt(&o.touch, o.top.x0 + 10, o.top.y0 + 10, &x, &y), "a touch on the top screen is not a touch");
    CHECK(!SimLayout_TouchAt(&o.touch, 10, 10, &x, &y), "a touch outside the picture is not a touch");
    CHECK(SimLayout_TouchClamp(&o.touch, o.touch.x1 + 50, o.touch.y0 - 50, &x, &y) && x == 255 && y == 0, "clamp %d,%d", x, y);
    SimLayout_Fit(SIML_TOP, 0, 0, 1920, 1080, 0, NULL, 0, &o);
    CHECK(!SimLayout_TouchAt(&o.touch, 960, 540, &x, &y), "top only: no touch anywhere");
    CHECK(!SimLayout_TouchClamp(&o.touch, 960, 540, &x, &y), "top only: no clamped touch");
    SimLayout_Fit(SIML_BIG, 0, 0, 2560, 1080, 0, NULL, 0, &o);
    CHECK(!SimLayout_TouchAt(&o.touch, o.top.x0 + 100, o.top.y0 + 100, &x, &y), "big top: the big screen takes no touch");
    CHECK(SimLayout_TouchAt(&o.touch, o.touch.x1 - 1, o.touch.y1 - 1, &x, &y) && x == 255 && y == 191, "big top: the small screen's corner %d,%d", x, y);
    CHECK(SimLayout_TouchAt(&o.touch, o.touch.x0 + 1, o.touch.y0 + 1, &x, &y) && x == 0 && y == 0, "big top: the small screen's origin %d,%d", x, y);
    // the DS's touch point in every layout round-trips: window point of DS (100, 50) maps back to it
    for (int l = 0; l < SIML_COUNT; l++)
        for (int sw = 0; sw < 2; sw++) {
            SimLayout_Fit(l, sw, 0, 1920, 1080, 20, NULL, 0, &o);
            if (empty(&o.touch)) continue;
            float px = o.touch.x0 + (100.5f / 256.0f) * W(&o.touch), py = o.touch.y0 + (50.5f / 192.0f) * H(&o.touch);
            CHECK(SimLayout_TouchAt(&o.touch, px, py, &x, &y) && x == 100 && y == 50, "layout %d swap %d round trip: %d,%d", l, sw, x, y);
        }
    // widescreen (wt > 256): every layout x swap x aspect x integer scale, top widths for 16:9, 16:10, 21:9, 32:9 and the cap
    {
        static const int wts[] = {256, 306, 340, 358, 408, 448, 576, 688};
        static const int wins[][2] = {{1920, 1080}, {1280, 800}, {1024, 768}, {2560, 1080}, {3440, 1440}, {5120, 1440}, {1080, 2400}, {844, 390}, {600, 600}};
        for (unsigned wi = 0; wi < sizeof wts / sizeof wts[0]; wi++)
            for (int l = 0; l < SIML_COUNT; l++)
                for (int sw = 0; sw < 2; sw++)
                    for (int integer = 0; integer < 2; integer++)
                        for (unsigned k = 0; k < sizeof wins / sizeof wins[0]; k++) {
                            onew(wts[wi], l, sw, integer, wins[k][0], wins[k][1], 0, NULL, 0);
                            onew(wts[wi], l, sw, integer, wins[k][0], wins[k][1], 24, NULL, (l == SIML_TOP ? 0 : 120));
                        }
        // the touch mapping is exact: at an integer scale (the window is the box x scale) every DS touch pixel's centre maps to itself,
        // and the pixel edges map to the neighbours; wide tops too
        for (unsigned wi = 0; wi < sizeof wts / sizeof wts[0]; wi++)
            for (int l = 0; l < SIML_COUNT; l++)
                for (int sw = 0; sw < 2; sw++)
                    for (int sc = 1; sc <= 3; sc++) {
                        float uw, uh;
                        SimLayout_UnitsW(l, sw, wts[wi], &uw, &uh);
                        SimLayoutOut o;
                        SimLayout_FitW(l, sw, wts[wi], 1, (int)(uw * sc), (int)(uh * sc), 0, NULL, 0, &o);
                        if (empty(&o.touch)) continue;
                        CHECK(near(o.scale, (float)sc, 0.001f), "exact fit wt %d layout %d scale %d: %.3f", wts[wi], l, sc, o.scale);
                        int bad = 0;
                        for (int j = 0; j < 192; j++)
                            for (int i = 0; i < 256; i++) {
                                int x = -1, y = -1;
                                const float k = (l == SIML_BIG && sw) ? 2.0f * o.scale : l == SIML_PIP ? SIML_PIP_SCALE * o.scale : o.scale;   // (the swapped big top: the touch screen is the big one)
                                const float px = o.touch.x0 + ((float)i + 0.5f) * k, py = o.touch.y0 + ((float)j + 0.5f) * k;
                                if (!SimLayout_TouchAt(&o.touch, px, py, &x, &y) || x != i || y != j) bad++;
                            }
                        CHECK(bad == 0, "touch map wt %d layout %d swap %d scale %d: %d pixels wrong", wts[wi], l, sw, sc, bad);
                        const float ks = (l == SIML_BIG && sw) ? 2.0f : l == SIML_PIP ? SIML_PIP_SCALE : 1.0f;
                        CHECK(near(W(&o.touch), 256.0f * sc * ks, 0.01f) && near(H(&o.touch), 192.0f * sc * ks, 0.01f), "touch rect size wt %d layout %d", wts[wi], l);
                        // the touch screen's rectangle is the DS's bottom screen: a wide top never changes its size
                    }
        // WideFor: the top width that fills an area of an aspect (stacked 16:9 area = 340.7 wide top)
        for (int l = 0; l < SIML_COUNT; l++)
            for (int sw = 0; sw < 2; sw++) {
                static const float asps[] = {16.0f / 9.0f, 16.0f / 10.0f, 21.0f / 9.0f, 32.0f / 9.0f, 3.0f, 4.0f / 3.0f};
                for (unsigned a = 0; a < sizeof asps / sizeof asps[0]; a++) {
                    const float wf = SimLayout_WideFor(l, sw, asps[a]);
                    float uw, uh;
                    SimLayout_UnitsW(l, sw, (int)(wf + 0.5f), &uw, &uh);
                    CHECK(wf >= 256.0f, "WideFor below 256");
                    if (wf > 258.0f) CHECK(near(uw / uh, asps[a], 0.02f), "WideFor layout %d swap %d aspect %.3f: box aspect %.3f (wt %.1f)", l, sw, asps[a], uw / uh, wf);
                }
            }
        CHECK(near(SimLayout_WideFor(SIML_STACKED, 0, 16.0f / 9.0f), 682.67f, 0.5f), "stacked 16:9 area -> a 683 wide top (the 2 screens at 16:9)");
    }
    place_tests();
    printf("layout_test: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
