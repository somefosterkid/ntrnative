/* GTSAvatar_SetPlayerAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02235850.h"

s32 sub_02020130(s32, s32);

void GTSAvatar_SetPlayerAnimation(UnkStruct_ov80_02235948 *arg0, s32 arg1) {
    sub_02020130(arg0->unk_0C->unk_E70, arg1 + (7 * arg0->unk_08));
}
