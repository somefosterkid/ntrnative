/* ov84_021D8AD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "brightness_controller.h"
#include "gx_layers.h"

#include "../notwin/ov84_021D87B0.h"

s32 ov84_021D8AD4(UnkStruct_ov84_021D8AD4 *arg0, u32 *arg1) {
    switch (*arg1) {
    case 0:
        GXLayers_EngineAToggleLayers(1U, 0U);
        BrightnessController_StartTransition(0x20U, 0, -0x10, 0x1D, 3U);
        *arg1 += 1;
        break;
    case 1:
        if (BrightnessController_IsTransitionComplete(3U) != 0) {
            *arg1 += 1;
        }
        break;
    case 2:
        arg0->unk_08 += 1;
        if (arg0->unk_08 >= 0x2DF) {
            BrightnessController_StartTransition(0x20U, -0x10, 0, 0x1D, 3U);
            *arg1 += 1;
        }
        break;
    case 3:
        if (BrightnessController_IsTransitionComplete(3U) != 0) {
            GXLayers_EngineAToggleLayers(1U, 1U);
            return 1;
        }
        break;
    }
    return 0;
}
