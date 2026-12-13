/* ov06_0223972C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_0223972C.h"

void ov06_0223972C(UnkStruct_ov06_0223972C *arg0) {
    arg0->unk_00 = GX_GetBankForBG();
    arg0->unk_04 = GX_GetBankForBGExtPltt();
    arg0->unk_08 = GX_GetBankForSubBG();
    arg0->unk_0C = GX_GetBankForSubBGExtPltt();
    arg0->unk_10 = GX_GetBankForOBJ();
    arg0->unk_14 = GX_GetBankForOBJExtPltt();
    arg0->unk_18 = GX_GetBankForSubOBJ();
    arg0->unk_1C = GX_GetBankForSubOBJExtPltt();
    arg0->unk_20 = GX_GetBankForTex();
    arg0->unk_24 = GX_GetBankForTexPltt();
}
