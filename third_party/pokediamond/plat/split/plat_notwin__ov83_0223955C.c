/* MainMenuUtil_CancelSave: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/ov83_022394BC.h"

s32 sub_0202287C(s32);
extern UnkStruct_ov83_0223955C ov83_0223BC30;

void MainMenuUtil_CancelSave(void) {
    sub_0202287C(ov83_0223BC30.unk_14);
    ResetUnlock(4U);
}
