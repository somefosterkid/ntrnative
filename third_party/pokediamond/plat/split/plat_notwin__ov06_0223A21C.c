/* ov06_0223A21C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "nitro/fx/fx.h"
#include "nitro/rtc/common/type.h"

#include "../notwin/ov06_0223A1E8.h"

void ov06_0223A7AC(void *arg0, fx32 arg1, fx32 arg2, fx32 arg3);
void ov06_0223B744(void *arg0);
int ov06_0223A820(void *arg0);
int ov06_0223B810(void *arg0);
void ov06_0223A7DC(void *arg0);
void ov06_0223B814(void *arg0);
void ov06_0223A868(void *arg0);
void ov06_0223B768(void *arg0);

void ov06_0223A21C(void *arg0, FieldSystem *arg1, UnkStruct_ov06_0223A21C *arg2)
{
    VecFx32 target;
    int a;
    int b;

    switch (arg2->state) {
    case 0:
        Camera_GetLookAtCamTarget(&target, arg1->camera);
        ov06_0223A7AC(arg2->unk_08, target.x, target.y + 0x2000, target.z);
        ov06_0223B744(arg2->unk_0C);
        arg2->state++;
        break;
    case 1:
        a = ov06_0223A820(arg2->unk_08);
        b = ov06_0223B810(arg2->unk_0C);
        if (a == 2 && b == 2) {
            arg2->state++;
        }
        break;
    case 3:
        ov06_0223A7DC(arg2->unk_08);
        arg2->counter = 64;
        arg2->state++;
        break;
    case 4:
        arg2->counter--;
        if (arg2->counter == 0) {
            ov06_0223B814(arg2->unk_0C);
            arg2->state++;
        }
        break;
    case 5:
        a = ov06_0223A820(arg2->unk_08);
        b = ov06_0223B810(arg2->unk_0C);
        if (a == 5 && b == 4) {
            arg2->state++;
        }
        break;
    case 6:
        break;
    }

    ov06_0223A868(arg2->unk_08);
    ov06_0223B768(arg2->unk_0C);
}
