/* Shop_RestoreBgPriorities: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "gx_layers.h"

#include "../notwin/ov06_0223D9E8.h"

void Shop_RestoreBgPriorities(UnkStruct_ov06_0223DB1C *arg0) {
    Bg_SetPriority(0U, arg0->unk_234);
    Bg_SetPriority(1U, arg0->unk_235);
    Bg_SetPriority(2U, arg0->unk_236);
    Bg_SetPriority(3U, arg0->unk_237);
    GXLayers_EngineASetLayers(arg0->unk_238);
}
