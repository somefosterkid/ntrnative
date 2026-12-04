#include "global.h"
#include "save.h"
#include "tv_broadcast.h"

struct TVBroadcast;

u32 sub_0202E41C(void);

void sub_0202E424(void *arg0);

u32 sub_0202E41C(void) {
    return sizeof(TVBroadcast);
}

void sub_0202E424(void *destp) {
    MIi_CpuClearFast(0U, destp, 0xBC8U);
    SaveSubstruct_UpdateCRC(0x17);
}
