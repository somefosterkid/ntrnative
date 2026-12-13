#include <nitro.h>

#include "narc.h"

void *ov05_021F5A20(void *param0, u32 param1, BOOL param2);

void *ov05_021F5AB8(void *param0, NARC *narc, u32 memberIndex, BOOL param3)
{
    void *v0 = ov05_021F5A20(param0, NARC_GetMemberSize(narc, memberIndex), param3);

    NARC_ReadWholeMember(narc, memberIndex, v0);
    return v0;
}
