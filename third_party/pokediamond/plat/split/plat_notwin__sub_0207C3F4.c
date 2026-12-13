/* PokemonSummaryScreen_UpdateArrowAndTapAnims: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/sub_0207C3D4.h"

void PokemonSummaryScreen_UpdateArrowAndTapAnims(UnkStruct_sub_0207C3F4 *arg0) {
    Sprite_SetAnimFrame(arg0->unk_45C, 0x1000U);
    Sprite_SetAnimFrame(arg0->unk_460, 0x1000U);
    Sprite_SetAnimFrame(arg0->unk_4AC, 0x1000U);
    Sprite_SetAnimFrame(arg0->unk_518, 0x1000U);
    Sprite_SetAnimFrame(arg0->unk_51C, 0x1000U);
}
