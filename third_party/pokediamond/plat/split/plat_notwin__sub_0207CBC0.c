/* PokemonSummaryScreen_UpdateMoveSelectorPos: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0207CB70.h"


void PokemonSummaryScreen_UpdateMoveSelectorPos(UnkStruct_sub_0207CBC0 *arg0) {
    Sprite_SetPositionXY(arg0->unk_42C, 0xC2, (s16) ((((u32) (arg0->unk_68D << 0x1C) >> 0x1C) << 5) + 0x30));
}
