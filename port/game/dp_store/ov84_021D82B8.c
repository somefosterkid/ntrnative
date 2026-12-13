/* ov84_021D82B8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define Pokedex_HasCaughtSpecies Pokedex_CheckMonCaughtFlag

#include "../notwin/ov84_end_credits.h"
#include "pokedex.h"

unsigned short LCRandom(void);
u32 Pokedex_GetSeenMonForm(const Pokedex *pokedex, int species, int unused);

void ov84_021D82B8(DpEndCreditsApp *app)
{
    int species;
    int i, j, start;
    Pokedex *pokedex;

    app->numFlowerMons = 3;
    pokedex = app->args->pokedex;

    for (species = 1; species < 0x1ED; species++) {
        if (species == 0x186 || species == 0x189 || species == 0x183) {
            continue;
        }

        if (Pokedex_HasCaughtSpecies(pokedex, species)) {
            app->flowerMons[app->numFlowerMons].species = species;
            app->flowerMons[app->numFlowerMons].gender = Pokedex_DisplayedGender(pokedex, species, 0);
            app->flowerMons[app->numFlowerMons].personality = LCRandom();
            app->flowerMons[app->numFlowerMons].form = Pokedex_GetSeenMonForm(pokedex, species, 0);
            app->numFlowerMons++;
        }
    }

    for (i = 3; i < app->numFlowerMons - 1; i++) {
        DpEndCreditsFlowerMon tmp = app->flowerMons[i];
        j = (s32)LCRandom() % (app->numFlowerMons - i) + 3;
        app->flowerMons[i] = app->flowerMons[j];
        app->flowerMons[j] = tmp;
    }

    start = (s32)LCRandom() % 3;

    for (i = 0; i < 3; i++) {
        switch (start) {
        case 0:
            app->flowerMons[i].species = 0x186;
            break;
        case 1:
            app->flowerMons[i].species = 0x189;
            break;
        case 2:
            app->flowerMons[i].species = 0x183;
            break;
        }

        app->flowerMons[i].gender = Pokedex_DisplayedGender(pokedex, app->flowerMons[i].species, 0);
        app->flowerMons[i].personality = LCRandom();
        app->flowerMons[i].form = Pokedex_GetSeenMonForm(pokedex, app->flowerMons[i].species, 0);
        start++;

        if (start >= 3) {
            start = 0;
        }
    }
}
