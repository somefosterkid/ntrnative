/* PokemonSummaryScreen_HideContestStatDots: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/sub_0207D22C.h"

void PokemonSummaryScreen_HideContestStatDots(UnkStruct_sub_0207D22C *arg0) {
    Sprite_SetDrawFlag(arg0->unk_4C8, 0);
    Sprite_SetDrawFlag(arg0->unk_4CC, 0);
    Sprite_SetDrawFlag(arg0->unk_4D0, 0);
    Sprite_SetDrawFlag(arg0->unk_4D4, 0);
    Sprite_SetDrawFlag(arg0->unk_4D8, 0);
}
