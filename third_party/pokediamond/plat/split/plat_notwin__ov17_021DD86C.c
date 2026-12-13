/* ov17_021DD86C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov17_021DD6CC.h"

s32 ov17_021D78BC(void);
s32 ov17_021D7BE4(void *);
s32 ov17_021D7C10(void *);

void ov17_021DD86C(UnkStruct_ov17_021DD86C *arg0) {
    ov17_021D78BC();
    ov17_021D7BE4(arg0);
    if (arg0->unk_254 != 0) {
        ov17_021D7C10(arg0);
    }
}
