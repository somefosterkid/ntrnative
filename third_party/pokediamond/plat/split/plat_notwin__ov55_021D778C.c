/* ov55_021D778C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/overlay_55.h"

s32 ov55_021D7720(void *);
s32 ov55_021D7AA4(s32);
s32 ov55_021D8140(void *);

void ov55_021D778C(UnkStruct_ov55_021D778C *arg0) {
    SetVBlankCallback(NULL, NULL);
    ov55_021D7720(arg0);
    ov55_021D8140(arg0);
    ov55_021D7AA4(arg0->unk_04);
}
