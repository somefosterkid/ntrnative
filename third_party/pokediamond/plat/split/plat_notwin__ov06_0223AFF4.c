/* ov06_0223AFF4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"

#include "../notwin/ov06_0223AFD0.h"

BOOL ov06_0223A3DC(Easy3DAnim *arg0);
BOOL ov06_0223A35C(UnkStruct_ov06_0223AFF4_tracker *arg0, s32 arg1);
void ov06_0223A418(Easy3DObject *arg0, fx32 arg1, fx32 arg2, fx32 arg3);
void ov06_0223A408(Easy3DObject *arg0, BOOL arg1);
void ov06_0223B090(UnkStruct_ov06_0223AFF4 *arg0);

int ov06_0223AFF4(UnkStruct_ov06_0223AFF4 *arg0)
{
    int i;
    BOOL done;

    switch (arg0->state) {
    case 0:
        for (i = 0; i < 4; i++) {
            done = ov06_0223A3DC(&arg0->unk_88[i]);
        }

        if (done == 1) {
            arg0->state++;
        }
        break;
    case 1:
        break;
    case 2:
        arg0->unk_EC++;
        done = ov06_0223A35C(&arg0->unk_DC, arg0->unk_EC);
        ov06_0223A418(&arg0->unk_00, arg0->unk_DC.value, arg0->unk_DC.value, arg0->unk_DC.value);

        if (done == 1) {
            arg0->state++;
            ov06_0223A408(&arg0->unk_00, 0);
        }
        break;
    case 3:
        break;
    }

    ov06_0223B090(arg0);
    return arg0->state;
}
