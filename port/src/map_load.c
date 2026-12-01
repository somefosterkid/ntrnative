// The field's map blocks, loaded in the frame the game asks for them, and a check that the ground in view is loaded
// (docs/speed-options.md, "Map loading at the faster speeds").
//
// The games keep a small window of map blocks around the player (Black, White, Black 2, White 2: 2x2 blocks of 32x32 tiles,
// field_g3d_mapper.c; Platinum, HeartGold, SoulSilver: 2x2 maps of 32x32 tiles, land_data.c) and load the next ones while
// the player walks: the DS reads a block 2 KB a loader call (Gen 5, two calls a game frame: about 22 V-blanks for a 45 KB
// block) or 56 KB a task tick then binds its model (Gen 4), so the next block is still loading when the faster port
// speeds (Run 4x) bring it into view: the clear colour shows where its ground belongs. With the switch on, the game
// loads a block in the frame it asks for it, by its own all-at-once path (Gen 5: FieldChunk_LoadFullSync, which map
// start uses), and holds what the game logic reads of it (the terrain: tile attributes, heights) until the call the
// DS's spread-out load would have made it ready, so the game plays the same frames; only the picture has the block sooner.
//
// BWPORT_MAPLOAD_SYNC=0   the DS's spread-out load, as before (default 1: all at once, the logic's view held to the DS's;
//                         2, the A/B's control, Gen 5 only: all at once with nothing held, so the logic sees the block
//                         early: the A/B must find a difference there).
// BWPORT_MAPLOAD_CHECK=1  "bwport: mapload miss f<V-blank> <game> blk <x>,<z> <why> px <x0>-<x1>,<y0>-<y1>" on stderr for each
//                         map block (a real block of the map, in the window or not) whose ground square, at the player's
//                         height, is in the 3D view while its model is not loaded; <why> is "loading" (in the window, its
//                         load not done) or "outside" (not in the window); px is the screen box (DS pixels, 256x192) of the
//                         part in view. =2 adds "bwport: mapload view f<V-blank> <game> ..." each time the view's ground
//                         footprint or the window moves: the footprint's corners and the window's edges in tiles from the
//                         player (x right, z down), for the window-size numbers of docs/speed-options.md, and each
//                         block's margin as it comes into view (Margin below: "enter ... drawn N before", or "not
//                         drawn" and then "drawn ... late N", in V-blanks).
//                         Gen 5 also: "bwport: mapload read f<V-blank> gen5 <what> map <id> tile <x>,<z> <kind>" for each
//                         read the game logic makes of a block the DS has not finished (what: terrain, ready (the
//                         terrain-ready check, tile -1,-1), prop (a prop search's box holds one of its props); kind:
//                         held (unready, as on the DS), early (SYNC=2: what the DS did not have yet), loading (SYNC=0:
//                         the DS's own read)). Repeats of a line within a V-blank are left out.
// BWPORT_MAPLOAD_ASPECT=R the check's view R wide to 1 high (default 4:3, the DS's): 1.778 asks what a 16:9 view of the same
//                         height would show, without changing the picture.
// Every platform: this is plain C over the game's own matrices; nothing here draws.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int sSync = -1, sCheck = -1;
static double sAspect = 0;

int PortMapLoad_Sync(void) {
    if (sSync < 0) {
        const char *e = getenv("BWPORT_MAPLOAD_SYNC");
        sSync = e == NULL ? 1 : e[0] == '0' ? 0 : e[0] == '2' ? 2 : 1;
    }
    return sSync;
}

// How many loader calls the DS's streamed read takes from the request to the call that makes the block's terrain
// ready (Gen 5: the first call reads one step, each later call one more; the call that finds the rest within one step
// reads it and sets terrainLoadDone): max(2, ceil(total / step))
int PortMapLoad_DsCalls(unsigned total, unsigned step) {
    unsigned n;

    if (step == 0) {
        return 2;
    }
    n = (total + step - 1) / step;
    return n < 2 ? 2 : (int)n;
}

// The host clock in nanoseconds, and with BWPORT_MAPLOAD_CHECK a line for each block loaded at once: "bwport: mapload load
// f<V-blank> <game> map <id> size <bytes> ds-calls <n> host-us <time>" (ds-calls: the loader calls the DS's read takes, the
// logic's hold; host-us: this load's own time on the game thread, in microseconds)
unsigned long long PortMapLoad_Clock(void) {
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);
    return (unsigned long long)t.tv_sec * 1000000000ull + (unsigned long long)t.tv_nsec;
}

int PortMapLoad_CheckOn(void);

void PortMapLoad_LogLoad(const char *game, unsigned frame, unsigned id, unsigned size, int calls, unsigned long long t0) {
    if (PortMapLoad_CheckOn()) {
        fprintf(stderr, "bwport: mapload load f%u %s map %u size %u ds-calls %d host-us %.1f\n", frame, game, id, size, calls,
                (PortMapLoad_Clock() - t0) / 1000.0);
    }
}

// Gen 5's load line, with the block's kind (its file's magic: GC, NG, WB, RD) and the DS's call its props are linked in
// (props-call, 0: none)
void PortMapLoad_LogLoad5(unsigned frame, unsigned id, unsigned size, int calls, unsigned kind, int propCalls,
                          unsigned long long t0) {
    if (PortMapLoad_CheckOn()) {
        fprintf(stderr, "bwport: mapload load f%u gen5 map %u size %u ds-calls %d kind %c%c props-call %d host-us %.1f\n",
                frame, id, size, calls, (int)(kind & 0xff), (int)(kind >> 8 & 0xff), propCalls,
                (PortMapLoad_Clock() - t0) / 1000.0);
    }
}

void PortMapLoad_LogHeld(const char *game, unsigned frame, const char *what, unsigned id, int x, int z, int kind) {
    static const char *const kKinds[3] = {"held", "early", "loading"};
    static unsigned lastFrame, lastId;
    static const char *lastWhat;
    static int lastX, lastZ, lastKind = -1;

    if (!PortMapLoad_CheckOn() || kind < 0 || kind > 2) {
        return;
    }
    if (frame == lastFrame && what == lastWhat && id == lastId && x == lastX && z == lastZ && kind == lastKind) {
        return;
    }
    lastFrame = frame, lastWhat = what, lastId = id, lastX = x, lastZ = z, lastKind = kind;
    fprintf(stderr, "bwport: mapload read f%u %s %s map %u tile %d,%d %s\n", frame, game, what, id, x, z, kKinds[kind]);
}

// Gen 5's prop holders, each frame they change (field_buildmodel.c's PortProps_LogState)
void PortMapLoad_LogProps(const char *game, unsigned frame, unsigned n, unsigned hash) {
    if (PortMapLoad_CheckOn()) {
        fprintf(stderr, "bwport: mapload props f%u %s n %u hash %08x\n", frame, game, n, hash);
    }
}

// =2: a block's buffer size (Gen 5: the map type's chunkBufferSize), each time it changes
void PortMapLoad_LogBuffer(const char *game, unsigned size) {
    static unsigned last;

    if (PortMapLoad_CheckOn() >= 2 && size != last) {
        last = size;
        fprintf(stderr, "bwport: mapload buffer %s %u\n", game, size);
    }
}

int PortMapLoad_CheckOn(void) {
    if (sCheck < 0) {
        const char *e = getenv("BWPORT_MAPLOAD_CHECK");
        const char *a = getenv("BWPORT_MAPLOAD_ASPECT");
        sCheck = e != NULL ? atoi(e) : 0;
        sAspect = a != NULL ? atof(a) : 0;
        if (!(sAspect > 0.1 && sAspect < 10)) {
            sAspect = 4.0 / 3.0;
        }
    }
    return sCheck;
}

// The frame's view: world -> clip = [x y z 1] * camera (4x3, fx32) * projection (4x4, fx32), the DS's row vectors
static double sM[4][4];
static double sPx, sPy, sPz;
static unsigned sFrame;
static const char *sGame;

void PortMapLoad_CheckBegin(const char *game, unsigned frame, const int *cam43, const int *proj44, int px, int py, int pz) {
    double c[4][4], p[4][4];
    int i, j, k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            c[i][j] = cam43[i * 3 + j] / 4096.0;
        }
        c[i][3] = i == 3 ? 1 : 0;
        for (j = 0; j < 4; j++) {
            p[i][j] = proj44[i * 4 + j] / 4096.0;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            double s = 0;
            for (k = 0; k < 4; k++) {
                s += c[i][k] * p[k][j];
            }
            sM[i][j] = s;
        }
    }
    sGame = game;
    sFrame = frame;
    sPx = px / 4096.0;
    sPy = py / 4096.0;
    sPz = pz / 4096.0;
}

typedef struct { double v[4]; } Clip;

static Clip ToClip(double x, double y, double z) {
    Clip o;
    int j;

    for (j = 0; j < 4; j++) {
        o.v[j] = x * sM[0][j] + y * sM[1][j] + z * sM[2][j] + sM[3][j];
    }
    return o;
}

// The plane's distance: >= 0 inside. Planes 0-5: x >= -a w, x <= a w, y >= -w, y <= w, z >= -w, z <= w
static double PlaneDist(const Clip *c, int plane, double a) {
    switch (plane) {
    case 0: return c->v[0] + a * c->v[3];
    case 1: return a * c->v[3] - c->v[0];
    case 2: return c->v[1] + c->v[3];
    case 3: return c->v[3] - c->v[1];
    case 4: return c->v[2] + c->v[3];
    default: return c->v[3] - c->v[2];
    }
}

// The square x0..x1, z0..z1 (world units) at the player's height clipped to the view (Sutherland-Hodgman): its screen
// box in DS pixels; FALSE when no part of it is in view
static int SquareInView(double x0, double z0, double x1, double z1, int box[4]) {
    Clip a[16], b[16];
    int n = 4, plane, i;
    double asp = sAspect / (4.0 / 3.0), minx = 1e9, maxx = -1e9, miny = 1e9, maxy = -1e9;

    a[0] = ToClip(x0, sPy, z0);
    a[1] = ToClip(x1, sPy, z0);
    a[2] = ToClip(x1, sPy, z1);
    a[3] = ToClip(x0, sPy, z1);
    for (plane = 0; plane < 6 && n > 0; plane++) {
        int m = 0;
        for (i = 0; i < n; i++) {
            const Clip *p = &a[i], *q = &a[(i + 1) % n];
            double dp = PlaneDist(p, plane, asp), dq = PlaneDist(q, plane, asp);
            if (dp >= 0) {
                b[m++] = *p;
            }
            if ((dp >= 0) != (dq >= 0) && m < 16) {
                double t = dp / (dp - dq);
                int j;
                for (j = 0; j < 4; j++) {
                    b[m].v[j] = p->v[j] + t * (q->v[j] - p->v[j]);
                }
                m++;
            }
        }
        memcpy(a, b, sizeof(Clip) * m);
        n = m;
    }
    if (n < 3) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        double w = a[i].v[3] > 1e-9 ? a[i].v[3] : 1e-9;
        double sx = (a[i].v[0] / (w * asp) + 1) * 128, sy = (1 - a[i].v[1] / w) * 96;
        if (sx < minx) minx = sx;
        if (sx > maxx) maxx = sx;
        if (sy < miny) miny = sy;
        if (sy > maxy) maxy = sy;
    }
    // a sliver along an edge (under a pixel) is no hole
    if (maxx - minx < 1 || maxy - miny < 1) {
        return 0;
    }
    box[0] = (int)floor(minx);
    box[1] = (int)ceil(maxx);
    box[2] = (int)floor(miny);
    box[3] = (int)ceil(maxy);
    return 1;
}

// =2: each block's margin, the V-blanks between its model being drawn and its ground coming into view ("enter ... drawn N
// before"; "enter ... not drawn" then "drawn ... late N" when it comes into view first). A block is the window's for as
// long as the check sees it in its 5x5 around the player; a gap of more than half a second between checks (a map change)
// forgets them all
static struct {
    int bx, bz, used, state, inView;
    unsigned drawnAt, enterAt, seenAt;
} sBlk[32];
static unsigned sLastCheck;

static void Margin(int bx, int bz, int state, int inView) {
    int i, slot = -1;

    if (sFrame - sLastCheck > 30) {
        memset(sBlk, 0, sizeof(sBlk));
    }
    // (a block seen again after it left the 5x5 starts over: first seen)
    sLastCheck = sFrame;
    for (i = 0; i < 32; i++) {
        if (sBlk[i].used && sBlk[i].bx == bx && sBlk[i].bz == bz) {
            slot = i;
            break;
        }
        if (slot < 0 && (!sBlk[i].used || sFrame - sBlk[i].seenAt > 8)) {
            slot = i;   // free, or left the 5x5 around the player
        }
    }
    if (slot < 0) {
        return;
    }
    if (!sBlk[slot].used || sBlk[slot].bx != bx || sBlk[slot].bz != bz) {
        // first seen: drawn already counts as drawn long ago (map start's load), not as a margin
        sBlk[slot].used = 1;
        sBlk[slot].bx = bx;
        sBlk[slot].bz = bz;
        sBlk[slot].state = state;
        sBlk[slot].inView = inView;
        sBlk[slot].drawnAt = state == 0 ? 0 : ~0u;
        sBlk[slot].enterAt = sFrame;
        sBlk[slot].seenAt = sFrame;
        return;
    }
    sBlk[slot].seenAt = sFrame;
    if (state == 0 && sBlk[slot].state != 0) {
        sBlk[slot].drawnAt = sFrame;
        if (sBlk[slot].inView && inView) {
            fprintf(stderr, "bwport: mapload drawn f%u %s blk %d,%d late %u\n", sFrame, sGame, bx, bz, sFrame - sBlk[slot].enterAt);
        }
    } else if (state != 0) {
        sBlk[slot].drawnAt = ~0u;
    }
    if (inView && !sBlk[slot].inView) {
        sBlk[slot].enterAt = sFrame;
        if (state != 0) {
            fprintf(stderr, "bwport: mapload enter f%u %s blk %d,%d not drawn\n", sFrame, sGame, bx, bz);
        } else if (sBlk[slot].drawnAt != 0) {
            fprintf(stderr, "bwport: mapload enter f%u %s blk %d,%d drawn %u before\n", sFrame, sGame, bx, bz, sFrame - sBlk[slot].drawnAt);
        }
    }
    sBlk[slot].state = state;
    sBlk[slot].inView = inView;
}

// A map block x0..x1, z0..z1 (fx32 world units) at the frame's view: state 0 = its model is drawn, 1 = in the window
// and loading, 2 = not in the window. Logs a miss when it is not drawn and some of its ground is in view; returns
// whether it is in view
int PortMapLoad_CheckBlock(int bx, int bz, int x0, int z0, int x1, int z1, int state) {
    int box[4], inView = SquareInView(x0 / 4096.0, z0 / 4096.0, x1 / 4096.0, z1 / 4096.0, box);

    if (sCheck >= 2) {
        Margin(bx, bz, state, inView);
    }
    if (!inView) {
        return 0;
    }
    if (state != 0) {
        fprintf(stderr, "bwport: mapload miss f%u %s blk %d,%d %s px %d-%d,%d-%d\n", sFrame, sGame, bx, bz,
                state == 1 ? "loading" : "outside", box[0], box[1], box[2], box[3]);
    }
    return 1;
}

// =2: the view's ground footprint at the player's height (the screen's corners cast on the plane y = the player's) and the
// window's edges, in tiles (tile = its size in world units) from the player, each time one of them moves by a tenth of a tile
static double sLast[12];

static int Unproject(double nx, double ny, double out[2]) {
    // solve [x y z 1] * M = (nx w, ny w, *, w) for the point on y = sPy: two equations in x, z, w
    // x M0j + sPy M1j + z M2j + M3j = c_j, with c0 = nx w, c1 = ny w, c3 = w
    double a[3][4];
    int col[3] = {0, 1, 3}, r, i, k;
    double t[3] = {nx, ny, 1};

    for (r = 0; r < 3; r++) {
        int j = col[r];
        a[r][0] = sM[0][j];
        a[r][1] = sM[2][j];
        a[r][2] = -t[r];
        a[r][3] = -(sPy * sM[1][j] + sM[3][j]);
    }
    for (i = 0; i < 3; i++) {
        int piv = i;
        for (k = i + 1; k < 3; k++) {
            if (fabs(a[k][i]) > fabs(a[piv][i])) piv = k;
        }
        if (fabs(a[piv][i]) < 1e-12) {
            return 0;
        }
        if (piv != i) {
            for (k = 0; k < 4; k++) {
                double s = a[i][k]; a[i][k] = a[piv][k]; a[piv][k] = s;
            }
        }
        for (k = 0; k < 3; k++) {
            if (k != i) {
                double f = a[k][i] / a[i][i];
                int m;
                for (m = i; m < 4; m++) {
                    a[k][m] -= f * a[i][m];
                }
            }
        }
    }
    if (a[2][3] / a[2][2] <= 0) {   // w <= 0: the corner looks above the horizon
        return 0;
    }
    out[0] = a[0][3] / a[0][0];
    out[1] = a[1][3] / a[1][1];
    return 1;
}

void PortMapLoad_CheckView(int wx0, int wz0, int wx1, int wz1, int tile) {
    static const double corner[4][2] = {{-1, 1}, {1, 1}, {-1, -1}, {1, -1}};   // top-left, top-right, bottom-left, bottom-right
    double now[12], t = tile / 4096.0, asp = sAspect / (4.0 / 3.0);
    int i, moved = 0;

    if (sCheck < 2 || t <= 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        double p[2];
        if (Unproject(corner[i][0] * asp, corner[i][1], p)) {
            now[i * 2] = (p[0] - sPx) / t;
            now[i * 2 + 1] = (p[1] - sPz) / t;
        } else {
            now[i * 2] = now[i * 2 + 1] = 999;
        }
    }
    now[8] = (wx0 / 4096.0 - sPx) / t;
    now[9] = (wx1 / 4096.0 - sPx) / t;
    now[10] = (wz0 / 4096.0 - sPz) / t;
    now[11] = (wz1 / 4096.0 - sPz) / t;
    for (i = 0; i < 12; i++) {
        if (fabs(now[i] - sLast[i]) >= 0.1) {
            moved = 1;
        }
    }
    if (!moved) {
        return;
    }
    memcpy(sLast, now, sizeof(now));
    fprintf(stderr, "bwport: mapload view f%u %s aspect %.3f tl %.1f,%.1f tr %.1f,%.1f bl %.1f,%.1f br %.1f,%.1f win x %.1f..%.1f z %.1f..%.1f\n",
            sFrame, sGame, sAspect, now[0], now[1], now[2], now[3], now[4], now[5], now[6], now[7], now[8], now[9], now[10], now[11]);
}
