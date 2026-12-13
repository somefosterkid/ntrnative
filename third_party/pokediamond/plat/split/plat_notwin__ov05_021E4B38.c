/* FieldEffectManager_InitAnimManagerList: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021E4AE4.h"

s32 InitAnimManagerList(void);

void FieldEffectManager_InitAnimManagerList(UnkStruct_ov05_021E4B38 *arg0, s32 arg1) {
    arg0->unk_0C = arg1;
    InitAnimManagerList();
}
