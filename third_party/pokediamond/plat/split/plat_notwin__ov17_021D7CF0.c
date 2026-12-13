/* ov17_021D7CF0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_oam.h"

#include "../notwin/ov17_021D7C28.h"

void ov17_021D7CF0(UnkStruct_ov17_021D7CF0 *arg0) {
    Bg_RunScheduledUpdates(arg0->unk_38);
    RenderOam_Transfer();
}
