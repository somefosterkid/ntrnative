/* ov63_021DACA0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov63_021DAA5C.h"

void ov63_021DACA0(UnkStruct_ov63_021DACA0 *arg0, s32 arg1) {
    Sprite_SetAnimateFlag(arg0->unk_18C, arg1);
    Sprite_SetAnimateFlag(arg0->unk_190, arg1);
}
