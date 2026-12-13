/* ov63_021D8CB0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "game_opening/ov77_021D6C70.h"
#include "render_oam.h"

#include "../notwin/ov63_021D8CB0.h"

void ov63_021D8CB0(UnkStruct_ov63_021D8CB0 *arg0) {
    RenderOam_Transfer();
    ov77_021D6E40(arg0->unk_4C);
}
