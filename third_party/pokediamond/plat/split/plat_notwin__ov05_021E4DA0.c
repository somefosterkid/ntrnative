/* FinishAndFreeAnimations: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021E4D90.h"


void FinishAndFreeAnimations(UnkStruct_ov05_021E4DA0 *arg0) {
    if (arg0->unk_24 != 0) {
        OverworldAnimManagerList_FinishAndFree(arg0->unk_24);
        arg0->unk_24 = 0;
    }
}
