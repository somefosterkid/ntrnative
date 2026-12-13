/* ov06_022494C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_button.h"

#include "../notwin/ov06_02249388.h"

void ov06_022494C0(UnkStruct_ov06_022494C0 *arg0) {
    PoketchButtonManager_Free(arg0->unk_130);
    PoketchButtonManager_Free(arg0->unk_134);
    PoketchButtonManager_Free(arg0->unk_138);
}
