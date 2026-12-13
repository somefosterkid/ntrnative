// The game's data tables from the player's ROM (docs/port-build.md, "Game data from the ROM"). The PC build ships, so the
// rows of config/<version>/assets.tsv are not compiled in: tools/port_assets.py gives the C placeholders of the same shape
// and registers each table here (PORT_AssetAdd, from a constructor of its file), and before the game boots
// (machine.c's SIM_RunGame, after the launcher chose it) PORT_AssetsLoad reads them from the running game's ROM: the
// ARM9 static module and the overlays from the ROM's header, FAT and overlay table, BLZ-decompressed as the DS's crt0
// and FS_LoadOverlay do, each row's DS range at the address the ROM build reads it from (tools/asset.py). Black's
// rows come from Black's ROM, White's from White's (their own rows, config/w_us/assets.tsv).
//
// The tables are writable data now, in the overlay and machine ranges whose snapshots ovl.c and machine.c take (ovl.c's at
// start, before any ROM is known): each filled range is copied into them too (PortOvl_Keep, PORT_MachineKeep), so an
// overlay load or an in-process restart puts the ROM's values back, not the placeholders.
//
// The ROM: the one PORT_AssetSetRom named for the game (main_start.c's PORT_EnterGame: the launcher's copy), else
// BWPORT_ROM, else a .nds in the working directory, else one in the flat layout's ROM folder (PORT_AssetSetRomDir: iOS's
// Documents), each only if its header has the game's code and it is not cut short; the first of them whose bytes hash as this
// build's (a corrupt copy or one of another revision doesn't hide a good one behind it). Without it, or with one that is cut short, corrupt or of another
// revision, the game cannot run (its tables would be placeholders): the load is refused, -1 with the reason in
// PORT_AssetsError, and machine.c brings up the launcher (main_start.c's PORT_GameDataRefused). Nothing here ends the process.
// BWPORT_ASSET_LOG=1 prints each table.
#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "asset_rows.h"

void PortOvl_Keep(const void *p, size_t n);        // ovl.c
void PORT_MachineKeep(const void *p, size_t n);    // machine.c

#define REG_MAX 16384  // (Black's, White's, Black 2's and White 2's rows: 2478; HeartGold's and SoulSilver's ~2,750 each)
#define GAMES_MAX 8

typedef struct {
    const char *game;
    const char *name;
    void *p;
    unsigned long size;
    const char *layout;   // the C type's fields when its host layout is not the DS's (tools/port_assets.py TYPE_LAYOUT)
} BwAssetReg;

static BwAssetReg sReg[REG_MAX];
static int sNReg;
static unsigned long long *sFilled;   // BWPORT_ASSET_VERIFY: each table's hash as filled (PORT_AssetsVerify)
static char sRomFor[GAMES_MAX][5];
static char sRomPath[GAMES_MAX][1024];
static char sLoaded[GAMES_MAX][5];
static char sRomDir[1024];   // the flat layout's ROM folder (PORT_AssetSetRomDir)
static char sError[1600];    // why the last load was refused (PORT_AssetsError)

// From each rewritten file's constructor (tools/port_assets.py): nothing else runs yet, so only the table is written
void PORT_AssetAdd(const char *game, const char *name, void *p, unsigned long size, const char *layout) {
    if (sNReg < REG_MAX) {
        sReg[sNReg++] = (BwAssetReg){game, name, p, size, layout};
    } else {
        sNReg = REG_MAX + 1;   // reported by PORT_AssetsLoad
    }
}

static unsigned long long TableHash(const BwAssetReg *e) {
    unsigned long long h = 0xCBF29CE484222325ULL;
    unsigned long b;

    for (b = 0; b < e->size; b++) {
        h = (h ^ ((const unsigned char *)e->p)[b]) * 0x100000001B3ULL;
    }
    return h | 1;   // (0: not filled)
}

// BWPORT_ASSET_VERIFY=1, at the run's last frame (run_frames.c): which filled tables no longer hold what the ROM gave them (wiped by
// an overlay load or a clear; a writable table the game itself changes is listed too)
void PORT_AssetsVerify(void) {
    int i, n = 0, bad = 0;

    for (i = 0; sFilled != NULL && i < sNReg && i < REG_MAX; i++) {
        if (sFilled[i] != 0) {
            n++;
            if (TableHash(&sReg[i]) != sFilled[i] && ++bad <= 40) {
                fprintf(stderr, "bwport: asset verify: %s changed\n", sReg[i].name);
            }
        }
    }
    if (sFilled != NULL) {
        fprintf(stderr, "bwport: asset verify: %d tables filled, %d changed since\n", n, bad);
    }
}

// The launcher's ROM copy of a game (main_start.c's PORT_EnterGame)
void PORT_AssetSetRom(const char *code, const char *path) {
    int i;

    for (i = 0; i < GAMES_MAX; i++) {
        if (sRomFor[i][0] == 0 || memcmp(sRomFor[i], code, 4) == 0) {
            memcpy(sRomFor[i], code, 4);
            snprintf(sRomPath[i], sizeof(sRomPath[i]), "%s", path);
            return;
        }
    }
}

// main_start.c, the flat layout (no launcher): the folder its ROM was extracted from, searched after the working directory
// (iOS: Documents; the working directory is Library/Application Support/bwport)
void PORT_AssetSetRomDir(const char *dir) {
    snprintf(sRomDir, sizeof(sRomDir), "%s", dir != NULL ? dir : "");
}

static unsigned Rd32(const unsigned char *p) {
    return (unsigned)p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24;
}

// A ROM FindRom offers: its header has the game's code, and it is not cut short (at least the size its header says the ROM uses,
// 0x80). A cut one is remembered (sCut) for the refusal's reason when no other ROM is there.
static char sCut[1200];

static int RomOk(const char *path, const char *code) {
    unsigned char h[0x84];
    FILE *f = fopen(path, "rb");
    size_t k;
    long size;
    int ok = 0;

    if (f == NULL) {
        return 0;
    }
    k = fread(h, 1, sizeof(h), f);
    if (k >= 16 && memcmp(h + 12, code, 4) == 0) {
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        ok = k == sizeof(h) && size >= 0 && (unsigned long)size >= Rd32(h + 0x80);
        if (!ok) {
            snprintf(sCut, sizeof(sCut), "%s is cut short (%ld bytes, its header %s)", path, size,
                     k < sizeof(h) ? "not even whole" : "says more");
        }
    }
    fclose(f);
    return ok;
}

// The skip-th ROM (0 first) with the game's code that is not cut short: the launcher's copy, BWPORT_ROM, the .nds files of the
// working directory, then of the flat layout's ROM folder. 0: no more.
static int FindRom(const char *code, int skip, char *out, size_t n) {
    const char *env = getenv("BWPORT_ROM");
    DIR *dir;
    struct dirent *e;
    int i;

    if (skip == 0) {
        sCut[0] = 0;
    }
    for (i = 0; i < GAMES_MAX; i++) {
        if (memcmp(sRomFor[i], code, 4) == 0 && RomOk(sRomPath[i], code) && skip-- == 0) {
            snprintf(out, n, "%s", sRomPath[i]);
            return 1;
        }
    }
    if (env != NULL && *env && RomOk(env, code) && skip-- == 0) {
        snprintf(out, n, "%s", env);
        return 1;
    }
    for (i = 0; i < 2; i++) {   // the working directory, then the flat layout's ROM folder
        const char *where = i == 0 ? "." : sRomDir;

        if (where[0] == 0 || (dir = opendir(where)) == NULL) {
            continue;
        }
        while ((e = readdir(dir)) != NULL) {
            size_t len = strlen(e->d_name);

            if (len > 4 && (strcmp(e->d_name + len - 4, ".nds") == 0 || strcmp(e->d_name + len - 4, ".NDS") == 0)) {
                snprintf(out, n, "%s/%s", where, e->d_name);
                if (RomOk(out, code) && skip-- == 0) {
                    closedir(dir);
                    return 1;
                }
            }
        }
        closedir(dir);
    }
    return 0;
}

// The DS's backward LZ (crt0's MIi_UncompressBackward, the ARM9 static module and the overlays): in is the module as
// stored, its last 8 bytes the footer; *outLen the decompressed size. NULL if malformed.
unsigned char *BwAsset_Unblz(const unsigned char *in, unsigned len, unsigned *outLen) {
    unsigned inc, hdr, enc, dec, pak, raw, i;
    unsigned char *out, *o, *oend;
    const unsigned char *p, *pend;
    unsigned char flags = 0, mask = 0;
    unsigned char *tmp;

    if (len < 8) {
        return NULL;
    }
    inc = Rd32(in + len - 4);
    if (inc == 0) {
        out = malloc(len ? len : 1);
        if (out != NULL) {
            memcpy(out, in, len);
            *outLen = len;
        }
        return out;
    }
    hdr = in[len - 5];
    enc = Rd32(in + len - 8) & 0xFFFFFF;
    // (more than the DSi's 16 MB of main RAM: a corrupt footer, whose size could wrap round below)
    if (hdr < 8 || hdr > 11 || enc > len || enc < hdr || (unsigned long long)len + inc > 0x1000000) {
        return NULL;
    }
    dec = len - enc;       // the uncompressed head
    pak = enc - hdr;       // the compressed bytes
    raw = dec + enc + inc; // the module's size
    out = malloc(raw);
    tmp = malloc(pak ? pak : 1);
    if (out == NULL || tmp == NULL) {
        free(out);
        free(tmp);
        return NULL;
    }
    memcpy(out, in, dec);
    for (i = 0; i < pak; i++) {   // the compressed bytes read backwards
        tmp[i] = in[dec + pak - 1 - i];
    }
    p = tmp;
    pend = tmp + pak;
    o = out + dec;
    oend = out + raw;
    while (o < oend) {
        if ((mask >>= 1) == 0) {
            if (p == pend) {
                break;
            }
            flags = *p++;
            mask = 0x80;
        }
        if (!(flags & mask)) {
            if (p == pend) {
                break;
            }
            *o++ = *p++;
        } else {
            unsigned pos, n;

            if (p + 1 >= pend) {
                break;
            }
            pos = (unsigned)p[0] << 8 | p[1];
            p += 2;
            n = (pos >> 12) + 3;
            pos = (pos & 0xFFF) + 3;
            if (n > (unsigned)(oend - o)) {
                n = (unsigned)(oend - o);
            }
            if (pos > (unsigned)(o - out)) {
                free(out);
                free(tmp);
                return NULL;
            }
            while (n--) {
                *o = *(o - pos);
                o++;
            }
        }
    }
    free(tmp);
    // the decompressed tail was written forwards: turn it round
    for (i = 0; i < (raw - dec) / 2; i++) {
        unsigned char t = out[dec + i];
        out[dec + i] = out[raw - 1 - i];
        out[raw - 1 - i] = t;
    }
    *outLen = raw;
    return out;
}

typedef struct {
    FILE *f;
    unsigned char head[0x200];
    unsigned char *mod[2 + 512];   // [0] the ARM9 static module, [1] the ARM7's, [2 + N] overlay N
    unsigned modLen[2 + 512];
    unsigned modBase[2 + 512];
    char tried[2 + 512];
} BwAssetRom;

static unsigned char *ReadAt(FILE *f, unsigned off, unsigned len) {
    unsigned char *b = malloc(len ? len : 1);

    if (b != NULL && (fseek(f, (long)off, SEEK_SET) != 0 || fread(b, 1, len, f) != len)) {
        free(b);
        b = NULL;
    }
    return b;
}

// The DS layout of a game's n ARM9 overlays from its ROM's overlay table (header 0x50: offset, 0x54: size; 32-byte rows,
// the first four words id, address, image size, bss size): ovl.c's, for a module built without the game's ROM (Platinum,
// HeartGold: tools/port_overlays.py compiles zeros then). 0: no ROM with the code, or its table is not n rows.
int PORT_AssetRomOverlays(const char *code, unsigned (*rows)[4], unsigned n) {
    char path[1024];
    unsigned char h[0x58], *t = NULL;
    unsigned i, j;
    FILE *f;

    for (j = 0; t == NULL && FindRom(code, (int)j, path, sizeof(path)); j++) {   // (the first ROM whose table has n rows)
        if ((f = fopen(path, "rb")) == NULL) {
            continue;
        }
        if (fread(h, 1, sizeof(h), f) == sizeof(h) && Rd32(h + 0x54) == n * 32) {
            t = ReadAt(f, Rd32(h + 0x50), n * 32);
        }
        fclose(f);
    }
    if (t == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 4; j++) {
            rows[i][j] = Rd32(t + i * 32 + j * 4);
        }
    }
    free(t);
    return 1;
}

// A module's image at its DS address (NULL: not in this ROM): -1 the ARM9 static module, -2 the ARM7's, N overlay N
static const unsigned char *Module(BwAssetRom *r, int module, unsigned *base, unsigned *len) {
    int k = module == -1 ? 0 : module == -2 ? 1 : 2 + module;

    if (module < -2 || module >= 512) {
        return NULL;
    }
    if (!r->tried[k]) {
        unsigned char *raw;

        r->tried[k] = 1;
        if (module == -2) {   // the ARM7 (header 0x30/0x38/0x3C), stored as it runs
            unsigned off = Rd32(r->head + 0x30), ram = Rd32(r->head + 0x38), size = Rd32(r->head + 0x3C);

            if ((raw = ReadAt(r->f, off, size)) == NULL) {
                return NULL;
            }
            r->mod[k] = raw;
            r->modLen[k] = size;
            r->modBase[k] = ram;
        } else if (module < 0) {
            unsigned off = Rd32(r->head + 0x20), ram = Rd32(r->head + 0x28), size = Rd32(r->head + 0x2C), i, cend = 0;

            raw = ReadAt(r->f, off, size);
            if (raw == NULL) {
                return NULL;
            }
            // the module params (crt0's _start_ModuleParams): the nitro code pair at +0x1C, the compressed end at +0x14
            for (i = 0; i + 8 <= size && i < 0x8000; i += 4) {
                if (Rd32(raw + i) == 0xDEC00621 && Rd32(raw + i + 4) == 0x2106C0DE && i >= 0x1C) {
                    cend = Rd32(raw + i - 0x1C + 0x14);
                    break;
                }
            }
            if (cend != 0 && cend > ram && cend - ram <= size) {
                unsigned n, tail = size - (cend - ram);
                unsigned char *u = BwAsset_Unblz(raw, cend - ram, &n), *all;

                // the part after the compressed end is stored as it is (tools/rom_modules.py's arm9)
                all = u != NULL ? realloc(u, n + tail + 1) : NULL;
                if (all == NULL) {
                    free(u);
                    free(raw);
                    return NULL;
                }
                memcpy(all + n, raw + (cend - ram), tail);
                free(raw);
                raw = all;
                size = n + tail;
            }
            r->mod[k] = raw;
            r->modLen[k] = size;
            r->modBase[k] = ram;
        } else {
            unsigned ovt = Rd32(r->head + 0x50), ovtSize = Rd32(r->head + 0x54), fat = Rd32(r->head + 0x48);
            unsigned char e[32], fe[8];
            unsigned start, end, flags;

            if ((unsigned)module * 32 + 32 > ovtSize || fseek(r->f, (long)(ovt + module * 32), SEEK_SET) != 0 ||
                    fread(e, 1, 32, r->f) != 32 || Rd32(e) != (unsigned)module ||
                    fseek(r->f, (long)(fat + Rd32(e + 0x18) * 8), SEEK_SET) != 0 || fread(fe, 1, 8, r->f) != 8) {
                return NULL;
            }
            start = Rd32(fe);
            end = Rd32(fe + 4);
            flags = Rd32(e + 0x1C);
            if (end < start || (raw = ReadAt(r->f, start, end - start)) == NULL) {
                return NULL;
            }
            r->modLen[k] = end - start;
            if (flags >> 24 & 1) {
                unsigned n, clen = flags & 0xFFFFFF;
                unsigned char *u = BwAsset_Unblz(raw, clen != 0 && clen <= end - start ? clen : end - start, &n);

                free(raw);
                if (u == NULL) {
                    return NULL;
                }
                raw = u;
                r->modLen[k] = n;
            }
            r->mod[k] = raw;
            r->modBase[k] = Rd32(e + 4);
        }
    }
    *base = r->modBase[k];
    *len = r->modLen[k];
    return r->mod[k];
}

// One record layout's fields: (DS size, host size) each, natural alignment; ptr/ref fields are not the ROM's (host pointers,
// left as compiled), w32 a DS word in a host pointer's slot (its low half: both little-endian)
typedef struct {
    unsigned char ds, host, ptr;
} BwAssetField;

static int Layout(const char *s, BwAssetField *f, int max) {
    int n = 0;

    while (*s) {
        unsigned sz, count = 1, isPtr = 0;

        if (strncmp(s, "u8", 2) == 0 || strncmp(s, "s8", 2) == 0) {
            sz = 1;
            s += 2;
        } else if (strncmp(s, "u16", 3) == 0 || strncmp(s, "s16", 3) == 0) {
            sz = 2;
            s += 3;
        } else if (strncmp(s, "u32", 3) == 0 || strncmp(s, "s32", 3) == 0) {
            sz = 4;
            s += 3;
        } else if (strncmp(s, "fx16", 4) == 0) {
            sz = 2;
            s += 4;
        } else if (strncmp(s, "fx32", 4) == 0) {
            sz = 4;
            s += 4;
        } else if (strncmp(s, "ptr", 3) == 0 || strncmp(s, "ref", 3) == 0) {
            sz = 4;
            isPtr = 1;
            s += 3;
        } else if (strncmp(s, "w32", 3) == 0) {   // a 4-byte value in a pointer-sized slot (a union with a pointer)
            sz = 4;
            isPtr = 2;
            s += 3;
        } else if (strncmp(s, "n8", 2) == 0) {   // a 4-byte value in a 1-byte slot (its low byte)
            sz = 4;
            isPtr = 3;
            s += 2;
        } else {
            return -1;
        }
        if (*s == '[') {   // value names: the .inc's text only
            while (*s && *s != ']') {
                s++;
            }
            if (*s == ']') {
                s++;
            }
        }
        if (*s == '*') {
            count = (unsigned)strtoul(s + 1, (char **)&s, 10);
        }
        while (count--) {
            if (n == max) {
                return -1;
            }
            f[n++] = (BwAssetField){(unsigned char)sz, (unsigned char)(isPtr == 3 ? 1 : isPtr ? sizeof(void *) : sz),
                                    (unsigned char)(isPtr == 1)};
        }
        if (*s == ',') {
            s++;
        } else if (*s) {
            return -1;
        }
    }
    return n;
}

// The row's bytes into the table: one copy when it has no pointer fields (then the host's layout is the DS's); else
// field by field, the pointers left as compiled. FALSE if the sizes disagree.
static int Fill(const BwAssetRow *row, const char *layout, const unsigned char *src, void *dst, unsigned long size) {
    BwAssetField f[256];
    int n = Layout(layout, f, 256), i, wide = 0;
    unsigned dsOff[256], hostOff[256], dsAlign = 1, hostAlign = 1, ds = 0, host = 0, dsStride, hostStride, rec, nrec;

    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        ds = (ds + f[i].ds - 1) / f[i].ds * f[i].ds;
        host = (host + f[i].host - 1) / f[i].host * f[i].host;
        dsOff[i] = ds;
        hostOff[i] = host;
        ds += f[i].ds;
        host += f[i].host;
        dsAlign = f[i].ds > dsAlign ? f[i].ds : dsAlign;
        hostAlign = f[i].host > hostAlign ? f[i].host : hostAlign;
        wide |= f[i].ptr || f[i].host != f[i].ds;
    }
    dsStride = (ds + dsAlign - 1) / dsAlign * dsAlign;
    hostStride = (host + hostAlign - 1) / hostAlign * hostAlign;
    if ((row->end - row->start) % dsStride != 0) {
        return 0;
    }
    nrec = (row->end - row->start) / dsStride;
    if (!wide) {   // the host's layout is the DS's: one copy (into the start of a bigger table: the rest is zeros)
        if (size < (unsigned long)(row->end - row->start)) {
            return 0;
        }
        memcpy(dst, src, row->end - row->start);
        return 1;
    }
    if (size != (unsigned long)nrec * hostStride) {
        return 0;
    }
    for (rec = 0; rec < nrec; rec++) {
        for (i = 0; i < n; i++) {
            if (!f[i].ptr) {
                memcpy((unsigned char *)dst + rec * hostStride + hostOff[i], src + rec * dsStride + dsOff[i],
                       f[i].host < f[i].ds ? f[i].host : f[i].ds);   // (little endian: a narrower slot takes the low bytes)
            }
        }
    }
    return 1;
}

// A refused load: why (logged, and kept for PORT_AssetsError), and -1. Never an exit: machine.c shows the reason and brings up
// the launcher. (Until 12-03 a refusal here was exit(1), then the game's MSL one, which returns: the load went on with a ROM it
// had not opened, the iOS flat layout's crash.) RefuseBuild: the build's fault, not the ROM's (PORT_AssetsErrorIsBuild): adding
// the ROM again can't help.
static int sErrorBuild;

static int Refuse(const char *msg) {
    sErrorBuild = 0;
    snprintf(sError, sizeof(sError), "%s", msg);
    fprintf(stderr, "bwport: %s\n", msg);
    printf("bwport: %s\n", msg);
    fflush(stdout);
    return -1;
}

static int RefuseBuild(const char *msg) {
    Refuse(msg);
    sErrorBuild = 1;
    return -1;
}

const char *PORT_AssetsError(void) {
    return sError;
}

int PORT_AssetsErrorIsBuild(void) {
    return sErrorBuild;
}

// ---- The whole image's game data (tools/port_romfill.py): every table, string and constant of the game's C that the
// DS build puts into the ROM is zero in the linked image; the step after the link wrote here, per game, where each run
// of those bytes is in the ROM's modules (as the DS loads them). The pointer slots between the runs are the image's own
// relocations and are never touched. Layout (little endian): "BWFL", version, region count, game count; per region
// (an output section with copies: offset from this table, size, the page protection it runs with, PF_ bits R=4 W=2
// X=1); per game its code, the offset and size of its copy stream, copies, bytes, the FNV-1a hash of the bytes; the
// streams: per copy zigzag(destination - previous copy's end), length, module << 1 | shared (module 0 = ARM9, 1 =
// ARM7, 2 + N = overlay N), zigzag(source offset - previous copy's source end). A shared copy (C both games use) is
// done for the first game that starts. Unfilled (a link without the step): no regions, no games.
#if !defined(BWASSET_TEST)
#define BWFILL_SIZE (512 * 1024)
#ifdef __APPLE__   // (Mach-O: the game's data is in writable __DATA,__bwrom_* sections, so no protection changes there)
__attribute__((section("__DATA,__bwfill"), used, aligned(16))) const unsigned char bwfill_table[BWFILL_SIZE] = {'B', 'W', 'F', 'L', 1};
#else
__attribute__((section(".bwfill"), used, aligned(16))) const unsigned char bwfill_table[BWFILL_SIZE] = {'B', 'W', 'F', 'L', 1};
#endif
#define BWFILL_HAVE 1
#endif

#ifdef BWFILL_HAVE
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

static int sFillShared;
static char sFillFor[5];   // the game whose own copies the image holds now (HeartGold and SoulSilver share one image)

static unsigned long long FillVar(const unsigned char **p, const unsigned char *end, int *bad) {
    unsigned long long v = 0;
    int shift = 0;

    while (*p < end && shift < 64) {
        unsigned char b = *(*p)++;

        v |= (unsigned long long)(b & 0x7F) << shift;
        if (!(b & 0x80)) {
            return v;
        }
        shift += 7;
    }
    *bad = 1;
    return 0;
}

static long long FillZig(unsigned long long u) {
    return (long long)(u >> 1) ^ -(long long)(u & 1);
}

// pages of [p, p + n) writable (on) or back as they run (off: prot, PF_ bits); *old holds Windows' own value between
typedef struct {
    unsigned char *p;
    size_t n;
    unsigned prot;
    unsigned long old;
} FillRegion;

static int FillProtect(FillRegion *g, int writable) {
    size_t page;
    uintptr_t a, b;

#ifdef _WIN32
    SYSTEM_INFO si;
    DWORD o;

    GetSystemInfo(&si);
    page = si.dwPageSize;
#else
    page = (size_t)sysconf(_SC_PAGESIZE);
#endif
    a = (uintptr_t)g->p & ~(uintptr_t)(page - 1);
    b = ((uintptr_t)g->p + g->n + page - 1) & ~(uintptr_t)(page - 1);
#ifdef _WIN32
    if (!VirtualProtect((void *)a, b - a, writable ? PAGE_READWRITE : (DWORD)g->old, &o)) {
        return 0;
    }
    if (writable) {
        g->old = o;
    }
    return 1;
#else
    {
        int prot = writable ? PROT_READ | PROT_WRITE
                            : (g->prot & 4 ? PROT_READ : 0) | (g->prot & 2 ? PROT_WRITE : 0) | (g->prot & 1 ? PROT_EXEC : 0);

        return mprotect((void *)a, b - a, prot) == 0;
    }
#endif
}

static unsigned FillRd32(const unsigned char *p) {
    return (unsigned)p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24;
}

// How many games the image has copies for (0: a link without tools/port_romfill.py)
static unsigned FillGames(void) {
    const unsigned char *volatile vtab = bwfill_table;   // (volatile: the initialiser is not what the image holds)
    const unsigned char *tab = vtab;

    return memcmp((const void *)tab, "BWFL", 4) != 0 ? 0 : FillRd32(tab + 12);
}

// Has the image copies for this game? (0: a link without tools/port_romfill.py, or not this game)
static const unsigned char *FillGame(const char *code) {
    const unsigned char *volatile vtab = bwfill_table;   // (volatile: the initialiser is not what the image holds)
    const unsigned char *tab = vtab;
    unsigned nreg, ngames, i;

    if (memcmp((const void *)tab, "BWFL", 4) != 0) {
        return NULL;
    }
    nreg = FillRd32(tab + 8);
    ngames = FillRd32(tab + 12);
    for (i = 0; i < ngames; i++) {
        const unsigned char *g = tab + 16 + nreg * 16 + i * 32;

        if (memcmp(g, code, 4) == 0) {
            return g;
        }
    }
    return NULL;
}

// Copies the game's runs from its ROM into the image once their bytes hashed right; FALSE (with msg, nothing written) if the ROM
// lacks a module or its bytes differ
static int FillImage(BwAssetRom *r, const char *code, unsigned long *bytes, unsigned *copies, char *msg, size_t msgLen) {
    const unsigned char *volatile vtab = bwfill_table;   // (volatile: the initialiser is not what the image holds)
    const unsigned char *tab = vtab;
    const unsigned char *g = FillGame(code), *p, *end;
    unsigned nreg, i, n, k;
    unsigned long long h = 0xCBF29CE484222325ULL, want;
    unsigned long total = 0;
    FillRegion regs[16];
    unsigned char *prevDst;
    long long prevSrc = 0;
    int bad = 0, ok = 1, doShared = !sFillShared, pass;

    if (g == NULL) {
        return 1;
    }
    nreg = FillRd32(tab + 8);
    if (nreg > 16) {
        snprintf(msg, msgLen, "rom fill: %u regions", nreg);
        return 0;
    }
    for (i = 0; i < nreg; i++) {
        const unsigned char *e = tab + 16 + i * 16;
        long long rel = (long long)((unsigned long long)FillRd32(e) | (unsigned long long)FillRd32(e + 4) << 32);

        regs[i] = (FillRegion){(unsigned char *)(uintptr_t)tab + rel, FillRd32(e + 8), FillRd32(e + 12), 0};
    }
    n = FillRd32(g + 12);
    want = (unsigned long long)FillRd32(g + 20) | (unsigned long long)FillRd32(g + 24) << 32;
    // pass 0 hashes the copies' bytes, pass 1 (only when they are the ones this build was made for) writes them: a ROM refused
    // here leaves the image as it was
    for (pass = 0; pass < 2 && ok; pass++) {
        p = tab + FillRd32(g + 4);
        end = p + FillRd32(g + 8);
        prevDst = (unsigned char *)(uintptr_t)tab;
        prevSrc = 0;
        total = 0;
        if (pass == 1) {
            memset(sFillFor, 0, sizeof(sFillFor));    // (from here the image holds no game's own copies until all are written and
        }                                             // protected again: a failure on the way leaves every game's refill due)
        for (i = 0; pass == 1 && i < nreg; i++) {
            if (!(regs[i].prot & 2) && !FillProtect(&regs[i], 1)) {
                snprintf(msg, msgLen, "rom fill: can't make %zu bytes at %p writable", regs[i].n, (void *)regs[i].p);
                for (k = 0; k < i; k++) {
                    if (!(regs[k].prot & 2)) {
                        FillProtect(&regs[k], 0);
                    }
                }
                return 0;
            }
        }
        for (k = 0; k < n && ok; k++) {
            unsigned char *dst = prevDst + FillZig(FillVar(&p, end, &bad));
            unsigned long long len = FillVar(&p, end, &bad), ms = FillVar(&p, end, &bad);
            long long src = prevSrc + FillZig(FillVar(&p, end, &bad));
            int mid = (int)(ms >> 1), shared = (int)(ms & 1);
            unsigned base, mlen, b;
            const unsigned char *img;
            int inReg = -1;

            if (bad) {
                snprintf(msg, msgLen, "rom fill: the table of %.4s is cut short", code);
                ok = 0;
                break;
            }
            img = Module(r, mid == 0 ? -1 : mid == 1 ? -2 : mid - 2, &base, &mlen);
            if (img == NULL || src < 0 || (unsigned long long)src + len > mlen) {
                snprintf(msg, msgLen, "the ROM has no module %d bytes %llx+%llx (a ROM of another revision?)", mid,
                         (unsigned long long)src, len);
                ok = 0;
                break;
            }
            for (i = 0; i < nreg; i++) {
                if (dst >= regs[i].p && dst + len <= regs[i].p + regs[i].n) {
                    inReg = (int)i;
                }
            }
            if (inReg < 0) {
                snprintf(msg, msgLen, "rom fill: a copy to %p is outside its regions", (void *)dst);
                ok = 0;
                break;
            }
            for (b = 0; pass == 0 && b < len; b++) {
                h = (h ^ img[src + b]) * 0x100000001B3ULL;
            }
            if (pass == 1 && (!shared || doShared)) {
                memcpy(dst, img + src, (size_t)len);
                if (regs[inReg].prot & 2) {   // writable data: the overlay and restart snapshots get the ROM's values too
                    PortOvl_Keep(dst, (size_t)len);
                    PORT_MachineKeep(dst, (size_t)len);
                }
            }
            total += (unsigned long)len;
            prevDst = dst + len;
            prevSrc = src + (long long)len;
        }
        if (pass == 0 && ok && h != want) {
            snprintf(msg, msgLen, "the ROM's data is not the data this build was made for (a ROM of another revision?)");
            ok = 0;
        }
        for (i = 0; pass == 1 && i < nreg; i++) {
            if (!(regs[i].prot & 2) && !FillProtect(&regs[i], 0) && ok) {
                snprintf(msg, msgLen, "rom fill: can't restore the protection of %p", (void *)regs[i].p);
                ok = 0;
            }
        }
    }
    if (ok) {
        sFillShared = 1;
        memcpy(sFillFor, code, 4);
    }
    *bytes = total;
    *copies = n;
    return ok;
}
#else
static unsigned FillGames(void) {
    return 0;
}

static const unsigned char *FillGame(const char *code) {
    (void)code;
    return NULL;
}

static int FillImage(BwAssetRom *r, const char *code, unsigned long *bytes, unsigned *copies, char *msg, size_t msgLen) {
    (void)r, (void)code, (void)msg, (void)msgLen;
    *bytes = 0;
    *copies = 0;
    return 1;
}
#endif

// the game's own copies are due: the image has them, and holds another game's (or none yet)
static int FillDue(const char *code) {
#ifdef BWFILL_HAVE
    return FillGame(code) != NULL && memcmp(sFillFor, code, 4) != 0;
#else
    (void)code;
    return 0;
#endif
}

// FNV-1a 64 of the bytes g's rows read from the ROM, the rows in order (tools/port_assets.py fnv's), without the rows of
// another module (-2: no table registers one); FALSE (with msg) when the ROM lacks a row's module or range
static int RowsHash(BwAssetRom *r, const BwAssetGame *g, const char *path, unsigned long long *out, char *msg, size_t msgLen) {
    unsigned long long h = 0xCBF29CE484222325ULL;
    int j;

    for (j = 0; j < g->count; j++) {
        const BwAssetRow *row = &g->rows[j];
        unsigned base = 0, len = 0, b;
        const unsigned char *img;

        if (row->module < -1) {
            continue;
        }
        img = Module(r, row->module, &base, &len);
        if (img == NULL || row->start < base || row->end > (unsigned long long)base + len || row->end < row->start) {
            snprintf(msg, msgLen, "asset %s: %s has no module %d bytes %08x-%08x (a ROM of another revision?)", row->name, path,
                     row->module, row->start, row->end);
            return 0;
        }
        for (b = row->start - base; b < row->end - base; b++) {
            h = (h ^ img[b]) * 0x100000001B3ULL;
        }
    }
    *out = h;
    return 1;
}

// the game whose rows last filled the tables: HeartGold and SoulSilver register the same tables (one module), each with its
// own rows, so a switch between them in one process fills them again (the restart snapshot too: PORT_MachineKeep)
static char sRowsFor[5];

// One ROM's try (FindRom's path): the image's copies (the first load of the game in this process), then the rows, each set of bytes
// hashed before it is written; 0 with msg when this ROM can't give them (corrupt, of another revision)
static int LoadFrom(const char *path, const char *code, const BwAssetGame *g, int fill, char *msg, size_t msgLen, int *filled,
                    unsigned long *bytes, unsigned long *fillBytes, unsigned *fillCopies) {
    BwAssetRom *r = calloc(1, sizeof(BwAssetRom));
    char why[1400];
    int i, ok = 0, log = getenv("BWPORT_ASSET_LOG") != NULL;

    *filled = 0;
    *bytes = 0;
    if (r == NULL || (r->f = fopen(path, "rb")) == NULL || fread(r->head, 1, sizeof(r->head), r->f) != sizeof(r->head)) {
        snprintf(msg, msgLen, "%s: can't read its header", path);
        goto done;
    }
    // the whole image's game data first (port_romfill.py's table, a build with the ROMs): a placeholder's zeros can be one
    // of its copies (a run of zeros in the ROM), which the rows below must overwrite, not the other way round
    if (fill && !FillImage(r, code, fillBytes, fillCopies, why, sizeof(why))) {
        snprintf(msg, msgLen, "%s: %s", path, why);
        goto done;
    }
    // the rows' bytes are the ones this build's rows were made for (the same check as the image's copies: a ROM of another
    // revision has the same game code, and its tables can be elsewhere or differ). Again too (another game's rows filled the
    // tables since): the ROM there now may not be the one of the first load
    if (g != NULL && g->code != NULL) {
        unsigned long long h = 0;

        if (!RowsHash(r, g, path, &h, msg, msgLen)) {
            goto done;
        }
        if (h != g->fnv) {
            snprintf(msg, msgLen, "%s: the ROM's data is not the data this build was made for (its %.4s rows' bytes hash "
                     "to %016llx, not %016llx: a ROM of another revision?)", path, code, h, g->fnv);
            goto done;
        }
    }
    for (i = 0; i < sNReg; i++) {
        const BwAssetReg *e = &sReg[i];
        const BwAssetRow *row = NULL;
        const unsigned char *img;
        unsigned base = 0, len = 0;
        int j;

        if (strncmp(e->game, code, 4) != 0) {
            continue;
        }
        for (j = 0; j < g->count; j++) {
            if (strcmp(g->rows[j].name, e->name) == 0) {
                row = &g->rows[j];
                break;
            }
        }
        if (row == NULL) {
            snprintf(msg, msgLen, "asset %s: not in %.4s's rows", e->name, code);
            goto done;
        }
        memset(sRowsFor, 0, sizeof(sRowsFor));   // (a refusal halfway leaves the tables no game's: the next load fills them)
        img = Module(r, row->module, &base, &len);
        if (log) {   // (flushed: a crash in the copy leaves its row as the last line)
            printf("asset: %s -> %p, %lu bytes\n", e->name, e->p, e->size);
            fflush(stdout);
        }
        if (img == NULL || row->start < base || row->end > (unsigned long long)base + len || row->end < row->start ||
                !Fill(row, e->layout != NULL ? e->layout : row->layout, img + (row->start - base), e->p, e->size)) {
            snprintf(msg, msgLen, "asset %s: %s has no module %d bytes %08x-%08x of the table's %lu (a ROM of "
                     "another revision?)", e->name, path, row->module, row->start, row->end, e->size);
            goto done;
        }
        PortOvl_Keep(e->p, e->size);
        PORT_MachineKeep(e->p, e->size);
        if (getenv("BWPORT_ASSET_VERIFY") != NULL && (sFilled != NULL || (sFilled = calloc(REG_MAX, sizeof(*sFilled))) != NULL)) {
            sFilled[i] = TableHash(e);
        }
        if (log) {
            printf("asset: %s module %d %08x-%08x: filled\n", e->name, row->module, row->start, row->end);
        }
        if (getenv("BWPORT_ASSET_DUMP") != NULL) {   // a test's: name, layout and the table's bytes as filled, one line each
            FILE *d = fopen(getenv("BWPORT_ASSET_DUMP"), "a");
            unsigned long b;

            if (d != NULL) {
                fprintf(d, "%.4s %s %s ", code, e->name, e->layout != NULL ? e->layout : row->layout);
                for (b = 0; b < e->size; b++) {
                    fprintf(d, "%02x", ((const unsigned char *)e->p)[b]);
                }
                fprintf(d, "\n");
                fclose(d);
            }
        }
        (*filled)++;
        *bytes += e->size;
    }
    ok = 1;
done:
    if (r != NULL) {
        for (i = 0; i < 2 + 512; i++) {
            free(r->mod[i]);
        }
        if (r->f != NULL) {
            fclose(r->f);
        }
        free(r);
    }
    return ok;
}

// The build's own consistency: every table this game registered has its row. The registered names are string literals in the
// game's C; in a build whose link went through tools/port_romfill.py (FillGames() > 0: Linux, Windows and Android with the ROMs
// at the build) a ROM-matching run of them is zeroed until the image's copies are filled back (LoadFrom, FillImage), so there the
// check can only run after a load. Writes the reason to msg; 1 = every table has its row.
static int RowsComplete(const BwAssetGame *g, const char *code, char *msg, size_t msgLen) {
    int k, j;

    for (k = 0; k < sNReg; k++) {
        if (strncmp(sReg[k].game, code, 4) != 0) {
            continue;
        }
        for (j = 0; j < g->count && strcmp(g->rows[j].name, sReg[k].name) != 0; j++) {
        }
        if (j == g->count) {
            snprintf(msg, msgLen, "asset_load.c: the table %s is not in %.4s's rows", sReg[k].name, code);
            return 0;
        }
    }
    return 1;
}

// Fills the game's tables (code: its ROM header's game code) from its ROM: the image's copies once per process, the rows
// again whenever another game's rows filled them since; 0 when the build registered none and the image has no copies for it
// (a link without tools/port_romfill.py); -1 refused (no ROM, or one cut short, corrupt or of another revision: PORT_AssetsError)
int PORT_AssetsLoad(const char *code) {
    const BwAssetGame *g = NULL;
    char path[1024], msg[2600], why[2600];
    struct timespec t0, t1;
    int i, k, filled = 0, again = 0, ok = 0, fill;
    unsigned long bytes = 0, fillBytes = 0;
    unsigned fillCopies = 0;

    if (code == NULL) {
        return 0;
    }
    if (sNReg > REG_MAX) {
        return RefuseBuild("asset_load.c: more tables than REG_MAX");
    }
    for (k = 0; k < GAMES_MAX && sLoaded[k][0] != 0; k++) {
        if (memcmp(sLoaded[k], code, 4) == 0) {
            again = 1;
        }
    }
    for (i = 0; i < sNReg && strncmp(sReg[i].game, code, 4) != 0; i++) {
    }
    fill = FillDue(code);   // its own copies: the first load, or another game's own copies filled the image since
    if (again && !fill && (i == sNReg || memcmp(sRowsFor, code, 4) == 0)) {
        return 1;   // filled, and no other game's rows or copies since
    }
    // an image filled by tools/port_romfill.py without this game's ROM: the C every game runs (group s) holds only what the
    // listed games' ROMs agree on, the rest zeroed, so this game would run on zeroed data (port/meson.build's rom_fill gate)
    if (FillGames() > 0 && FillGame(code) == NULL) {
        snprintf(msg, sizeof(msg), "this build's game data was filled from other games' ROMs only, not %.4s's: it can't play "
                 "this game (build it with every built game's ROM, or with none)", code);
        return RefuseBuild(msg);
    }
    if (i == sNReg && FillGame(code) == NULL) {
        return 0;
    }
    if (i < sNReg) {
        for (g = bwasset_games; g->code != NULL && strncmp(g->code, code, 4) != 0; g++) {
        }
    }
    if (i < sNReg && g->code == NULL) {
        snprintf(msg, sizeof(msg), "asset_load.c: no rows for game %.4s", code);
        return RefuseBuild(msg);
    }
    // every registration has its row (the build's own consistency, whichever ROM): before any ROM is read when the names are
    // whole in the image; with a romfill link after the load below (RowsComplete)
    if (i < sNReg && FillGames() == 0 && !RowsComplete(g, code, msg, sizeof(msg))) {
        return RefuseBuild(msg);
    }
    clock_gettime(CLOCK_MONOTONIC, &t0);
    // each ROM with the game's code that is not cut short, in FindRom's order, until one gives the data: a corrupt copy or one of
    // another revision does not hide a good one behind it. None: the first one's reason
    for (k = 0; FindRom(code, k, path, sizeof(path)); k++) {
        if (LoadFrom(path, code, g, fill, k == 0 ? msg : why, k == 0 ? sizeof(msg) : sizeof(why), &filled, &bytes, &fillBytes,
                     &fillCopies)) {
            ok = 1;
            break;
        }
        fprintf(stderr, "bwport: assets: %s: not this ROM: %s\n", code, k == 0 ? msg : why);
    }
    if (!ok) {
        if (k == 0) {
            if (sCut[0] != 0) {
                snprintf(msg, sizeof(msg), "the game's data is read from its ROM at start, and its ROM %s", sCut);
            } else {
                snprintf(msg, sizeof(msg), "the game's data is read from its ROM at start, and no ROM with the game code %.4s was "
                         "found (the launcher's copy, BWPORT_ROM, a .nds in the working directory or the flat layout's folder)", code);
            }
        }
        return Refuse(msg);
    }
    if (i < sNReg && FillGames() > 0 && !RowsComplete(g, code, msg, sizeof(msg))) {   // (the names are filled back now)
        return RefuseBuild(msg);
    }
    for (k = 0; k < GAMES_MAX && sLoaded[k][0] != 0; k++) {
    }
    if (k < GAMES_MAX && !again) {
        memcpy(sLoaded[k], code, 4);
    }
    if (filled > 0) {
        memcpy(sRowsFor, code, 4);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    printf("assets: %.4s: %d tables, %lu bytes, the image's data %lu bytes in %u copies, from %s in %.1f ms%s\n", code,
           filled, bytes, fillBytes, fillCopies, path,
           (double)(t1.tv_sec - t0.tv_sec) * 1e3 + (double)(t1.tv_nsec - t0.tv_nsec) / 1e6,
           again ? " (the rows again: another game's filled them since)" : "");
    fflush(stdout);
    return 1;
}

#ifdef BWASSET_TEST
// cc -DBWASSET_TEST -Iport/include port/src/asset_load.c -o t && ./t ROM OUTDIR: the ARM9 module and each overlay as
// asset_load.c reads them (compare with dsd's extract: arm9/arm9.bin's head, arm9_overlays/ovNNN.bin)
const BwAssetGame bwasset_games[] = {{0, 0, 0}};
void PortOvl_Keep(const void *p, size_t n) { (void)p; (void)n; }
void PORT_MachineKeep(const void *p, size_t n) { (void)p; (void)n; }
int main(int argc, char **argv) {
    BwAssetRom r = {0};
    int m;
    char out[1100];

    if (argc != 3 || (r.f = fopen(argv[1], "rb")) == NULL || fread(r.head, 1, 0x200, r.f) != 0x200) {
        return 2;
    }
    for (m = -1; m < 512; m++) {
        unsigned base, len;
        const unsigned char *img = Module(&r, m, &base, &len);
        FILE *f;

        if (img == NULL) {
            continue;
        }
        snprintf(out, sizeof(out), m < 0 ? "%s/arm9.bin" : "%s/ov%03d.bin", argv[2], m);
        if ((f = fopen(out, "wb")) != NULL) {
            fwrite(img, 1, len, f);
            fclose(f);
        }
        printf("%d %08x %u\n", m, base, len);
    }
    return 0;
}
#endif
