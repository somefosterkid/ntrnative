/* BaseDecoration_GetGoodMapPropModelID: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov18_0224FAEC.h"


void BaseDecoration_GetGoodMapPropModelID(UnkStruct_ov18_0224FAEC *arg0, s32 arg1) {
    if (arg1 == 0) {
        ErrorHandling_AssertFail();
    }
    AreaDataManager_GetMapPropModelID(arg0->unk_2C, arg1);
}
