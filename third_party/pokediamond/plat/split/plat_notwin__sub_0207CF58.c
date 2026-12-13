/* PokemonSummaryScreen_HideButtonTapCircle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/sub_0207CF58.h"

void PokemonSummaryScreen_HideButtonTapCircle(UnkStruct_sub_0207CF58 *arg0) {
    if (Sprite_GetAnimFrame(arg0->unk_4AC) == 2) {
        Sprite_SetDrawFlag(arg0->unk_4AC, 0);
    }
}
