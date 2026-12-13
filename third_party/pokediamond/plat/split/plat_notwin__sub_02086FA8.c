/* sub_02086FA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"

#include "../notwin/unk_02086FA8.h"

extern void (*const UNK_020FD118[])(UnkStruct_sub_02086FA8 *);

void sub_02086FA8(UnkStruct_sub_02086FA8 *param0) {
    UNK_020FD118[param0->unk_58](param0);
}
