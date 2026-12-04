#include "global.h"

#include "save.h"
#include "tv_broadcast.h"

void sub_0202E474(TVBroadcast *);

void sub_0202E43C(TVBroadcast *param_1);

s32 sub_0202E48C(TVBroadcast *, s8);
s32 sub_0202E498(TVBroadcast *);
void sub_0202E474(TVBroadcast *arg0);

void sub_0202E43C(TVBroadcast *param_1) {
    MIi_CpuClearFast(0, (void *)param_1->unk_0C, sizeof(param_1->unk_0C));
    MIi_CpuClearFast(0, (void *)param_1->unk_CC, sizeof(param_1->unk_CC));
    MIi_CpuClearFast(0, (void *)param_1->unk_18C, sizeof(param_1->unk_18C));
    sub_0202E474(param_1);
    SaveSubstruct_UpdateCRC(0x17);
    return;
}

void sub_0202E474(TVBroadcast *arg0) {
    sub_0202E48C(arg0, 0);
    sub_0202E498(arg0);
    SaveSubstruct_UpdateCRC(0x17);
}
