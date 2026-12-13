/* ov84_021D8A74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov84_021D88DC.h"

void ov84_021D8A74(UnkStruct_ov84_021D8A74 *arg0) {
    Bg_FreeTilemapBuffer(arg0->unk_04, 2U);
    Bg_FreeTilemapBuffer(arg0->unk_04, 6U);
}
