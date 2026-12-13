/* sub_02060F9C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/struct_0202E7E4.h"
#include "struct_defs/tv.h"
#include "unk_0202E2CC.h"

void sub_02060F9C(TVBroadcast *arg0, u16 arg1) {
    UnkStruct_0202E7E4 *temp_r0;

    temp_r0 = sub_0202E7E4(arg0);
    temp_r0->unk_1F = 1;
    temp_r0->unk_22 = arg1;
}
