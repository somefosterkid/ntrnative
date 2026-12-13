/* ov05_021E7228: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "player_avatar.h"

#include "../notwin/ov05_021E7228.h"

void ov05_021E7228(UnkStruct_ov05_021E7228_1 *arg0, s32 arg1, UnkStruct_ov05_021E7228 *arg2) {
    arg2->unk_00 = 1;
    arg2->unk_08 = arg1;
    arg2->unk_04 = PlayerAvatar_GetGender(arg0->unk_38);
}
