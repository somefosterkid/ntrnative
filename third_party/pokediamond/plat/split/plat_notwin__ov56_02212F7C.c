/* ov56_02212F7C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/string.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov56_02212F7C.h"

void ov56_02216120(UnkStruct_ov56_02212F7C *arg0);
void ov56_02215FF4(UnkStruct_ov56_02212F7C *arg0, int arg1);

void ov56_02212F7C(UnkStruct_ov56_02212F7C *arg0, int arg1) {
    int msg;
    int status = sub_02033180();

    if (arg1 == -1 || arg1 == 11 || status == -1) {
        msg = 14;
        arg1 = 11;
    } else if (status == -2) {
        msg = 13;
        arg1 = 12;
    } else {
        msg = arg1;
    }
    ov56_02216120(arg0);
    StringTemplate_SetNumber(arg0->unk_C8, 0, sub_02033180(), 5, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    ov56_02215FF4(arg0, msg);
    switch (arg1) {
    case 1:
    case 4:
    case 5:
    case 11:
        arg0->unk_3B0 = 10;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        arg0->unk_3B0 = 10;
        break;
    case 10:
        arg0->unk_3B0 = 10;
        break;
    default:
        arg0->unk_3B0 = 35;
        break;
    }
}
