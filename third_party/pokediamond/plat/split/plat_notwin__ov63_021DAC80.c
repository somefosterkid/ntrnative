/* ov63_021DAC80: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov63_021DAA5C.h"

void ov63_021DAC80(UnkStruct_ov63_021DAC80 *arg0, u32 arg1) {
    Sprite_SetAnim(arg0->unk_18C, arg1);
    Sprite_SetAnim(arg0->unk_190, arg1);
}
