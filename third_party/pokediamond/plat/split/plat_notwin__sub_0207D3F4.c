/* PokemonSummaryScreen_UpdateRibbonFlashAnim: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/sub_0207D3F4.h"

void PokemonSummaryScreen_UpdateRibbonFlashAnim(UnkStruct_sub_0207D3F4 *arg0) {
    if (Sprite_GetDrawFlag(arg0->unk_520) == 1) {
        Sprite_SetAnimFrame(arg0->unk_520, 0x1000U);
    }
}
