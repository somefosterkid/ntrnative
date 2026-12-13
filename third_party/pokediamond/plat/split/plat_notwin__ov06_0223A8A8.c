/* ov06_0223A8A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "nnsys/fnd/allocator.h"
#include "sys_task.h"

#include "../notwin/ov06_0223A868.h"

void SysTask_Destroy(void *task);

void ov06_022396A0(void *arg0, FieldSystem *arg1, int arg2, int arg3);
void ov06_022396BC(void *arg0);
int ov06_02239728(void *arg0);
void ov06_0223A9B8(void *arg0, NNSFndAllocator *arg1, int arg2, fx32 arg3, fx32 arg4, fx32 arg5);

void ov06_0223A8A8(SysTask *arg0, UnkStruct_ov06_0223A8A8 *arg1)
{
    switch (arg1->unk_130) {
    case 0:
        ov06_022396A0(&arg1->unk_04, arg1->fieldSystem, 8, 8);
        arg1->unk_130++;
        break;
    case 1:
        ov06_022396BC(&arg1->unk_04);

        if (ov06_02239728(&arg1->unk_04) == 2) {
            arg1->unk_130++;
        }
        break;
    case 2:
        ov06_0223A9B8(&arg1->unk_40, &arg1->unk_11C, 4, arg1->unk_134, arg1->unk_138, arg1->unk_13C);
        arg1->unk_130++;
        break;
    case 3:
        arg1->unk_12C = 1;
        SysTask_Destroy(arg0);
        break;
    }
}
