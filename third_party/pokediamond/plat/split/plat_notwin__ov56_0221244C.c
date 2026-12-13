/* ov56_0221244C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_gf.h"
#include "struct_defs/wi_fi_list.h"
#include "wifi_list.h"

#include "../notwin/ov56_022122D4.h"

void ov56_0221244C(UnkStruct_ov56_0221244C *arg0) {
    int i;

    for (i = 0; i < 0x20; i++) {
        arg0->unk_D4[i] = String_Init(8, 0x36);
        String_CopyChars(arg0->unk_D4[i], sub_0202AEF0(arg0->unk_00, i));
    }
    arg0->unk_15C = String_Init(0x17C, 0x36);
    arg0->unk_174 = String_Init(0x17C, 0x36);
    for (i = 0; i < 4; i++) {
        arg0->unk_164[i] = String_Init(0x17C, 0x36);
    }
    arg0->unk_158 = String_Init(0x17C, 0x36);
    arg0->unk_160 = String_Init(0xB4, 0x36);
    arg0->unk_3B0 = 0;
}
