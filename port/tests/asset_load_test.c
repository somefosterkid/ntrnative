// Unit tests of the game data fill (port/src/asset_load.c, PORT_AssetsLoad) on synthetic ROMs and a synthetic .bwfill table,
// no ROM and no game: port/tests/run_asset_load_test.sh builds it with asset_load.c included (its static parts reachable) and
// runs it. Each case runs in a child process (the fill's state is per process):
// - the assets.tsv rows of one blank both HeartGold and SoulSilver register (third_party/pokeheartgold/port/asmdata/
//   hg_rom_assets.c), filled for HeartGold, then SoulSilver, then HeartGold again: each time the running game's bytes
// - the image's copies (tools/port_romfill.py's table, encoded here as its encode() does): a game's own copies and the
//   shared ones (done for the first game only), a ROM of another revision (the hash) and one without the module's bytes
//   refused, and a game the table has no entry for while it has entries for others refused
// - a refusal is a return (-1, the reason in PORT_AssetsError), never a crash: no ROM anywhere, a ROM cut short, a module whose
//   compression footer wraps round; a load refused, then the right ROM loaded; the flat layout's ROM folder (PORT_AssetSetRomDir)
// - a refused load writes nothing (the image's copies are hashed before they are written), and one refused after it wrote (the
//   copies right, the rows of another revision) leaves nothing a later good load doesn't put right, HeartGold's and SoulSilver's
//   shared image included; a switch back to a game fills its own copies again; the rows are hashed on every load, a game's
//   second one too
// - a cut short or corrupt ROM copy doesn't hide a good one behind it (FindRom's candidates in order)
// A check of an item of the rev1 review that is not fixed yet (sOpen) prints "xfail" and passes; once fixed it prints XPASS
// and fails: then remove the item from sOpen.
// asset_load.c never calls exit(): a refusal returns. (Until 12-03 it did, and the call was the game's MSL exit(), which returns:
// the load went on with a ROM it never opened, the iOS flat layout's crash.) Here an exit() from it fails the case.
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static void TestNoExit(int status) {
    printf("FAIL asset_load.c called exit(%d): a refusal must return -1\n", status);
    fflush(stdout);
    _exit(99);
}
#include <sys/mman.h>
static int sFakeProt, sFailRestore;    // the fill's protection changes faked (the test's region is writable data); a restore fails
static int TestMprotect(void *a, size_t n, int prot) {
    if (!sFakeProt) {
        return mprotect(a, n, prot);
    }
    return sFailRestore && !(prot & PROT_WRITE) ? -1 : 0;
}
#define exit TestNoExit
#define mprotect TestMprotect
#include "../src/asset_load.c"
#undef mprotect
#undef exit

#include <stdarg.h>
#include <sys/stat.h>
#include <sys/wait.h>

typedef unsigned char u8;

static const int sOpen[] = {0};      // the rev1 review's items still open: none (items 2 and 3 fixed by lcfix1)
static int sFails;
static char sDir[256];
static unsigned char sDst[64] __attribute__((aligned(16)));   // the image's region the table's copies go to (writable data)
static unsigned char sBlank[16];                               // a table both games register (rows)

void PortOvl_Keep(const void *p, size_t n) {
    (void)p, (void)n;
}
void PORT_MachineKeep(const void *p, size_t n) {
    (void)p, (void)n;
}

static unsigned char sNm[16];                                  // the table whose registered name is in the filled region (FillNamesFilledBack)
static char sNmRow[5];                                         // that name as its row has it (set by the case; the other cases never register it)
static const BwAssetRow sRowsHg[] = {{"blank", -1, 0x02000010, 0x02000020, "u8"}, {sNmRow, -1, 0x02000020, 0x02000030, "u8"}};
static const BwAssetRow sRowsSs[] = {{"blank", -1, 0x02000030, 0x02000040, "u8"}};    // (another offset, as 71 real rows)
// fnv: the rows' FNV-1a 64 (asset_load.c's RowsHash) of Rom("IPKE", 3)'s and Rom("IPGE", 5)'s bytes, the ROMs the cases load
const BwAssetGame bwasset_games[] = {{"IPKE", sRowsHg, 2, 0x3bbef70e835d84a5ULL}, {"IPGE", sRowsSs, 1, 0x185649b9ced735a5ULL},
                                     {NULL, NULL, 0, 0}};

static void Verdict(int ok, int item, const char *fmt, ...) {
    int open = 0;
    size_t i;
    va_list ap;

    for (i = 0; item != 0 && i < sizeof(sOpen) / sizeof(sOpen[0]); i++) {
        open |= sOpen[i] == item;
    }
    printf("%s ", open ? (ok ? "XPASS" : "xfail") : ok ? "ok  " : "FAIL");
    if (item != 0) {
        printf("(rev1 item %d%s) ", item, open && ok ? ": fixed, remove it from sOpen" : "");
    }
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
    fflush(stdout);
    sFails += open ? ok : !ok;
}

// ---------------------------------------------------------------- synthetic ROMs: a header and an ARM9 module of 0x100 bytes
#define MOD_BASE 0x02000000u
#define MOD_LEN 0x100u

static u8 ModByte(int seed, unsigned i) {
    return (u8)(i * (unsigned)seed + 17u * (unsigned)seed + 1u);
}

static void Le32(u8 *p, unsigned v) {
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

static const char *RomIn(const char *dir, const char *code, int seed) {
    static char paths[8][300];
    static int next;
    char *path = paths[next++ & 7];
    u8 img[0x200 + MOD_LEN];
    unsigned i;
    FILE *f;

    memset(img, 0, sizeof(img));
    memcpy(img + 0x0c, code, 4);
    Le32(img + 0x20, 0x200);
    Le32(img + 0x28, MOD_BASE);
    Le32(img + 0x2c, MOD_LEN);
    Le32(img + 0x80, sizeof(img));    // the ROM's used size: the whole file
    for (i = 0; i < MOD_LEN; i++) {
        img[0x200 + i] = ModByte(seed, i);
    }
    snprintf(path, 300, "%s/%s_%d.nds", dir, code, seed);
    f = fopen(path, "wb");
    fwrite(img, 1, sizeof(img), f);
    fclose(f);
    return path;
}

static const char *Rom(const char *code, int seed) {
    return RomIn(sDir, code, seed);
}

// a new empty folder under the test's (dir: its path)
static const char *Folder(const char *name) {
    static char dir[300];
    snprintf(dir, sizeof(dir), "%s/%s", sDir, name);
    mkdir(dir, 0755);
    return dir;
}

static int Same(const u8 *p, int seed, unsigned off, unsigned n) {
    unsigned i;
    for (i = 0; i < n; i++) {
        if (p[i] != ModByte(seed, off + i)) {
            return 0;
        }
    }
    return 1;
}

// ---------------------------------------------------------------- the .bwfill table, as tools/port_romfill.py's encode()
typedef struct {
    unsigned dst, off, len, shared;    // dst: an offset in sDst; off: the ARM9 module's byte
} FillCopy;

typedef struct {
    const char *code;
    int seed;    // the ROM the hash is taken over
    const FillCopy *copies;
    int n;
} FillGameSpec;

static u8 *Var(u8 *p, unsigned long long v) {
    do {
        *p++ = (u8)((v & 0x7f) | (v > 0x7f ? 0x80 : 0));
        v >>= 7;
    } while (v != 0);
    return p;
}

static unsigned long long Zig(long long v) {
    return v < 0 ? ((unsigned long long)~v << 1) | 1 : (unsigned long long)v << 1;
}

static void Table(const FillGameSpec *games, int ngames) {
    u8 *volatile vtab = (u8 *)(uintptr_t)bwfill_table;   // (volatile: clang -O1 drops stores it can trace to the const table)
    u8 *tab = vtab, *s;
    long page = sysconf(_SC_PAGESIZE);
    uintptr_t a = (uintptr_t)tab & ~(uintptr_t)(page - 1);
    long long rel = (long long)((uintptr_t)sDst - (uintptr_t)tab);
    unsigned streamAt;
    int i, k;

    if (mprotect((void *)a, (uintptr_t)tab + BWFILL_SIZE - a, PROT_READ | PROT_WRITE) != 0) {
        Verdict(0, 0, "the test can't write the .bwfill table");
        exit(sFails);
    }
    memset(tab, 0, BWFILL_SIZE);
    memcpy(tab, "BWFL", 4);
    Le32(tab + 4, 1);
    Le32(tab + 8, 1);    // one region: sDst, writable data (PF_R | PF_W)
    Le32(tab + 12, (unsigned)ngames);
    Le32(tab + 16, (unsigned)rel);
    Le32(tab + 20, (unsigned)((unsigned long long)rel >> 32));
    Le32(tab + 24, sizeof(sDst));
    Le32(tab + 28, 6);
    streamAt = 16 + 16 + 32 * (unsigned)ngames;
    for (i = 0; i < ngames; i++) {
        u8 *gh = tab + 32 + 32 * i;
        unsigned long long h = 0xCBF29CE484222325ULL;
        uintptr_t prevDst = (uintptr_t)tab;
        long long prevSrc = 0;
        unsigned bytes = 0, b;

        s = tab + streamAt;
        for (k = 0; k < games[i].n; k++) {
            const FillCopy *c = &games[i].copies[k];
            uintptr_t dst = (uintptr_t)sDst + c->dst;
            s = Var(s, Zig((long long)(dst - prevDst)));
            s = Var(s, c->len);
            s = Var(s, 0u << 1 | c->shared);    // module 0: the ARM9 static module
            s = Var(s, Zig((long long)c->off - prevSrc));
            prevDst = dst + c->len;
            prevSrc = (long long)(c->off + c->len);
            for (b = 0; b < c->len; b++) {
                h = (h ^ ModByte(games[i].seed, c->off + b)) * 0x100000001B3ULL;
            }
            bytes += c->len;
        }
        memcpy(gh, games[i].code, 4);
        Le32(gh + 4, streamAt);
        Le32(gh + 8, (unsigned)(s - (tab + streamAt)));
        Le32(gh + 12, (unsigned)games[i].n);
        Le32(gh + 16, bytes);
        Le32(gh + 20, (unsigned)h);
        Le32(gh + 24, (unsigned)(h >> 32));
        streamAt = (unsigned)(s - tab);
    }
}

// ---------------------------------------------------------------- the cases (each the body of a child process)
#define LOADED 42     // a child's exit: the load came back loaded (a case that wants it refused)
#define REFUSED 44    // the load came back refused (-1)

static void Exit(int loaded) {
    exit(loaded == 1 ? LOADED : loaded < 0 ? REFUSED : 43);
}

static void RowsHgSsHg(void) {
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetAdd("IPGE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    PORT_AssetsLoad("IPKE");
    Verdict(Same(sBlank, 3, 0x10, 16), 0, "rows: HeartGold first: HeartGold's bytes");
    PORT_AssetsLoad("IPGE");
    Verdict(Same(sBlank, 5, 0x30, 16), 0, "rows: then SoulSilver: SoulSilver's bytes");
    PORT_AssetsLoad("IPKE");
    Verdict(Same(sBlank, 3, 0x10, 16), 3, "rows: then HeartGold again: HeartGold's bytes, not SoulSilver's");
}

static const FillCopy sCopies[] = {{0, 0x20, 8, 0}, {16, 0x40, 8, 1}};

static void FillTwoGames(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}, {"IPGE", 5, sCopies, 2}};
    Table(games, 2);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sDst, 3, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8), 0,
            "fill: HeartGold's own and shared copies from its ROM");
    Verdict(PORT_AssetsLoad("IPGE") == 1 && Same(sDst, 5, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8), 0,
            "fill: then SoulSilver's own copies, the shared ones left as the first game filled them");
}

// A registered table's name is a string literal of the game's C, and in a build linked through tools/port_romfill.py it is one of
// the image's runs, zeroed until the fill: the build's own check that every table has its row (before 12-04 it ran before the
// fill, refused every such build: "the table  is not in IRBO's rows") must read the names after it. Here the name is the first game's
// shared copy (module bytes 0x40..0x43, then a zero), the row's name what it fills in.
static void FillNamesFilledBack(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}};
    int j;

    Table(games, 1);
    for (j = 0; j < 4; j++) {
        sNmRow[j] = (char)ModByte(3, 0x40 + j);
    }
    PORT_AssetAdd("IPKE", (const char *)(sDst + 16), sNm, sizeof(sNm), NULL);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    Verdict(sDst[16] == 0, 0, "names: the registered name is zero before the fill (the test's premise)");
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sNm, 3, 0x20, 16), 0, "names: a table whose name the fill restores is found in the rows");
}

static void FillOtherRevision(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}};
    Table(games, 1);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 7));
    Exit(PORT_AssetsLoad("IPKE"));
}

static void FillNoModuleBytes(void) {
    static const FillCopy past[] = {{0, MOD_LEN - 4, 8, 0}};
    const FillGameSpec games[] = {{"IPKE", 3, past, 1}};
    Table(games, 1);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    Exit(PORT_AssetsLoad("IPKE"));
}

static void FillGameMissing(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}};
    Table(games, 1);
    PORT_AssetAdd("IPGE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    Exit(PORT_AssetsLoad("IPGE"));
}

// no ROM anywhere (no launcher copy, no BWPORT_ROM, none in the working directory): refused. The 12-03 crash: the iOS flat layout
// (a ROM and save.bin in Documents) extracted Documents' ROM, and the load looked for it in the working directory
static void NoRom(void) {
    if (chdir(Folder("empty")) != 0) {
        printf("FAIL no empty folder\n");
    }
    unsetenv("BWPORT_ROM");
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    Exit(PORT_AssetsLoad("IPKE"));
}

// a ROM cut short (its first 16 bytes: the game code, no header after it): refused
static void RomCut(void) {
    char path[300];
    u8 head[16] = {0};
    FILE *f;

    snprintf(path, sizeof(path), "%s/cut.nds", sDir);
    memcpy(head + 12, "IPKE", 4);
    f = fopen(path, "wb");
    fwrite(head, 1, sizeof(head), f);
    fclose(f);
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", path);
    Exit(PORT_AssetsLoad("IPKE"));
}

// refused (a ROM of another revision), then the right one (the launcher's Add Game again): its bytes
static void RefusedThenRight(void) {
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 7));
    Verdict(PORT_AssetsLoad("IPKE") < 0 && strstr(PORT_AssetsError(), "another revision") != NULL, 0,
            "rows: a ROM of another revision refused, the reason kept");
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sBlank, 3, 0x10, 16), 0, "rows: then the right ROM: its bytes");
}

// the flat layout's ROM folder (main_start.c: iOS's Documents, where the flat layout's ROM was extracted from), not the working
// directory: found there
static void RomInFolder(void) {
    char dir[300];

    snprintf(dir, sizeof(dir), "%s", Folder("flat"));
    RomIn(dir, "IPKE", 3);
    if (chdir(Folder("empty")) != 0) {
        printf("FAIL no empty folder\n");
    }
    unsetenv("BWPORT_ROM");
    PORT_AssetSetRomDir(dir);
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sBlank, 3, 0x10, 16), 0, "rows: the ROM in the flat layout's ROM folder");
}

// a module whose BLZ footer makes it wrap round 4 GB (a corrupt ROM): NULL, not a write past the buffer
static void UnblzWraps(void) {
    u8 m[32] = {0};
    unsigned n = 0;

    Le32(m + 24, 8);              // 8 compressed bytes
    m[27] = 8;                    // the footer's 8 bytes
    Le32(m + 28, 0xFFFFFFF0u);    // the growth
    Verdict(BwAsset_Unblz(m, sizeof(m), &n) == NULL, 0, "unblz: a footer whose size wraps round: refused");
}


// a ROM cut short inside its module (its header whole: it says the ROM is longer): refused as cut short, not read past its end
static void RomCutLater(void) {
    const char *full = Rom("IPKE", 3);
    char path[300];

    snprintf(path, sizeof(path), "%s/cutlater.nds", sDir);
    if (truncate(full, 0x200 + MOD_LEN / 2) != 0 || rename(full, path) != 0) {
        printf("FAIL can't cut the ROM\n");
    }
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", path);
    Exit(PORT_AssetsLoad("IPKE"));
}

// HeartGold, SoulSilver, then HeartGold again in one process (one image, the launcher's Games): HeartGold's own copies again
static void FillTwoGamesBack(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}, {"IPGE", 5, sCopies, 2}};
    Table(games, 2);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    PORT_AssetsLoad("IPKE");
    PORT_AssetsLoad("IPGE");
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sDst, 3, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8), 0,
            "fill: HeartGold, SoulSilver, then HeartGold again: HeartGold's own copies, not SoulSilver's");
}

// SoulSilver's copies written, then the image's protection not restored (mprotect failed): the load refused, and no game's own
// copies counted as there, so HeartGold after it fills its own again (review 2: they were taken as HeartGold's still)
static void FillRestoreFails(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}, {"IPGE", 5, sCopies, 2}};
    u8 *volatile vtab = (u8 *)(uintptr_t)bwfill_table;

    Table(games, 2);
    Le32(vtab + 28, 4);    // the region read-only (PF_R): each fill makes it writable, then read-only again
    sFakeProt = 1;
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    PORT_AssetsLoad("IPKE");
    sFailRestore = 1;
    Verdict(PORT_AssetsLoad("IPGE") < 0 && Same(sDst, 5, 0x20, 8), 0,
            "fill: SoulSilver's copies written, the protection not restored: refused");
    sFailRestore = 0;
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sDst, 3, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8), 0,
            "fill: then HeartGold: its own copies again, not SoulSilver's");
}

static int Zero(const u8 *p, unsigned n) {
    unsigned i;
    for (i = 0; i < n && p[i] == 0; i++) {
    }
    return i == n;
}

// the image's copies of another revision refused: nothing written (own or shared); then the right ROM: all of them
static void FillRefusedThenRight(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}};
    Table(games, 1);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 7));
    Verdict(PORT_AssetsLoad("IPKE") < 0 && Zero(sDst, sizeof(sDst)), 0, "fill: a ROM of another revision refused, nothing written");
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sDst, 3, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8), 0,
            "fill: then the right ROM: its own and shared copies");
}

// a ROM like Rom(code, seed) with n bytes of its module from off changed (another revision there only)
static const char *RomPatched(const char *code, int seed, unsigned off, unsigned n) {
    const char *path = Rom(code, seed);
    static char out[8][300];
    static int next;
    char *dst = out[next++ & 7];
    u8 bad[64];
    FILE *f;

    snprintf(dst, 300, "%s/%s_%d_p%x.nds", sDir, code, seed, off);
    rename(path, dst);
    memset(bad, 0x5a, sizeof(bad));
    f = fopen(dst, "r+b");
    fseek(f, 0x200 + off, SEEK_SET);
    fwrite(bad, 1, n, f);
    fclose(f);
    return dst;
}

// a load refused after it wrote: SoulSilver's ROM with the image's bytes right (its own copies written) and its rows' bytes of
// another revision. HeartGold after it, then the right SoulSilver: each with all of its own data, the shared copies HeartGold's
static void RefusedAfterWrite(void) {
    const FillGameSpec games[] = {{"IPKE", 3, sCopies, 2}, {"IPGE", 5, sCopies, 2}};
    Table(games, 2);
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetAdd("IPGE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    PORT_AssetsLoad("IPKE");
    PORT_AssetSetRom("IPGE", RomPatched("IPGE", 5, 0x30, 16));
    Verdict(PORT_AssetsLoad("IPGE") < 0 && Same(sDst, 5, 0x20, 8), 0, "refused after a write: SoulSilver's copies written, its rows refused");
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sDst, 3, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8) && Same(sBlank, 3, 0x10, 16), 0,
            "refused after a write: then HeartGold: its own copies, the shared ones and its rows");
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    Verdict(PORT_AssetsLoad("IPGE") == 1 && Same(sDst, 5, 0x20, 8) && Same(sDst + 16, 3, 0x40, 8) && Same(sBlank, 5, 0x30, 16), 0,
            "refused after a write: then the right SoulSilver: its own copies and rows, the shared ones HeartGold's");
}

// a game's second load (after another game's rows): the ROM there now is hashed too, not taken on trust
static void AgainChecksRows(void) {
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetAdd("IPGE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 3));
    PORT_AssetSetRom("IPGE", Rom("IPGE", 5));
    PORT_AssetsLoad("IPKE");
    PORT_AssetsLoad("IPGE");
    PORT_AssetSetRom("IPKE", Rom("IPKE", 7));    // (HeartGold's copy replaced by another revision meanwhile)
    Verdict(PORT_AssetsLoad("IPKE") < 0 && Same(sBlank, 5, 0x30, 16), 0, "rows: HeartGold again from another revision: refused");
}

// the launcher's copy cut short, then corrupt (another revision), each before a good ROM (BWPORT_ROM): the good one is used
static void BadCopyBeforeGood(void) {
    const char *good = RomIn(Folder("good"), "IPKE", 3);
    char cut[300];

    snprintf(cut, sizeof(cut), "%s/cutcopy.nds", sDir);
    rename(Rom("IPKE", 3), cut);
    if (truncate(cut, 0x200 + 0x20) != 0) {
        printf("FAIL can't cut the copy\n");
    }
    setenv("BWPORT_ROM", good, 1);
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", cut);
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sBlank, 3, 0x10, 16), 0, "find: a cut copy first, then a good ROM: the good one");
    unsetenv("BWPORT_ROM");
}

static void BadCopyBeforeGood2(void) {
    const char *good = RomIn(Folder("good2"), "IPKE", 3);

    setenv("BWPORT_ROM", good, 1);
    PORT_AssetAdd("IPKE", "blank", sBlank, sizeof(sBlank), NULL);
    PORT_AssetSetRom("IPKE", Rom("IPKE", 7));
    Verdict(PORT_AssetsLoad("IPKE") == 1 && Same(sBlank, 3, 0x10, 16), 0,
            "find: a copy of another revision first, then a good ROM: the good one");
    unsetenv("BWPORT_ROM");
}

// runs body in a child: its exit status (-1: no normal exit), its output in out
static int Child(void (*body)(void), char *out, size_t n) {
    int fd[2], status = 0;
    size_t k = 0;
    ssize_t r;
    pid_t pid;

    fflush(stdout);
    if (pipe(fd) != 0 || (pid = fork()) < 0) {
        return -1;
    }
    if (pid == 0) {
        close(fd[0]);
        dup2(fd[1], 1);
        sFails = 0;
        body();
        fflush(stdout);
        _exit(sFails);
    }
    close(fd[1]);
    while (k + 1 < n && (r = read(fd[0], out + k, n - 1 - k)) > 0) {
        k += (size_t)r;
    }
    out[k] = 0;
    close(fd[0]);
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

// a case whose child prints its own verdicts: its failures count
static void Verdicts(void (*body)(void)) {
    char out[8192];
    int st = Child(body, out, sizeof(out)), i;
    char *line;

    for (line = strtok(out, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        if (strncmp(line, "assets:", 7) != 0) {
            printf("%s\n", line);
        }
    }
    i = st < 0 ? 1 : st;
    if (st < 0) {
        printf("FAIL a case's process ended abnormally\n");
    }
    sFails += i;
}

// a case that wants the load refused: it comes back refused (no exit, no crash) with a message naming the cause
static void Refused(void (*body)(void), const char *what, const char *wantMsg, int item) {
    char out[8192];
    int st = Child(body, out, sizeof(out));
    char *msg = strstr(out, "bwport: ");

    if (msg != NULL) {
        msg[strcspn(msg, "\n")] = 0;
    }
    Verdict(st == REFUSED && (wantMsg == NULL || (msg != NULL && strstr(msg, wantMsg) != NULL)), item, "%s: refused (exit %d%s%s)",
            what, st, msg ? ", " : ", the load came back", msg ? msg : "");
}

int main(void) {
    char cmd[400];

    snprintf(sDir, sizeof(sDir), "%s/asset_test.XXXXXX", getenv("TMPDIR") ? getenv("TMPDIR") : "/tmp");
    if (mkdtemp(sDir) == NULL) {
        printf("FAIL no temporary folder\n");
        return 1;
    }
    Verdicts(RowsHgSsHg);
    Verdicts(FillTwoGames);
    Verdicts(FillNamesFilledBack);
    Refused(FillOtherRevision, "fill: a ROM of another revision (other bytes)", "another revision", 0);
    Refused(FillNoModuleBytes, "fill: a copy past the ROM module's end", "has no module 0", 0);
    Refused(FillGameMissing, "fill: a table with entries for other games but none for SoulSilver", NULL, 2);
    Refused(NoRom, "no ROM anywhere", "no ROM with the game code IPKE", 0);
    Refused(RomCut, "a ROM cut short after its game code", "is cut short", 0);
    Refused(RomCutLater, "a ROM cut short inside its module", "is cut short", 0);
    Verdicts(FillTwoGamesBack);
    Verdicts(FillRefusedThenRight);
    Verdicts(RefusedAfterWrite);
    Verdicts(FillRestoreFails);
    Verdicts(AgainChecksRows);
    Verdicts(BadCopyBeforeGood);
    Verdicts(BadCopyBeforeGood2);
    Verdicts(RefusedThenRight);
    Verdicts(RomInFolder);
    Verdicts(UnblzWraps);
    snprintf(cmd, sizeof(cmd), "rm -rf '%s'", sDir);
    if (system(cmd) != 0) {
        printf("note: %s not removed\n", sDir);
    }
    printf(sFails == 0 ? "PASS\n" : "FAIL (%d)\n", sFails);
    return sFails != 0;
}
