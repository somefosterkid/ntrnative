/* sub_0207C6F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "sprite.h"

void sub_0207C6F0(PokemonSummaryScreen *arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    if ((u32) PokemonSummaryScreen_CountVisiblePages(arg0) <= 1U) {
        var_r4 = 0;
    }
    Sprite_SetDrawFlag(arg0->sprites[0x15], var_r4);
    Sprite_SetDrawFlag(arg0->sprites[0x16], var_r4);
}
