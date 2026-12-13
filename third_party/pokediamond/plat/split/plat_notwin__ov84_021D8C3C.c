/* ov84_021D8C3C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov84_021D8B70.h"

void ov84_021D8C3C(UnkStruct_ov84_021D8C3C *arg0) {
    Bg_FreeTilemapBuffer(arg0->unk_04, 2U);
    Bg_FreeTilemapBuffer(arg0->unk_04, 6U);
}
