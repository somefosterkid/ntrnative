/* PoketchAnimation_TranslateSprite: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov20_02253F44.h"

void PoketchAnimation_TranslateSprite(UnkStruct_ov20_02253F54 *arg0, s32 arg1, s32 arg2) {
    arg0->unk_64 = (s32) (arg0->unk_64 + arg1);
    arg0->unk_68 = (s32) (arg0->unk_68 + arg2);
}
