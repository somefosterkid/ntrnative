/* ov17_021DDFAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov17_021DDD40.h"

s32 ov17_021DDFDC(void *);
s32 ov17_021DE0F4(void *);

void ov17_021DDFAC(UnkStruct_ov17_021DDFAC *arg0) {
    Window_FillTilemap(arg0->unk_190, 0U);
    if (arg0->unk_0C == 0) {
        ov17_021DDFDC(arg0);
    } else {
        ov17_021DE0F4(arg0);
    }
    Window_CopyToVRAM(arg0->unk_190);
}
