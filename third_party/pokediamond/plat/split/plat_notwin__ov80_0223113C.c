/* ov80_0223113C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov80_0223113C.h"

s32 GTSApplication_SetCurrentAndNextScreenInstruction(void *, s32, s32);
s32 GTSSearch_ShowMessage(void *, s32, s32, s32, s32);

s32 ov80_0223113C(UnkStruct_ov80_0223113C *arg0) {
    GTSSearch_ShowMessage(arg0, 9, 1, 0, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x14, 4);
    Window_Add(arg0->unk_04, &arg0->unk_ED8, 0U, 0xFU, 5U, 4U, 0xDU, 0xDU, 0x13AU);
    Window_FillTilemap(&arg0->unk_ED8, 0U);
    Window_Add(arg0->unk_04, &arg0->unk_EE8, 0U, 0x15U, 5U, 0xAU, 0xDU, 0xDU, 0x16EU);
    Window_FillTilemap(&arg0->unk_EE8, 0U);
    return 3;
}
