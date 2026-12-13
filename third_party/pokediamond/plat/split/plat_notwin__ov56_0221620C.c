/* ov56_0221620C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "nintendo_wfc/main.h"

#include "../notwin/ov56_022161DC.h"

u8 ov56_0221620C(UnkStruct_ov56_0221620C *arg0) {
    arg0->unk_04->unk_22 = 1 - arg0->unk_04->unk_22;
    arg0->unk_04->unk_21 = arg0->unk_04->unk_22;
    NintendoWFC_SetVoiceChatEnabled_Battle(arg0->unk_04->unk_21);
    Appearance_GetIndex(arg0->unk_04, 0x24);
    return arg0->unk_04->unk_22;
}
