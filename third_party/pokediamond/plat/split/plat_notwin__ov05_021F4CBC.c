/* AreaDataManager_GetAreaLightArchiveID: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021F4CA8.h"

u8 AreaDataManager_GetAreaLightArchiveID(UnkStruct_ov05_021F4CBC *arg0) {
    u8 var_r0;

    if (arg0->unk_8B6 == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    return var_r0;
}
