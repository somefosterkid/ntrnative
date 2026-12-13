/* ov05_021DFCE4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/gx/g3x.h"
#include "overlay005/fog_manager.h"

#include "../notwin/ov05_021DFC4C.h"

s32 ov05_021DCB6C(s32);

void ov05_021DFCE4(UnkStruct_ov05_021DFCE4 *arg0, UnkStruct_ov05_021DFCE4_1 *arg1) {
    if (arg0->unk_F64 != 0) {
        FogManager_ApplyParameters(arg1->unk_1C, FOG_PARAMETER_ENABLED, 0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    }
    ov05_021DCB6C(arg0->unk_04);
}
