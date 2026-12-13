// A unit test of the launcher's save check for Diamond and Pearl (port/src/launcher_core.c, LC_CheckSave, LC_ImportSave)
// on synthetic saves, and on real ones when given: port/tests/run_launcher_dp_save_test.sh builds it with the launcher core
// alone and runs it (its arguments: Diamond or Pearl saves, each checked as both games, as Platinum's and Black's, then
// imported, imported again and its backup restored). A Diamond/Pearl save is Gen 4's (the decomp's arm9/src/save.c): the
// general block (to 0xc100) and the boxes (0xc100 to 0x1e2e0) in the copy at 0 and in the one at 0x40000, a 20-byte footer
// ending each block (include/save.h's SaveChunkFooter): the block's size at +8, the magic 0x20060623 at +12, the block's
// number at +16. The saves here are made up (zeros and footers), no game data.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "launcher_core.h"

typedef unsigned char u8;
static u8 sSave[LC_SAVE_SIZE];

// the core's test script can fetch covers (port/src/launcher_cover.c, the network): not linked here
int LC_FetchCover(const LC_Game *g, char *err, size_t n) {
    return -1;
}
static int sFails;

static void Put32(u8 *p, unsigned v) {
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

// a Diamond/Pearl block's footer in a copy: the block ends at `end` (20 bytes: size +8, magic +12, number +16)
static void Chunk(unsigned copy, unsigned end, unsigned size, unsigned id) {
    u8 *f = sSave + copy + end - 20;
    Put32(f, 7);
    Put32(f + 4, 3);
    Put32(f + 8, size);
    Put32(f + 12, 0x20060623);
    f[16] = id;
    {   // the CRC-16 (CCITT, start 0xffff) of the block before the footer, at +18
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

// Platinum's (20 bytes: size +8, magic +12, number +16)
static void PlatFooter(unsigned copy, unsigned end, unsigned size, unsigned id) {
    u8 *f = sSave + copy + end - 20;
    Put32(f + 8, size);
    Put32(f + 12, 0x20060623);
    f[16] = id;
}

static void Expect(const char *what, int r, const char *err, int want, const char *wantMsg) {
    int ok = r == want && (wantMsg == NULL || strstr(err, wantMsg) != NULL);
    printf("%s %s: %d %s\n", ok ? "ok  " : "FAIL", what, r, err);
    sFails += !ok;
}

static void Check(const char *what, const char *code, int want, const char *wantMsg) {
    char err[200] = "";
    const LC_Game *g = LC_GameByCode(code);
    int r = g == NULL ? 99 : LC_CheckSave(g, sSave, sizeof(sSave), err, sizeof(err));
    Expect(what, r, err, want, wantMsg);
}

static void Good(unsigned general, unsigned boxes) {
    memset(sSave, 0, sizeof(sSave));
    Chunk(general, 0xc100, 0xc100, 0);
    Chunk(boxes, 0x1e2e0, 0x121e0, 1);
}

// a real save file: good for both games, refused by name as another game's, imported into a scratch library
static void Real(const char *path, const char *root) {
    char err[600] = "", what[1200], dir[1200];
    long secs;
    time_t when;
    struct stat st;
    const char *codes[] = {"ADAE", "APAE"};
    int i;

    if (strstr(path, "oldcrc") != NULL && strstr(path, "lake1") == NULL) {   // written with the earlier, wrong checksum: refused with a note
        for (i = 0; i < 2; i++) {
            err[0] = 0;
            snprintf(what, sizeof(what), "%s refused as %s", path, codes[i]);
            Expect(what, LC_CheckSaveFile(LC_GameByCode(codes[i]), path, err, sizeof(err)), err, -4, "wrong checksum");
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        const LC_Game *g = LC_GameByCode(codes[i]);
        err[0] = 0;
        snprintf(what, sizeof(what), "%s as %s", path, g->shortName);
        Expect(what, LC_CheckSaveFile(g, path, err, sizeof(err)), err, LC_SAVE_GOOD, NULL);
        snprintf(dir, sizeof(dir), "%s/%s", root, g->folder);
        mkdir(dir, 0777);
        err[0] = 0;
        snprintf(what, sizeof(what), "%s imported into %s", path, g->shortName);
        Expect(what, LC_ImportSave(g, path, err, sizeof(err)), err, 0, NULL);
        snprintf(dir, sizeof(dir), "%s/%s/save.bin", root, g->folder);
        Expect("  its save.bin", stat(dir, &st) == 0 ? (int)st.st_size : -1, "", LC_SAVE_SIZE, NULL);
        // the save holds no date (Gen 4): no info, as Platinum's; the front-ends' import asks LC_CheckSaveFile then
        Expect("  its info (none: Gen 4 saves hold no date)", LC_SaveFileInfo(g, path, &secs, &when), "", -1, NULL);
        // a second import backs the first up (backups/save-...-before.bin); that backup restores (LC_RestoreBackup checks it
        // as an import does)
        {
            LC_BackupInfo b[32];
            int nb;
            LC_SetClock(1700000000 + i * 100);
            err[0] = 0;
            Expect("  imported again", LC_ImportSave(g, path, err, sizeof(err)), err, 0, NULL);
            nb = LC_ListBackups(g, b, 32);
            Expect("  a backup of it", nb > 0, "", 1, NULL);
            if (nb > 0) {
                err[0] = 0;
                Expect("  the backup restored", LC_RestoreBackup(g, b[0].name, err, sizeof(err)), err, 0, NULL);
            }
            LC_SetClock(0);
        }
    }
    err[0] = 0;
    snprintf(what, sizeof(what), "%s as Platinum", path);
    Expect(what, LC_CheckSaveFile(LC_GameByCode("CPUE"), path, err, sizeof(err)), err, -3, "Pokemon Diamond save, not a Pokemon Platinum");
    err[0] = 0;
    snprintf(what, sizeof(what), "%s as Black", path);
    Expect(what, LC_CheckSaveFile(LC_GameByCode("IRBO"), path, err, sizeof(err)), err, -3, "Pokemon Diamond save, not a Pokemon Black");
}

int main(int argc, char **argv) {
    const LC_Game *g = LC_GameByCode("ADAE"), *s = LC_GameByCode("APAE");
    char root[] = "/tmp/lc_dp_XXXXXX";
    int i;

    if (g == NULL || s == NULL || LC_GameByCode("CPUE") == NULL || LC_GameByCode("IPKE") == NULL) {
        printf("FAIL Diamond, Pearl or Platinum is not in the table (build with -DBWPORT_PLAT -DBWPORT_HG -DBWPORT_DP)\n");
        return 1;
    }
    printf("ok   Diamond: saveEnd 0x%x saveCopy 0x%x saveBlock0 0x%x saveBoxes 0x%x footer %u\n", g->saveEnd, g->saveCopy,
           g->saveBlock0, g->saveBoxes, g->saveFooter);

    memset(sSave, 0xff, sizeof(sSave));
    Check("all 0xff: a new game", "ADAE", LC_SAVE_NEW, NULL);

    memset(sSave, 0, sizeof(sSave));
    Check("zeros: no save", "ADAE", -2, "holds no Pokemon Diamond save");

    Good(0, 0);
    Check("both blocks in the main copy", "ADAE", LC_SAVE_GOOD, NULL);
    Check("the same as Pearl (one layout)", "APAE", LC_SAVE_GOOD, NULL);
    Good(0x40000, 0x40000);
    Check("both blocks in the backup copy", "ADAE", LC_SAVE_GOOD, NULL);
    Good(0x40000, 0);
    Check("the blocks newest in different copies", "APAE", LC_SAVE_GOOD, NULL);
    Good(0, 0x40000);
    Check("the blocks newest in different copies, the other way", "ADAE", LC_SAVE_GOOD, NULL);

    // a block whose CRC the game would refuse (the port's earlier polynomial): refused by name, in either game, either copy
    Good(0, 0);
    sSave[100] ^= 1;
    Check("a general block with a wrong CRC", "ADAE", -4, "wrong checksum");
    Check("the same as Pearl", "APAE", -4, "Pokemon Pearl save has a wrong checksum");
    sSave[100] ^= 1;
    Good(0x40000, 0x40000);
    sSave[0x40000 + 0xc100 + 5] ^= 1;
    Check("a boxes' block with a wrong CRC", "ADAE", -4, "wrong checksum");
    Good(0x40000, 0x40000);
    Chunk(0, 0xc100, 0xc100, 0);
    sSave[100] ^= 1;
    Check("one copy of a block with a wrong CRC, the other good", "ADAE", LC_SAVE_GOOD, NULL);

    memset(sSave, 0, sizeof(sSave));
    Chunk(0, 0xc100, 0xc100, 0);
    Check("the boxes' footer missing", "ADAE", -2, NULL);

    memset(sSave, 0, sizeof(sSave));
    Chunk(0, 0x1e2e0, 0x121e0, 1);
    Check("the general block's footer missing", "ADAE", -2, NULL);

    memset(sSave, 0, sizeof(sSave));
    Chunk(0, 0xc100, 0xc100, 0);
    Chunk(0, 0x1e2e0, 0x121e0, 0);
    Check("the boxes' block numbered 0", "ADAE", -2, NULL);

    memset(sSave, 0, sizeof(sSave));
    Chunk(0, 0xc100, 0xc100, 0);
    Chunk(0, 0x1e2e0, 0x1e2e0, 1);
    Check("the boxes' size the save's end (the old Gen 5-style test)", "ADAE", -2, NULL);

    // Platinum's and Diamond's saves are told apart by name (the same magic, other footers and offsets)
    Good(0, 0);
    Check("a Diamond save as Platinum", "CPUE", -3, "Pokemon Diamond save, not a Pokemon Platinum");
    Check("a Diamond save as Black", "IRBO", -3, "Pokemon Diamond save, not a Pokemon Black");
    memset(sSave, 0, sizeof(sSave));
    PlatFooter(0, 0xcf2c, 0xcf2c, 0);
    PlatFooter(0, 0x1f110, 0x121e4, 1);
    Check("a Platinum save as Platinum", "CPUE", LC_SAVE_GOOD, NULL);
    Check("a Platinum save as Diamond", "ADAE", -3, "Pokemon Platinum save, not a Pokemon Diamond");
    Check("a Platinum save as Pearl", "APAE", -3, "Pokemon Platinum save, not a Pokemon Pearl");
    // HeartGold's 16-byte footers (size +4, magic +8, number +12) at its block ends: not Diamond's or Pearl's
    memset(sSave, 0, sizeof(sSave));
    Put32(sSave + 0xf628 - 16 + 4, 0xf628);
    Put32(sSave + 0xf628 - 16 + 8, 0x20060623);
    Put32(sSave + 0x21a10 - 16 + 4, 0x12310);
    Put32(sSave + 0x21a10 - 16 + 8, 0x20060623);
    sSave[0x21a10 - 16 + 12] = 1;
    Check("a HeartGold save as HeartGold", "IPKE", LC_SAVE_GOOD, NULL);
    Check("a HeartGold save as Diamond", "ADAE", -3, "Pokemon HeartGold save, not a Pokemon Diamond");
    Check("a HeartGold save as Pearl", "APAE", -3, "Pokemon HeartGold save, not a Pokemon Pearl");

    if (mkdtemp(root) == NULL) {
        printf("FAIL no scratch folder\n");
        return 1;
    }
    // the extraction's mark (LC_HasFilesIn): Platinum's file system has no a/ tree, so header.bin with a/0/0/0 never
    // said "extracted" for it
    {
        char p[200];
        FILE *f;
        snprintf(p, sizeof(p), "%s/header.bin", root);
        fclose(fopen(p, "w"));
        Expect("header.bin alone: not extracted", LC_HasFilesIn(root), "", 0, NULL);
        snprintf(p, sizeof(p), "%s/" LC_EXTRACTED_MARK, root);
        f = fopen(p, "w");
        fclose(f);
        Expect("header.bin and the mark: extracted", LC_HasFilesIn(root), "", 1, NULL);
        remove(p);
        snprintf(p, sizeof(p), "%s/a", root);
        mkdir(p, 0777);
        snprintf(p, sizeof(p), "%s/a/0", root);
        mkdir(p, 0777);
        snprintf(p, sizeof(p), "%s/a/0/0", root);
        mkdir(p, 0777);
        snprintf(p, sizeof(p), "%s/a/0/0/0", root);
        fclose(fopen(p, "w"));
        Expect("header.bin and a/0/0/0 (a Gen 5 extraction before the mark): extracted", LC_HasFilesIn(root), "", 1, NULL);
    }
    if (argc > 1) {
        LC_Init(root, root);
        for (i = 1; i < argc; i++) {
            Real(argv[i], root);
        }
    }
    {
        char rm[64];
        snprintf(rm, sizeof(rm), "rm -rf %s", root);
        if (system(rm) != 0) {
            printf("note: %s not removed\n", root);
        }
    }

    printf(sFails == 0 ? "PASS\n" : "FAIL (%d)\n", sFails);
    return sFails != 0;
}
