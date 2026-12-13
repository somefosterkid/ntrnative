/* ov83_0223736C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov83_022371C4.h"

#include "../notwin/ov83_022371C4.h"
extern UnkStruct_ov83_022371C4_2 ov83_0223BB18;
extern UnkStruct_ov83_022371C4_3 ov83_0223B41C;
void ov83_0223729C(int gbaSectorID);

BOOL ov83_0223736C(void)
{
    int v = ov83_0223BB18.unk_04;

    if (v == 0) {
        if (ov83_0223BB18.unk_00 == 1) {
            ov83_0223B41C.unk_04 = 0;
        } else {
            ov83_0223B41C.unk_04 = 1;
        }

        ov83_0223BB18.unk_10++;
    } else {
        return 0;
    }

    if (ov83_0223B41C.unk_04 < 0) {
        return 0;
    }

    ov83_0223729C(v);
    return 1;
}
