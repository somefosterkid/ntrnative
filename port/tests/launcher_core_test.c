// Unit tests of the launcher core (port/src/launcher_core.c) on synthetic files, no ROM and no game. port/tests/
// run_launcher_core_test.sh builds it three times (every game in the table; Black and White; Black alone) and runs each:
// - ROM identification (LC_ImportRom): each game of the table by its header's code; another region and an unknown code are
//   refused by name, a header with a bad CRC, a short file and one bigger than its chip as no clean DS ROM; a file that is not
//   the supported dump (another revision: the header's byte 0x1E, or any other byte) by its sha1, and nothing is left behind;
//   a trimmed dump hashes as the full chip padded with 0xFF.
// - save validation per family (LC_CheckSave): Black, White and Black 2, White 2 (one 16-byte footer ending each copy: the
//   save's end at +4, the magic 0x31053527 at +8; src/system/save_table.c), Platinum (pret's 20-byte SaveBlockFooter ending
//   each of its two blocks), HeartGold and SoulSilver (pret's SaveChunkFooter, third_party/pokeheartgold/include/save.h and
//   src/save.c: 16 bytes ending each of two chunks: the save counter, the chunk's size at +4, the magic 0x20060623 at +8, the
//   slot at +12; the general chunk 0xf628 bytes at 0, the boxes 0x12310 bytes at 0xf700 (rounded up to 0x100), the two
//   copies 0x40000 apart).
// - LC_PlayableNames and LC_Edition, into small buffers too.
// A check of an item of the rev1 review that is not fixed yet (sOpen) prints "xfail" and passes; once fixed it prints XPASS
// and fails: then remove the item from sOpen.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "launcher_core.h"

typedef unsigned char u8;

static const int sOpen[] = {0};    // the rev1 review's items still open: none (item 1 fixed by lcfix1)
static u8 sSave[LC_SAVE_SIZE];
static int sFails;
static char sRoot[256];

// the core's test script can fetch covers (port/src/launcher_cover.c, the network): not linked here
int LC_FetchCover(const LC_Game *g, char *err, size_t n) {
    return -1;
}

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
    sFails += open ? ok : !ok;
}

static void Put32(u8 *p, unsigned v) {
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

// ---------------------------------------------------------------- saves

// Black, White, Black 2, White 2: the footer ending the copy at `copy`, the save's end `end` (0x23f9c; 0x25fa4)
static void Gen5(unsigned copy, unsigned end) {
    u8 *f = sSave + copy + end - 16;
    Put32(f + 4, end);
    Put32(f + 8, 0x31053527);
}

// Platinum: a block's 20-byte footer, the block ending at `end` in the copy
static void Plat(unsigned copy, unsigned end, unsigned size, unsigned id) {
    u8 *f = sSave + copy + end - 20;
    Put32(f, 7);
    Put32(f + 4, 3);
    Put32(f + 8, size);
    Put32(f + 12, 0x20060623);
    f[16] = id;
    {   // the CRC-16 (CCITT, start 0xffff) of the block before the footer, at +18 (Diamond's and Pearl's are checked by it)
        unsigned c = 0xffff, i, k;
        for (i = 0; i < size - 20; i++) {
            c ^= (unsigned)(f - (size - 20))[i] << 8;
            for (k = 0; k < 8; k++) {
                c = (c & 0x8000 ? c << 1 ^ 0x1021 : c << 1) & 0xffff;
            }
        }
        f[18] = c;
        f[19] = c >> 8;
    }
}

// HeartGold, SoulSilver: a chunk's 16-byte footer, the chunk at `start` of `size` bytes in the copy
static void Hgss(unsigned copy, unsigned start, unsigned size, unsigned slot) {
    u8 *f = sSave + copy + start + size - 16;
    Put32(f, 9);
    Put32(f + 4, size);
    Put32(f + 8, 0x20060623);
    f[12] = slot;
    f[13] = 0;
}

static void HgssSave(unsigned generalCopy, unsigned boxesCopy) {
    memset(sSave, 0, sizeof(sSave));
    Hgss(generalCopy, 0, 0xf628, 0);
    Hgss(boxesCopy, 0xf700, 0x12310, 1);
}

// Diamond, Pearl: the same 20-byte footer as Platinum's; the general block ends at 0xc100, the boxes' at 0x1e2e0
static void DpSave(unsigned generalCopy, unsigned boxesCopy) {
    memset(sSave, 0, sizeof(sSave));
    Plat(generalCopy, 0xc100, 0xc100, 0);
    Plat(boxesCopy, 0x1e2e0, 0x121e0, 1);
}

static void Check(const char *what, const char *code, int want, const char *wantMsg, int item) {
    char err[200] = "";
    const LC_Game *g = LC_GameByCode(code);
    int r;

    if (g == NULL) {
        return;    // not in this build's table
    }
    r = LC_CheckSave(g, sSave, sizeof(sSave), err, sizeof(err));
    Verdict(r == want && (wantMsg == NULL || strstr(err, wantMsg) != NULL), item, "%s as %s: %d %s (want %d%s%s)", what, code,
            r, err, want, wantMsg ? " " : "", wantMsg ? wantMsg : "");
}

// the save in sSave is game `from`'s: checked as game `code` it is refused by name (when both are in this build's table)
static void Cross(const char *from, const char *code, int item) {
    const LC_Game *f = LC_GameByCode(from), *g = LC_GameByCode(code);
    char what[80], msg[120];

    if (f != NULL && g != NULL) {
        snprintf(what, sizeof(what), "a %s save", f->shortName);
        snprintf(msg, sizeof(msg), "This is a %s save, not a %s save.", f->title, g->title);
        Check(what, code, -3, msg, item);
    }
}

static void Saves(void) {
    static const char *const codes[] = {"IRBO", "IRAO", "IREO", "IRDO", "CPUE", "IPKE", "IPGE", "ADAE", "APAE"};
    int i;
    char err[200];

    for (i = 0; i < 9; i++) {
        memset(sSave, 0xff, sizeof(sSave));
        Check("all 0xff (a new game)", codes[i], LC_SAVE_NEW, NULL, 0);
        memset(sSave, 0, sizeof(sSave));
        Check("all zeros", codes[i], -2, "holds no Pokemon", 0);
    }
    Verdict(LC_CheckSave(LC_GameByCode("IRBO"), sSave, 1000, err, sizeof(err)) == -1 && strstr(err, "524288") != NULL, 0,
            "a file of the wrong size: %s", err);

    // Black and White: one layout, so each takes the other's save
    memset(sSave, 0, sizeof(sSave));
    Gen5(0, 0x23f9c);
    Check("a Black save (main copy)", "IRBO", LC_SAVE_GOOD, NULL, 0);
    Check("a Black save (main copy)", "IRAO", LC_SAVE_GOOD, NULL, 0);
    Cross("IRBO", "IREO", 0);
    Cross("IRBO", "CPUE", 0);
    Cross("IRBO", "IPKE", 0);
    memset(sSave, 0, sizeof(sSave));
    Gen5(0x24000, 0x23f9c);
    Check("a Black save (backup copy)", "IRBO", LC_SAVE_GOOD, NULL, 0);
    memset(sSave, 0, sizeof(sSave));
    Gen5(0, 0x23f9c);
    Put32(sSave + 0x23f9c - 16 + 4, 0x23f98);
    Check("a Black footer stating another end", "IRBO", -2, NULL, 0);
    memset(sSave, 0, sizeof(sSave));
    Gen5(0, 0x23f9c);
    Put32(sSave + 0x23f9c - 16 + 8, 0x31053528);
    Check("a Black footer with another magic", "IRBO", -2, NULL, 0);

    // Black 2 and White 2: the same footer, another end and backup offset
    memset(sSave, 0, sizeof(sSave));
    Gen5(0, 0x25fa4);
    Check("a Black 2 save (main copy)", "IREO", LC_SAVE_GOOD, NULL, 0);
    Check("a Black 2 save (main copy)", "IRDO", LC_SAVE_GOOD, NULL, 0);
    Cross("IREO", "IRBO", 0);
    memset(sSave, 0, sizeof(sSave));
    Gen5(0x26000, 0x25fa4);
    Check("a Black 2 save (backup copy)", "IRDO", LC_SAVE_GOOD, NULL, 0);
    memset(sSave, 0, sizeof(sSave));
    Gen5(0x24000, 0x25fa4);
    Check("a Black 2 footer at Black's backup offset", "IREO", -2, NULL, 0);

    // Platinum: both blocks' footers, each in either copy
    memset(sSave, 0, sizeof(sSave));
    Plat(0, 0xcf2c, 0xcf2c, 0);
    Plat(0x40000, 0x1f110, 0x121e4, 1);
    Check("a Platinum save (blocks in different copies)", "CPUE", LC_SAVE_GOOD, NULL, 0);
    Cross("CPUE", "IPKE", 0);
    Cross("CPUE", "IRBO", 0);
    memset(sSave, 0, sizeof(sSave));
    Plat(0, 0xcf2c, 0xcf2c, 0);
    Check("a Platinum save without the boxes' footer", "CPUE", -2, NULL, 0);

    // HeartGold and SoulSilver: one layout (the same module), a footer ending each chunk, each chunk in either copy
    HgssSave(0, 0);
    Check("a HeartGold save (main copy)", "IPKE", LC_SAVE_GOOD, NULL, 1);
    Check("a HeartGold save (main copy)", "IPGE", LC_SAVE_GOOD, NULL, 1);
    Cross("IPKE", "CPUE", 1);
    Cross("IPKE", "IRBO", 1);
    HgssSave(0x40000, 0x40000);
    Check("a HeartGold save (backup copy)", "IPKE", LC_SAVE_GOOD, NULL, 1);
    HgssSave(0x40000, 0);
    Check("a SoulSilver save (chunks in different copies)", "IPGE", LC_SAVE_GOOD, NULL, 1);
    memset(sSave, 0, sizeof(sSave));
    Hgss(0, 0, 0xf628, 0);
    Check("a HeartGold save without the boxes' footer", "IPKE", -2, NULL, 0);
    HgssSave(0, 0);
    sSave[0xf700 + 0x12310 - 16 + 12] = 0;
    Check("a HeartGold save, the boxes' chunk in slot 0", "IPKE", -2, NULL, 0);

    // Diamond and Pearl (the decomp's save.c: 20-byte footers as Platinum's, the blocks 0xc100 and 0x121e0 bytes): one layout, each
    // block in either copy, refused by name as other games' saves and the others' as theirs
    DpSave(0, 0);
    Check("a Diamond save (main copy)", "ADAE", LC_SAVE_GOOD, NULL, 1);
    Check("a Diamond save (main copy)", "APAE", LC_SAVE_GOOD, NULL, 1);
    Cross("ADAE", "CPUE", 1);
    Cross("ADAE", "IPKE", 1);
    Cross("ADAE", "IRBO", 1);
    DpSave(0x40000, 0x40000);
    Check("a Diamond save (backup copy)", "ADAE", LC_SAVE_GOOD, NULL, 1);
    DpSave(0x40000, 0);
    Check("a Pearl save (blocks in different copies)", "APAE", LC_SAVE_GOOD, NULL, 1);
    memset(sSave, 0, sizeof(sSave));
    Plat(0, 0xc100, 0xc100, 0);
    Check("a Diamond save without the boxes' footer", "ADAE", -2, NULL, 0);
    DpSave(0, 0);
    sSave[0x1e2e0 - 20 + 16] = 0;
    Check("a Diamond save, the boxes' block numbered 0", "ADAE", -2, NULL, 0);
    HgssSave(0, 0);
    Cross("IPKE", "ADAE", 1);
    memset(sSave, 0, sizeof(sSave));
    Plat(0, 0xcf2c, 0xcf2c, 0);
    Plat(0, 0x1f110, 0x121e4, 1);
    Cross("CPUE", "ADAE", 1);
    HgssSave(0, 0);
    Put32(sSave + 0xf700 + 0x12310 - 16 + 4, 0x12300);
    Check("a HeartGold save, the boxes' size wrong", "IPKE", -2, NULL, 0);
    memset(sSave, 0, sizeof(sSave));
    Hgss(0, 0, 0xf628, 0);
    Hgss(0, 0xf628, 0x12310, 1);
    Check("a HeartGold save, the boxes right after the general chunk (not at 0xf700)", "IPKE", -2, NULL, 0);
}

// ---------------------------------------------------------------- ROMs

static unsigned Crc16(const u8 *p, size_t n) {    // CRC-16/MODBUS, the header's at 0x15E
    unsigned crc = 0xffff;
    int b;

    while (n-- > 0) {
        crc ^= *p++;
        for (b = 0; b < 8; b++) {
            crc = crc & 1 ? (crc >> 1) ^ 0xa001 : crc >> 1;
        }
    }
    return crc;
}

// a synthetic ROM: a header with the code, revision and chip size 0x20000 << chipShift, then `size` bytes in all, `fill` after it
static const char *Rom(const char *name, const char *code, int rev, long size, int fill, int badCrc) {
    static char path[512];
    u8 h[0x200];
    unsigned crc;
    FILE *f;
    long i;

    memset(h, 0, sizeof(h));
    memcpy(h, "SYNTHETIC", 9);
    memcpy(h + 0x0c, code, 4);
    h[0x14] = 0;
    h[0x1e] = rev;
    crc = Crc16(h, 0x15e) ^ (badCrc ? 1 : 0);
    h[0x15e] = crc;
    h[0x15f] = crc >> 8;
    snprintf(path, sizeof(path), "%s/%s", sRoot, name);
    f = fopen(path, "wb");
    fwrite(h, 1, size < (long)sizeof(h) ? (size_t)size : sizeof(h), f);
    for (i = sizeof(h); i < size; i++) {
        fputc(fill, f);
    }
    fclose(f);
    return path;
}

static int Exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static int Import(const char *path, char *err, size_t n) {
    const LC_Game *g = NULL;
    err[0] = 0;
    return LC_ImportRom(path, &g, err, n);
}

static void Sha1Of(const char *err, char out[41]) {
    const char *p = strstr(err, "(sha1 ");
    snprintf(out, 41, "%s", p != NULL ? p + 6 : "");
}

static void Roms(void) {
    int count, i, r;
    const LC_Game *all = LC_Games(&count);
    char err[400], want[200], dir[600], code[5], a[41], b[41], c[41];

    for (i = 0; i < count; i++) {
        const LC_Game *g = &all[i];
        int rev;
        for (rev = 0; rev < 2; rev++) {
            r = Import(Rom("x.nds", g->code, rev, 0x200, 0xff, 0), err, sizeof(err));
            snprintf(dir, sizeof(dir), "%s/%s", sRoot, g->folder);
            if (g->sha1[0] == NULL) {
                snprintf(want, sizeof(want), "%s (%s) is not playable in this build yet", g->title, g->code);
                Verdict(r == -2 && strstr(err, want) != NULL, 0, "%s rev %d, not playable here: %d %s", g->code, rev, r, err);
            } else {
                snprintf(want, sizeof(want), "This %s ROM is not the supported dump", g->title);
                Verdict(r == -3 && strstr(err, want) != NULL && !Exists(dir) && !LC_HasRom(g), 0,
                        "%s rev %d, not the supported dump: refused by sha1, nothing left: %d %s", g->code, rev, r, err);
            }
        }
        memcpy(code, g->code, 4);
        code[3] = 'J';
        code[4] = 0;
        r = Import(Rom("x.nds", code, 0, 0x200, 0xff, 0), err, sizeof(err));
        snprintf(want, sizeof(want), "This is %s (Japan, %s)", g->title, code);
        Verdict(r == -2 && strstr(err, want) != NULL, 0, "%s's Japanese code: %d %s", g->code, r, err);
    }
    r = Import(Rom("x.nds", "ABCD", 0, 0x200, 0xff, 0), err, sizeof(err));
    Verdict(r == -2 && strstr(err, "(ABCD), a game this build doesn't play") != NULL, 0, "an unknown code: %d %s", r, err);
    r = Import(Rom("x.nds", "IRBO", 0, 0x200, 0xff, 1), err, sizeof(err));
    Verdict(r == -2 && strstr(err, "not a DS ROM") != NULL, 0, "a header with a bad CRC: %d %s", r, err);
    r = Import(Rom("x.nds", "IRBO", 0, 0x100, 0xff, 0), err, sizeof(err));
    Verdict(r == -2 && strstr(err, "not a DS ROM") != NULL, 0, "a file shorter than a header: %d %s", r, err);
    r = Import(Rom("x.nds", "IRBO", 0, 0x20001, 0xff, 0), err, sizeof(err));
    Verdict(r == -2 && strstr(err, "bigger than its chip") != NULL, 0, "a file bigger than its chip: %d %s", r, err);
    snprintf(dir, sizeof(dir), "%s/missing.nds", sRoot);
    r = Import(dir, err, sizeof(err));
    Verdict(r == -1, 0, "a missing file: %d %s", r, err);

    // a trimmed dump hashes as the chip padded with 0xFF: the same sha1 as the full file; another byte gives another one
    Import(Rom("x.nds", "IRBO", 0, 0x200, 0xff, 0), err, sizeof(err));
    Sha1Of(err, a);
    Import(Rom("x.nds", "IRBO", 0, 0x20000, 0xff, 0), err, sizeof(err));
    Sha1Of(err, b);
    Import(Rom("x.nds", "IRBO", 0, 0x20000, 0x00, 0), err, sizeof(err));
    Sha1Of(err, c);
    Verdict(strlen(a) == 40 && strcmp(a, b) == 0 && strcmp(a, c) != 0, 0, "a trimmed dump's sha1 is the full chip's: %s %s %s",
            a, b, c);
}

// ---------------------------------------------------------------- names

static void Names(void) {
    static const struct {
        const char *code, *edition;
    } eds[] = {
        {"IRBO", "USA / Europe  \xc2\xb7  NDSi Enhanced"}, {"IRAO", "USA / Europe  \xc2\xb7  NDSi Enhanced"},
        {"IREO", "USA / Europe  \xc2\xb7  NDSi Enhanced"}, {"IRDO", "USA / Europe  \xc2\xb7  NDSi Enhanced"},
        {"CPUE", "USA  \xc2\xb7  Rev 1"}, {"IPKE", "USA"}, {"IPGE", "USA"},
        {"ADAE", "USA  \xc2\xb7  Rev 5"}, {"APAE", "USA  \xc2\xb7  Rev 5"},
    };
#if defined(BWPORT_WHITE) && defined(BWPORT_B2) && defined(BWPORT_W2) && defined(BWPORT_PLAT) && defined(BWPORT_HG) && defined(BWPORT_DP)
    const char *names = "Black, White, Black 2, White 2, Platinum, HeartGold, SoulSilver, Diamond and Pearl";
#elif defined(BWPORT_WHITE) && defined(BWPORT_B2) && defined(BWPORT_W2) && defined(BWPORT_PLAT) && defined(BWPORT_HG)
    const char *names = "Black, White, Black 2, White 2, Platinum, HeartGold and SoulSilver";
#elif defined(BWPORT_WHITE)
    const char *names = "Black and White";
#else
    const char *names = "Black";
#endif
    char line[200], small[16];
    size_t i;
    int k, ok;

    for (i = 0; i < sizeof(eds) / sizeof(eds[0]); i++) {
        const LC_Game *g = LC_GameByCode(eds[i].code);
        if (g != NULL) {
            LC_Edition(g, line, sizeof(line));
            Verdict(strcmp(line, eds[i].edition) == 0, 0, "the edition line of %s: %s", eds[i].code, line);
        }
    }
    LC_PlayableNames(line, sizeof(line));
    Verdict(strcmp(line, names) == 0, 0, "the playable names: %s", line);

    // a small buffer: cut, terminated, nothing written past it
    for (k = 1; k <= 8; k += 7) {
        memset(small, '#', sizeof(small));
        LC_PlayableNames(small, (size_t)k);
        ok = memchr(small, 0, (size_t)k) != NULL && strncmp(small, names, strlen(small)) == 0 && small[k] == '#';
        memset(small, '#', sizeof(small));
        LC_Edition(LC_GameByCode("IRBO"), small, (size_t)k);
        ok &= memchr(small, 0, (size_t)k) != NULL && strncmp(small, eds[0].edition, strlen(small)) == 0 && small[k] == '#';
        Verdict(ok, 0, "the names and the edition into %d bytes", k);
    }
}


// ---------------------------------------------------------------- the old layout's save (docs/launcher.md, section 6)
// The iOS flat layout (save.bin in Documents, the root; the ROM's files in the hidden working directory) whose ROM was deleted or
// replaced before the launcher's migration could run: the save waits at the root, and moves into Black's folder when Black's ROM
// comes back, through Add Game (LC_ImportRom) or at the root (LC_Migrate at start), also after other games were added first; a
// save Black's folder has is never overwritten, another game's save.bin is not taken for Black's. Synthetic ROMs with a file
// table pass as the supported dumps here (LC_TEST_DUMPS).
static int sAcceptDumps;

int LC_TestDump(const LC_Game *g, const char *hex) {
    (void)g, (void)hex;
    return sAcceptDumps;
}

// a ROM with one file at its root, "a" (16 bytes of fill)
static const char *FsRom(const char *dir, const char *name, const char *code, int fill) {
    static char paths[8][600];
    static int next;
    char *path = paths[next++ & 7];
    u8 img[0x250];
    unsigned crc;
    FILE *f;

    memset(img, 0, sizeof(img));
    memcpy(img, "SYNTHETIC", 9);
    memcpy(img + 0x0c, code, 4);
    Put32(img + 0x40, 0x200);           // the FNT: directory 0's entries at +8, its first file 0
    Put32(img + 0x44, 0x10);
    Put32(img + 0x48, 0x220);           // the FAT: file 0 at 0x240-0x250
    Put32(img + 0x4c, 8);
    Put32(img + 0x200, 8);
    Put32(img + 0x204, 0x00010000);
    img[0x208] = 1;
    img[0x209] = 'a';
    Put32(img + 0x220, 0x240);
    Put32(img + 0x224, 0x250);
    memset(img + 0x240, fill, 16);
    crc = Crc16(img, 0x15e);
    img[0x15e] = crc;
    img[0x15f] = crc >> 8;
    snprintf(path, 600, "%s/%s", dir, name);
    f = fopen(path, "wb");
    fwrite(img, 1, sizeof(img), f);
    fclose(f);
    return path;
}

static void PutFile(const char *path, const u8 *d, size_t n) {
    FILE *f = fopen(path, "wb");
    fwrite(d, 1, n, f);
    fclose(f);
}

// the file holds n bytes equal to d
static int Holds(const char *path, const u8 *d, size_t n) {
    static u8 buf[LC_SAVE_SIZE + 1];
    FILE *f = fopen(path, "rb");
    size_t k;

    if (f == NULL) {
        return 0;
    }
    k = fread(buf, 1, sizeof(buf), f);
    fclose(f);
    return k == n && memcmp(buf, d, n) == 0;
}

static char sR[400], sW[400];    // the case's root (Documents) and working directory

// a new iOS-like pair of folders with the flat layout in them: save.bin (Black's, sSave) at the root, Black's ROM's files in the
// working directory (from a ROM since deleted) and the link to the save there; extra: another game's files there instead
static void FlatLayout(const char *name, const char *otherCode) {
    char path[600];
    const char *rom;

    snprintf(sR, sizeof(sR), "%s/%s", sRoot, name);
    mkdir(sR, 0755);
    snprintf(sR, sizeof(sR), "%s/%s/Documents", sRoot, name);
    snprintf(sW, sizeof(sW), "%s/%s/work", sRoot, name);
    mkdir(sR, 0755);
    mkdir(sW, 0755);
    memset(sSave, 0, sizeof(sSave));
    Gen5(0, 0x23f9c);
    sSave[100] = 0x42;    // (this save's own bytes)
    snprintf(path, sizeof(path), "%s/save.bin", sR);
    PutFile(path, sSave, sizeof(sSave));
    rom = FsRom(sW, "gone.nds", otherCode != NULL ? otherCode : "IRBO", otherCode != NULL ? 0x77 : 0x11);
    LC_ExtractRom(rom, sW);
    remove(rom);
    snprintf(path, sizeof(path), "%s/save.bin", sW);
    if (symlink("../Documents/save.bin", path) != 0) {
        printf("note: no link to the save\n");
    }
    LC_Init(sR, sW);
}

// Black's folder has the save (and its copy in backups), the root has none, the link is gone
static int Carried(void) {
    char path[600], copy[600], link[600];
    snprintf(path, sizeof(path), "%s/%s/save.bin", sR, LC_Games(&(int){0})[0].folder);
    snprintf(copy, sizeof(copy), "%s/%s/backups/save-before-launcher.bin", sR, LC_Games(&(int){0})[0].folder);
    snprintf(link, sizeof(link), "%s/save.bin", sW);
    return Holds(path, sSave, sizeof(sSave)) && Holds(copy, sSave, sizeof(sSave)) && !Exists(link) && !LC_OldSaveWaits() &&
           ({ snprintf(link, sizeof(link), "%s/save.bin", sR); !Exists(link); });
}

// the save still waits at the root, its bytes as they were
static int Waits(void) {
    char path[600];
    snprintf(path, sizeof(path), "%s/save.bin", sR);
    return Holds(path, sSave, sizeof(sSave)) && LC_OldSaveWaits();
}

// another playable game of this build (White, else Black 2): imported first, so the flat layout ends (LC_IsFlat), or NULL
static const char *OtherGame(void) {
    const char *codes[] = {"IRAO", "IREO"};
    int i;
    for (i = 0; i < 2; i++) {
        const LC_Game *g = LC_GameByCode(codes[i]);
        if (g != NULL && g->sha1[0] != NULL) {
            return codes[i];
        }
    }
    return NULL;
}

static void OldSave(void) {
    char err[600], dir[600], path[600], away[600], note[600];
    const char *other = OtherGame();
    const LC_Game *black = LC_GameByCode("IRBO");
    int r, k;

    sAcceptDumps = 1;
    snprintf(away, sizeof(away), "%s/away", sRoot);    // where the player's ROMs are (Files), outside the root
    mkdir(away, 0755);

    // A: the ROM deleted; the migration can't run: the save waits. Another game added, then Black's ROM through Add Game
    FlatLayout("A", NULL);
    Verdict(LC_IsFlat() && LC_OldSaveWaits(), 0, "old save: a flat layout without its ROM: the save waits");
    r = LC_Migrate(err, sizeof(err));
    Verdict(r == -1 && strstr(err, "is kept") != NULL && Waits(), 0, "old save: the migration can't run: %d, the save kept (%s)", r, err);
    if (other != NULL) {
        r = Import(FsRom(away, "other.nds", other, 0x22), err, sizeof(err));
        Verdict(r == 0 && !LC_IsFlat() && Waits(), 0, "old save: %s added first: no flat layout now, the save still waits", other);
        r = LC_Migrate(err, sizeof(err));
        Verdict(r == -1 && Waits(), 0, "old save: the next start: still waiting (%d)", r);
    }
    r = Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
    Verdict(r == 0 && Carried(), 0, "old save: Black's ROM through Add Game: the save moved into Black's folder (%d %s)", r, err);

    // B: the same, then Black's ROM put back at the root (Files) instead: the start's migration moves it all
    FlatLayout("B", NULL);
    LC_Migrate(err, sizeof(err));
    if (other != NULL) {
        Import(FsRom(away, "other.nds", other, 0x22), err, sizeof(err));
    }
    FsRom(sR, "Pokemon Black.nds", "IRBO", 0x11);
    r = LC_Migrate(err, sizeof(err));
    snprintf(path, sizeof(path), "%s/%s/a", sW, black->folder);
    Verdict(r == 0 && Carried() && LC_HasRom(black) && LC_HasFiles(black) && Holds(path, (const u8 *)"\x11\x11\x11\x11\x11\x11\x11\x11"
            "\x11\x11\x11\x11\x11\x11\x11\x11", 16), 0, "old save: Black's ROM back at the root%s: migrated with the save (%d %s)",
            other != NULL ? " after another game" : "", r, err);

    // C: the ROM was replaced by another game's, which the flat layout extracted: its files stay, Black's are extracted
    FlatLayout("C", "IPKE");
    FsRom(sR, "Pokemon Black.nds", "IRBO", 0x11);
    r = LC_Migrate(err, sizeof(err));
    snprintf(path, sizeof(path), "%s/%s/a", sW, black->folder);
    snprintf(dir, sizeof(dir), "%s/a", sW);
    Verdict(r == 0 && Carried() && Holds(path, (const u8 *)"\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11\x11", 16) &&
            Holds(dir, (const u8 *)"\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77", 16), 0,
            "old save: another game's files in the working directory: not moved into Black's folder (%d %s)", r, err);

    // D: Black's folder has a save of its own: neither save is touched
    FlatLayout("D", NULL);
    LC_GameDir(black, dir, sizeof(dir));
    mkdir(dir, 0755);
    snprintf(path, sizeof(path), "%s/save.bin", dir);
    sSave[100] = 0x43;
    PutFile(path, sSave, sizeof(sSave));
    r = Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
    snprintf(dir, sizeof(dir), "%s/save.bin", sR);
    Verdict(r == 0 && !LC_OldSaveWaits() && Holds(path, sSave, sizeof(sSave)) && (sSave[100] = 0x42, Holds(dir, sSave, sizeof(sSave))), 0,
            "old save: Black's folder has its own save: both kept as they were");

    // E: save.bin at the root is another game's (HeartGold's): not taken for Black's
    if (LC_GameByCode("IPKE") != NULL) {
        FlatLayout("E", NULL);
        HgssSave(0, 0);
        snprintf(path, sizeof(path), "%s/save.bin", sR);
        PutFile(path, sSave, sizeof(sSave));
        r = Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
        Verdict(r == 0 && !LC_OldSaveWaits() && Holds(path, sSave, sizeof(sSave)), 0,
                "old save: a HeartGold save.bin at the root: not carried into Black's folder");
    }

    // F: Add Game of Black's ROM while the save can't be copied (Black's backups folder read-only, as a full disk would do): the
    // game is added, with the note that the save is still at the root; it still waits, and Black doesn't start without it. The
    // next start fails again (the same note), then carries it once it can
    FlatLayout("F", NULL);
    LC_GameDir(black, dir, sizeof(dir));
    mkdir(dir, 0755);
    snprintf(path, sizeof(path), "%s/backups", dir);
    mkdir(path, 0555);
    r = Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
    Verdict(r == 0 && LC_HasRom(black) && strstr(err, "still there") != NULL && Waits() && !LC_HasSave(black), 0,
            "carry fails at Add Game: added, the note says the save is still there, it waits (%d %s)", r, err);
    Verdict(LC_ReadyToPlay(black, note, sizeof(note)) == -1 && strstr(note, "still there") != NULL && Waits() &&
            (other == NULL || LC_ReadyToPlay(LC_GameByCode(other), note, sizeof(note)) == 0), 0,
            "carry fails: Black doesn't start (the move tried again), other games do");
    r = LC_StartOld(NULL, err, sizeof(err));
    Verdict(r == 0 && strstr(err, "still there") != NULL && Waits(), 0, "carry fails: the next start, still failing: the launcher's note");
    chmod(path, 0755);
    r = LC_StartOld(NULL, err, sizeof(err));
    Verdict(r == 0 && Carried() && LC_ReadyToPlay(black, note, sizeof(note)) == 0, 0,
            "carry fails, then the next start can: carried (%d %s)", r, err);

    // G: the same failure, then Play of Black once it can: Play carries it first
    FlatLayout("G", NULL);
    LC_GameDir(black, dir, sizeof(dir));
    mkdir(dir, 0755);
    snprintf(path, sizeof(path), "%s/backups", dir);
    mkdir(path, 0555);
    Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
    chmod(path, 0755);
    Verdict(LC_ReadyToPlay(black, note, sizeof(note)) == 0 && Carried(), 0, "carry fails, then Play of Black: carried first (%s)", note);

    // H: an earlier copy in backups with other bytes stays as it is; the save's own checked copy goes beside it (dated). The
    // same bytes there already: that copy serves, nothing new
    for (r = 0; r < 2; r++) {
        LC_BackupInfo b[8];
        int k, n, moved = 0, dated = 0;
        FlatLayout(r == 0 ? "H" : "H2", NULL);
        LC_GameDir(black, dir, sizeof(dir));
        mkdir(dir, 0755);
        snprintf(path, sizeof(path), "%s/backups", dir);
        mkdir(path, 0755);
        snprintf(path, sizeof(path), "%s/backups/save-before-launcher.bin", dir);
        sSave[100] = r == 0 ? 0x55 : 0x42;
        PutFile(path, sSave, sizeof(sSave));
        sSave[100] = 0x42;
        Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
        n = LC_ListBackups(black, b, 8);
        for (k = 0; k < n; k++) {
            char p2[700];
            snprintf(p2, sizeof(p2), "%s/backups/%s", dir, b[k].name);
            moved += b[k].kind == LC_BACKUP_MIGRATION;
            dated += b[k].kind == LC_BACKUP_MIGRATION && strcmp(b[k].name, "save-before-launcher.bin") != 0 && Holds(p2, sSave, sizeof(sSave));
        }
        sSave[100] = r == 0 ? 0x55 : 0x42;
        k = Holds(path, sSave, sizeof(sSave));
        sSave[100] = 0x42;
        snprintf(path, sizeof(path), "%s/save.bin", dir);
        Verdict(Holds(path, sSave, sizeof(sSave)) && !LC_OldSaveWaits() && k && moved == (r == 0 ? 2 : 1) && dated == (r == 0), 0,
                r == 0 ? "carry: an earlier copy of other bytes kept, a dated copy of the save beside it (%d copies)"
                       : "carry: an earlier copy of the same bytes serves (%d copies)", moved);
    }

    // I: something at Black's save.bin that isn't a save (a dangling link): the move never goes over it, the save waits
    FlatLayout("I", NULL);
    LC_GameDir(black, dir, sizeof(dir));
    mkdir(dir, 0755);
    snprintf(path, sizeof(path), "%s/save.bin", dir);
    symlink("nowhere", path);
    r = Import(FsRom(away, "black.nds", "IRBO", 0x11), err, sizeof(err));
    {
        struct stat st;
        Verdict(r == 0 && strstr(err, "named save.bin") != NULL && Waits() && lstat(path, &st) == 0 && S_ISLNK(st.st_mode), 0,
                "carry: never over a name already there (a link): the save waits (%s)", err);
    }

    // J: Black's and White's saves have the same footers; the version in the save tells them apart. A White save.bin at the
    // root is not taken for Black's (also in a build without White), Black's is
    FlatLayout("J", NULL);
    snprintf(path, sizeof(path), "%s/save.bin", sR);
    sSave[0x1941F] = 20;
    PutFile(path, sSave, sizeof(sSave));
    r = !LC_OldSaveWaits();
    sSave[0x1941F] = 21;
    PutFile(path, sSave, sizeof(sSave));
    Verdict(r && LC_OldSaveWaits(), 0, "old save: a White save.bin (version 20) doesn't wait for Black's ROM, Black's (21) does");
    sSave[0x1941F] = 0;

    // K: the flat layout's save.bin is another game's (White's; it ran White's ROM), and Black's ROM is put at the root: the
    // migration moves Black's files, the save stays at the root as it is, and the note says so
    FlatLayout("K", NULL);
    snprintf(path, sizeof(path), "%s/save.bin", sR);
    sSave[0x1941F] = 20;
    PutFile(path, sSave, sizeof(sSave));
    FsRom(sR, "Pokemon Black.nds", "IRBO", 0x11);
    r = LC_Migrate(err, sizeof(err));
    LC_GameDir(black, dir, sizeof(dir));
    snprintf(note, sizeof(note), "%s/backups/save-before-launcher.bin", dir);
    Verdict(r == 0 && LC_HasRom(black) && LC_HasFiles(black) && !LC_HasSave(black) && Holds(path, sSave, sizeof(sSave)) &&
            !Exists(note) && strstr(err, "Pokemon White save") != NULL && !LC_IsFlat() && !LC_OldSaveWaits(), 0,
            "migration: another game's save.bin stays at the root, Black's files move (%d %s)", r, err);
    sSave[0x1941F] = 0;

    // K2: the reviewer's case, a HeartGold save.bin (the flat layout ran HeartGold's ROM), then Black's ROM at the root
    if (LC_GameByCode("IPKE") != NULL) {
        FlatLayout("K2", NULL);
        HgssSave(0, 0);
        snprintf(path, sizeof(path), "%s/save.bin", sR);
        PutFile(path, sSave, sizeof(sSave));
        FsRom(sR, "Pokemon Black.nds", "IRBO", 0x11);
        r = LC_Migrate(err, sizeof(err));
        Verdict(r == 0 && LC_HasRom(black) && !LC_HasSave(black) && Holds(path, sSave, sizeof(sSave)) &&
                strstr(err, "Pokemon HeartGold save") != NULL, 0, "migration: a HeartGold save.bin stays at the root (%d)", r);
    }

    // L: the start's choice (main_start.c's LauncherStart, LC_StartOld) when the migration can't run (no Black ROM): the flat
    // layout runs only Black on the save; one that would run another game, or none, brings up the launcher with the note
    FlatLayout("L1", NULL);
    r = LC_StartOld(NULL, err, sizeof(err));
    Verdict(r == 1 && Waits(), 0, "start: a flat layout of Black's files without its ROM: it runs as before (%d)", r);
    FlatLayout("L2", "IPKE");
    r = LC_StartOld(NULL, err, sizeof(err));
    Verdict(r == 0 && strstr(err, "is kept") != NULL && Waits(), 0, "start: a flat layout of another game's files: the launcher, the note (%d)", r);
    FlatLayout("L3", NULL);
    snprintf(path, sizeof(path), "%s/" LC_EXTRACTED_MARK, sW);
    remove(path);
    snprintf(path, sizeof(path), "%s/header.bin", sW);
    remove(path);
    r = LC_StartOld(FsRom(away, "hg.nds", "IPKE", 0x33), err, sizeof(err));
    k = LC_StartOld(FsRom(away, "black2.nds", "IRBO", 0x11), note, sizeof(note));
    Verdict(r == 0 && k == 1 && Waits(), 0, "start: no files, the ROM it would extract another game's: the launcher (%d); Black's: as before (%d)", r, k);
    sAcceptDumps = 0;
}

int main(void) {
    snprintf(sRoot, sizeof(sRoot), "%s/lc_test.XXXXXX", getenv("TMPDIR") ? getenv("TMPDIR") : "/tmp");
    if (mkdtemp(sRoot) == NULL) {
        printf("FAIL no temporary folder\n");
        return 1;
    }
    LC_Init(sRoot, sRoot);    // (root and work one folder, as on Windows)
    Saves();
    Roms();
    Names();
    OldSave();
    {
        char cmd[400];
        snprintf(cmd, sizeof(cmd), "rm -rf '%s'", sRoot);
        if (system(cmd) != 0) {
            printf("note: %s not removed\n", sRoot);
        }
    }
    printf(sFails == 0 ? "PASS\n" : "FAIL (%d)\n", sFails);
    return sFails != 0;
}
