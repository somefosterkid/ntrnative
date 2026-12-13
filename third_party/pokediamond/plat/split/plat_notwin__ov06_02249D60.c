/* ov06_02249D60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_02249CC8.h"

void ov06_02249D60(UnkStruct_ov06_02249D88 *arg0)
{
    int i;

    for (i = 0; i < 10; i++) {
        FieldEffectManager_HeapFree(arg0->unk_6E4[i]);
        FieldEffectManager_HeapFree(arg0->unk_70C[i]);
    }
}
