/* ov06_0223AA78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_0223AA78.h"

void ov06_0223A3A4(UnkStruct_ov06_0223AA78_1 *arg0);
void ov06_0223A3C0(UnkStruct_ov06_0223AA78_2 *arg0, int arg1);
void ov06_0223A660(void *arg0);

void ov06_0223AA78(UnkStruct_ov06_0223AA78 *arg0, int arg1)
{
    int i;
    ov06_0223A3A4(&arg0->unk_78);
    for (i = 0; i < 2; i++) {
        ov06_0223A3C0(&arg0->unk_88[i], arg1);
    }
    ov06_0223A660(arg0->unk_B0);
    memset(arg0, 0, sizeof(UnkStruct_ov06_0223AA78));
}
