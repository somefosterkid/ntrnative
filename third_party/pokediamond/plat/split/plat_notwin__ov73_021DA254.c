/* ov73_021DA254: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "gx_layers.h"

#include "../notwin/ov73_021DA1D8.h"

s32 ov73_021DA2AC(void *, s32);
s32 ov73_021DA374(void *, s32);

void ov73_021DA254(UnkStruct_ov73_021DA254 *arg0, s32 arg1, s32 arg2) {
    if (arg0->unk_28 != 0) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_04 = arg1;
    ov73_021DA2AC(arg0, arg2);
    ov73_021DA374(arg0, arg2);
    GXLayers_EngineAToggleLayers(2U, 0U);
    GXLayers_EngineAToggleLayers(4U, 0U);
    arg0->unk_28 = 1;
}
