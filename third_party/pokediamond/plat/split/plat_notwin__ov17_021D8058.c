/* ov17_021D8058: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov17_021D7F34.h"

void ov17_021D8058(UnkStruct_ov17_021D8058 *arg0) {
    Bg_FreeTilemapBuffer(arg0->unk_38, 1U);
    Bg_FreeTilemapBuffer(arg0->unk_38, 2U);
    Bg_FreeTilemapBuffer(arg0->unk_38, 3U);
    Bg_FreeTilemapBuffer(arg0->unk_38, 4U);
    Bg_FreeTilemapBuffer(arg0->unk_38, 5U);
}
