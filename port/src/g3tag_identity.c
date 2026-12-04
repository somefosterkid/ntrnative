// Smooth motion's tag identity switch (docs/interp-sweep.md): since 2026-11-28 a Platinum or HeartGold / SoulSilver sprite the game
// makes again for the same actor (a map object's billboard, the stand-in shown while its new graphics load) keeps the actor's tag
// id (port/subprojects/pokeplatinum-tags.patch, pokeheartgold-tags.patch). BWPORT_INTERP_TAGID=0: the tags of before, for A/B (a
// sprite made again gets a new id). Read once, on the game thread.
#include <stdlib.h>

int PortG3Tag_Identity(void) {
    static int on = -1;

    if (on < 0) {
        const char *e = getenv("BWPORT_INTERP_TAGID");
        on = e == NULL || e[0] != '0';
    }
    return on;
}
