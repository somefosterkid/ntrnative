/* GTSMainMenu_SetupBottomWindowQuestion: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov80_0222EEC0.h"

s32 GTSMainMenu_SetBottomWindowText(void *, s32, s32, s32, s32);
void sub_020200BC(Sprite *sprite, BOOL animate);

s32 GTSMainMenu_SetupBottomWindowQuestion(UnkStruct_ov80_0222EEC0 *arg0) {
    GTSMainMenu_SetBottomWindowText(arg0, 4, 1, 0, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0xA, 6);
    sub_020200BC(arg0->unk_D5C, 1);
    GTSApplication_StartCountingBoxPokemon(arg0);
    return 3;
}
