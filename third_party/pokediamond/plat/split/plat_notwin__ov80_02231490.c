/* ov80_02231490: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov80_0223113C.h"

s32 GTSApplication_SetCurrentAndNextScreenInstruction(void *, s32, s32);
s32 GTSSearch_ShowMessage(void *, s32, s32, s32, s32);

s32 ov80_02231490(UnkStruct_ov80_02231490 *arg0) {
    GTSSearch_ShowMessage(arg0, 0xA, 1, 0, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x14, 9);
    Window_Add(arg0->unk_04, &arg0->unk_ED8, 0U, 0x15U, 0xAU, 0xAU, 8U, 0xDU, 0x13AU);
    Window_FillTilemap(&arg0->unk_ED8, 0U);
    return 3;
}
