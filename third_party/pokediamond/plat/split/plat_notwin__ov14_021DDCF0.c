/* ov14_021DDCF0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov14_021DDCF0.h"

s32 ov14_021DF144(void *);
s32 BoxButtonsGraphics_CreateSprite(void *);
s32 ov14_021E49C4(s32);

void ov14_021DDCF0(UnkStruct_ov14_021DDCF0 *arg0) {
    ov14_021DF144(arg0->unk_5DC0);
    BoxButtonsGraphics_CreateSprite(arg0->unk_6558);
    ov14_021E49C4(arg0->unk_B3A8);
}
