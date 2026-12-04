#include "global.h"

#include "overlay_48.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
u32 ov48_02259B10(const UnkStruct_ov69_0225CA7C *, u16, u16);
#else
u32 ov48_02259B10(const UnkStruct_ov69_0225CA7C *, s32, s32);
#endif

void ov48_02259B3C(const UnkStruct_ov69_0225CA7C *, VecFx32 *, int);

u32 ov48_02259B68(const UnkStruct_ov69_0225CA7C *, int);

u32 ov48_02259BBC(const UnkStruct_ov69_0225CA7C *arg0);

u32 ov48_02259AD0(const UnkStruct_ov69_0225CA7C *arg0, s32 arg1, s32 arg2, VecFx32 *arg3) {
    VecFx32 *v1;
    s32 v0;
    s32 v2;
    s32 v3;
    s32 v4;

    v0 = arg2;
    v1 = arg3;
    v4 = 3;
    v3 = ov48_02259BBC(arg0);
    v2 = ov48_02259B10(arg0, arg1, arg2);
    if (v2 < v3) {
        v4 = ov48_02259B68(arg0, v2);
        ov48_02259B3C(arg0, v1, v2);
    }
    return v4;
}
