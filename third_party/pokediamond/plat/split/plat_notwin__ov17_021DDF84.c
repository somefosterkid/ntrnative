/* ov17_021DDF84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov17_021DDD40.h"

void ClearWindowTilemapAndCopyToVram(Window *window);

void ov17_021DDF84(UnkStruct_ov17_021DDF84 *arg0) {
    ClearWindowTilemapAndCopyToVram(arg0->unk_190);
    Window_Remove(arg0->unk_190);
    Windows_Delete(arg0->unk_190, 1U);
}
