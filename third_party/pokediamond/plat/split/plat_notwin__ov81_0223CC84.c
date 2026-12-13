/* ov81_0223CC84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov81_0223CB90.h"

s32 ov81_02238784(void *);
void sub_0201FFC8(Sprite *gfxElem);

void ov81_0223CC84(UnkStruct_ov81_0223CC84 *arg0) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (arg0->unk_2C[i] != NULL) {
            sub_0201FFC8(arg0->unk_2C[i]);
        }
    }
    ov81_02238784(&arg0->unk_34);
}
