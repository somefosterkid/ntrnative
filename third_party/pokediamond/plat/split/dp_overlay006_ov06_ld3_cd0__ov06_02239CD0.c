#include <nitro.h>
#include "notwin/ov06_02239CD0.h"

u64 ov06_0223AD9C(void *param0);
void ov06_0223B93C(void *param0, u32 param1);

void ov06_02239CD0(s32 arg0, s32 arg1, UnkStruct_ov06_02239CD0 *arg2)
{
    u32 temp_r1;
    void *temp_r0;

    temp_r1 = (u32)(ov06_0223AD9C(arg2->unk_44) >> 32);
    temp_r0 = arg2->unk_50;
    if (temp_r0 != NULL) {
        ov06_0223B93C(temp_r0, temp_r1);
    }
}
