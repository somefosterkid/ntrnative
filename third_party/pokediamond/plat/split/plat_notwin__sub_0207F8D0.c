/* PokemonSummaryScreen_LoadMonAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0207F840.h"

s32 sub_02007314(s32, s32);
s32 sub_02069038(s32, s32, u16, s32, s32, s32, s32);

void PokemonSummaryScreen_LoadMonAnimation(UnkStruct_sub_0207F8D0 *arg0) {
    if (((u32) (arg0->unk_2A0 * 8) >> 0x1F) != 0) {
        sub_02069038(arg0->unk_2D0, arg0->unk_2D4, 0U, 2, 0, arg0->unk_2D8, 0);
        return;
    }
    sub_02007314(arg0->unk_2D4, 1);
    sub_02069038(arg0->unk_2D0, arg0->unk_2D4, arg0->unk_25C, 2, 0, arg0->unk_2D8, 0);
}
