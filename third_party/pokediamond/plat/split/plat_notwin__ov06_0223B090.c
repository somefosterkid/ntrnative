/* ov06_0223B090: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sound_playback.h"

#include "notwin/ov06_0223AF10.h"

void ov06_0223B090(UnkStruct_ov06_0223AF10 *arg0)
{
    switch (arg0->unk_F4) {
    case 0:
        arg0->unk_F0--;
        if (arg0->unk_F0 < 0) {
            Sound_PlayEffect(0x6D2);
            arg0->unk_F0 = 0x48;
            arg0->unk_F4 = 1;
        }
        break;
    case 1:
        arg0->unk_F0--;
        if (arg0->unk_F0 < 0) {
            Sound_PlayEffect(0x6D3);
            arg0->unk_F0 = 0x12C;
            arg0->unk_F4 = 2;
        }
        break;
    case 2:
        arg0->unk_F0--;
        if (arg0->unk_F0 < 0) {
            Sound_PlayEffect(0x6D6);
            arg0->unk_F0 = 0x84;
            arg0->unk_F4 = 3;
        }
        break;
    case 3:
        arg0->unk_F0--;
        if (arg0->unk_F0 < 0) {
            Sound_PlayEffect(0x6D7);
            arg0->unk_F4 = 4;
        }
        break;
    case 4:
        break;
    }
}
