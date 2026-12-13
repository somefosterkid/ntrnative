// BWPORT_RNGLOG=1: "bwport: rng f<V-blank> n<draws> h<hash>" on stderr for each V-blank in which the game drew random numbers
// from its main generators: how many, and an FNV-1a hash of the values in order (Black, White: gfl_use.c's GFL_RandomLC and
// GFL_RandomLCAlt, gf_standard.c's GFL_RandomMT; Black 2, White 2: pokebw2's same three; Platinum: math_util.c's LCRNG_Next
// and MTRNG_Next; HeartGold, SoulSilver: math_util.c's LCRandom and MTRandom; Diamond, Pearl: the same two, their own math_util.c). Two pinned runs that draw the same numbers in
// the same V-blanks print the same lines: the A/B check of a switch that must not change the game (docs/speed-options.md).
// Every platform; nothing is printed unless it is set.
#include <nitro.h>
#include <stdio.h>
#include <stdlib.h>

static int sOn = -1;
static unsigned sFrame, sCount, sHash;

static void Flush(void) {
    if (sCount != 0) {
        fprintf(stderr, "bwport: rng f%u n%u h%08x\n", sFrame, sCount, sHash);
        sCount = 0;
    }
}

void PortRngLog(unsigned value) {
    unsigned f;
    int i;

    if (sOn < 0) {
        sOn = getenv("BWPORT_RNGLOG") != NULL;
        if (sOn) {
            atexit(Flush);
        }
    }
    if (!sOn) {
        return;
    }
    f = (unsigned)OS_GetVBlankCount();
    if (f != sFrame) {
        Flush();
        sFrame = f;
        sHash = 2166136261u;
    }
    for (i = 0; i < 4; i++) {
        sHash = (sHash ^ ((value >> (i * 8)) & 0xff)) * 16777619u;
    }
    sCount++;
}
