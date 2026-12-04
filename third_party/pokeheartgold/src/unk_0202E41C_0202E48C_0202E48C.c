#include "global.h"

#include "save.h"
#include "tv_broadcast.h"

void sub_0202E48C(TVBroadcast *arg0, s8 arg1);

void sub_0202E48C(TVBroadcast *arg0, s8 arg1) {
    arg0->programFinished = arg1;
    SaveSubstruct_UpdateCRC(0x17);
}
