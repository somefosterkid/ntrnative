// Host test of libntr's geometry-command processor (sim_g3_CommandProcessor.cpp, g3_handler.cpp): random command lists
// (matrix ops, tests, light / colour / shininess registers, vertices) are run through SIM_HandleG3Command, and after each
// one the game-visible state, the G3 register block (GXSTAT, the position / vector / box test results, the clip and
// vector matrix registers: s_ioreg9 0x400..0x6FF), is hashed and printed. port/tests/run_g3_equiv_test.sh builds this
// against the tree's processor and against an older one and compares the two outputs: they must be identical.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <nitro/fx/fx.h>
#include <nitro/gx/g3.h>
#include <nitro/hw/X86/ioreg.h>
#include <simulator/drawmsg.h>
#include <simulator/ioreg_map.h>

// the caught-up clip matrix register, as G3X_GetClipMtx asks for it (absent in a processor that computes it eagerly)
extern "C" void SIM_G3SyncClip(void) __attribute__((weak));

static unsigned long long sRng = 88172645463325252ULL;
static unsigned rnd(void) {
    sRng ^= sRng << 13;
    sRng ^= sRng >> 7;
    sRng ^= sRng << 17;
    return (unsigned)(sRng >> 11);
}

struct Op { unsigned char code, params; };
// GBATEK's geometry commands (without the ones that draw, swap or load textures: no GL here)
static const Op kOps[] = {
    {0x00, 0}, {0x10, 1}, {0x11, 0}, {0x12, 1}, {0x13, 1}, {0x14, 1}, {0x15, 0}, {0x16, 16}, {0x17, 12}, {0x18, 16},
    {0x19, 12}, {0x1A, 9}, {0x1B, 3}, {0x1C, 3}, {0x20, 1}, {0x21, 1}, {0x22, 1}, {0x23, 2}, {0x24, 1}, {0x25, 1},
    {0x26, 1}, {0x27, 1}, {0x28, 1}, {0x30, 1}, {0x31, 1}, {0x32, 1}, {0x33, 1}, {0x34, 32}, {0x40, 1}, {0x41, 0},
    {0x70, 3}, {0x71, 2}, {0x72, 1},
};

static unsigned smallMtxParam(void) {
    // mostly small fixed-point values so products stay in range, sometimes anything
    unsigned r = rnd();
    if ((r & 15) == 0) return rnd() ^ (rnd() << 16);
    return (unsigned)((int)(rnd() % 0x3000) - 0x1800);
}

static unsigned long long fnv(const unsigned char *p, int n) {
    unsigned long long h = 1469598103934665603ULL;
    for (int i = 0; i < n; i++) h = (h ^ p[i]) * 1099511628211ULL;
    return h;
}

int main(int argc, char **argv) {
    int lists = argc > 1 ? atoi(argv[1]) : 3000;
    if (argc > 2) sRng ^= (unsigned long long)atoll(argv[2]) * 0x9E3779B97F4A7C15ULL;
    for (int n = 0; n < lists; n++) {
        unsigned words[4 * 64 * 40];
        int nw = 0, nOps = 4 * (1 + (int)(rnd() % 24));
        for (int i = 0; i < nOps; i += 4) {
            int cmdAt = nw++;
            unsigned cw = 0;
            unsigned pw[4 * 33], np = 0;
            // push and pop only as a pair around two other commands (a pushed stack that is not popped overflows the
            // simulator's 32 entries; the matrix mode stays the same in between)
            bool pair = rnd() % 5 == 0;
            for (int k = 0; k < 4; k++) {
                Op o;
                do {
                    o = kOps[rnd() % (sizeof(kOps) / sizeof(kOps[0]))];
                    if (pair && (k == 0 || k == 3)) o = kOps[k == 0 ? 2 : 3];
                } while ((o.code == 0x11 || o.code == 0x12) && !(pair && (k == 0 || k == 3)) ||
                         (pair && k > 0 && k < 3 && o.code == 0x10));
                cw |= (unsigned)o.code << (8 * k);
                for (int j = 0; j < o.params; j++) {
                    unsigned v;
                    switch (o.code) {
                    case 0x10: v = rnd() & 3; break;               // mode
                    case 0x12: v = 1; break;                       // pop 1
                    case 0x13: case 0x14: v = rnd() % 31; break;   // store / restore slot
                    case 0x40: v = rnd() & 3; break;               // begin
                    case 0x34: v = rnd(); break;
                    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
                        v = smallMtxParam(); break;
                    default: v = rnd(); if ((rnd() & 3) == 0) v &= 0x00FF00FF; break;
                    }
                    pw[np++] = v;
                }
            }
            words[cmdAt] = cw;
            memcpy(&words[nw], pw, np * 4);
            nw += np;
        }
        draw_msg_t msg;
        memset(&msg, 0, sizeof msg);
        msg.type = DRAW_CMD_G3_CMD_LIST;
        msg.size = nw * 4;
        msg.data.ptr = malloc(msg.size);   // the handler frees it
        memcpy(msg.data.ptr, words, msg.size);
        SIM_HandleG3Command(&msg);
        if (SIM_G3SyncClip) SIM_G3SyncClip();
        printf("L %d %016llx\n", n, fnv(s_ioreg9 + 0x400, 0x300));
    }
    printf("done %d lists\n", lists);
    return 0;
}
