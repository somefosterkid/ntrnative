#include "global.h"
#include "overlay_91_unk_struct_ov115_subs.h"

s32 ov91_0225D768(void *, s32, s32, s32);

void ov91_0225D694(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 ov91_0225D84C(UnkStruct_ov115_022615B0 *);
void ov91_0225D6A0(UnkStruct_ov115_02261574 *arg0);

void ov91_0225D694(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ov91_0225D768(arg0 + (arg1 << 6), arg1, arg2, arg3);
}

void ov91_0225D6A0(UnkStruct_ov115_02261574 *arg0) {
    s32 v0;
    UnkStruct_ov115_022615B0 *v1;

    v1 = arg0->unk_00;
    v0 = 0;
    do {
        ov91_0225D84C(v1);
        v0 += 1;
        v1++;
    } while (v0 < 4);
}
