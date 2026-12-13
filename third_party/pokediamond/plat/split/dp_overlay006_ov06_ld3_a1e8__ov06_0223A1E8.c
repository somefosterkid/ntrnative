#include <nitro.h>
#include "notwin/ov06_02239CD0.h"

void *ov06_0223A75C(s32 param0);
void *ov06_0223B71C(s32 param0, s32 param1);
u64 ov06_0223A790(void *param0);
void ov06_0223B73C(void *param0, u32 param1);

void ov06_0223A1E8(s32 arg0, s32 arg1, UnkStruct_ov06_0223A1E8 *arg2)
{
    arg2->unk_08 = ov06_0223A75C(arg1);
    arg2->unk_0C = ov06_0223B71C(4, arg1);
    arg2->unk_00 = 0;
}

void ov06_0223A208(s32 arg0, s32 arg1, UnkStruct_ov06_0223A208 *arg2)
{
    ov06_0223B73C(arg2->unk_0C, (u32)(ov06_0223A790(arg2->unk_08) >> 32));
}
