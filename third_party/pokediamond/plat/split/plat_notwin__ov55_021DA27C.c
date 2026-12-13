/* ov55_021DA27C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gx_layers.h"

void ov55_021DA27C(s32 arg0) {
    GXLayers_EngineAToggleLayers(0xFU, (u8) arg0);
    GXLayers_EngineBToggleLayers(1U, (u8) arg0);
}
