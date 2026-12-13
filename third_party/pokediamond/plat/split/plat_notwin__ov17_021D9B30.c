/* ov17_021D9B30: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov17_021D970C.h"

void ClearWindowTilemapAndCopyToVram(Window *window);

void ov17_021D9B30(UnkStruct_ov17_021D9B30 *arg0) {
    ClearWindowTilemapAndCopyToVram(arg0->unk_6A8);
    Window_Remove(arg0->unk_6A8);
}
