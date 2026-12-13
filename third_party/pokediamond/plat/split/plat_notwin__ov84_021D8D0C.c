/* ov84_021D8D0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "brightness_controller.h"
#include "gx_layers.h"

#include "../notwin/ov84_021D8D0C.h"

void ov84_021D90C4(UnkStruct_ov84_021D8D0C *arg0, u16 arg1);

BOOL ov84_021D8D0C(UnkStruct_ov84_021D8D0C *arg0, s32 *arg1) {
    switch (*arg1) {
    case 0:
        GXLayers_EngineAToggleLayers(1, 0);
        GXLayers_EngineBToggleLayers(0x10, 0);
        BrightnessController_StartTransition(0x20, 0, -0x10, 0x1D, 3);
        *arg1 += 1;
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(3) != 0) {
            arg0->unk_DF4 = 0;
            *arg1 += 1;
        }
        break;
    case 2:
        if (arg0->unk_DF4 == 0) {
            arg0->unk_DF4 = 0x64;
            ov84_021D90C4(arg0, arg0->unk_DFE);
            arg0->unk_DFE += 1;
            if (arg0->unk_DFE >= 6) {
                *arg1 += 1;
            }
        } else {
            arg0->unk_DF4 -= 1;
        }
        break;
    case 3:
        arg0->unk_DF4 += 1;
        if (arg0->unk_DF4 >= 0x2FD) {
            BrightnessController_StartTransition(0x20, -0x10, 0, 0x1D, 3);
            *arg1 += 1;
        }
        break;
    default:
        if (BrightnessController_IsTransitionComplete(3) != 0) {
            GXLayers_EngineAToggleLayers(1, 1);
            GXLayers_EngineBToggleLayers(0x10, 1);
            return 1;
        }
        break;
    }
    return 0;
}
