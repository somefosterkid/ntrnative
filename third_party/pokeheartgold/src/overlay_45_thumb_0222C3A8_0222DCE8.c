#include "global.h"

#include "overlay_45_unk_struct_ov66_0223177_c_t.h"

s32 ov45_0222E03C(void *);

void ov45_0222DCE8(u8 *arg0);

void ov45_0222DCE8(u8 *arg0) {
    ov45_0222E03C(arg0 + 0x5C);
}

s32 ov45_0222DCF4(UnkStruct_ov66_0223177C_t *param0, UnkStruct_ov66_02231428 *param1);

s32 ov45_0222DCF4(UnkStruct_ov66_0223177C_t *param0, UnkStruct_ov66_02231428 *param1) {
    *param1 = param0->unk_00;
    return param0->unk_04;
}

s32 ov45_0222DECC(void *, u32);

s32 ov45_0222DCFC(void *arg0, u32 arg1);

s32 ov45_0222DCFC(void *arg0, u32 arg1) {
    return ov45_0222DECC(arg0 + 8, arg1);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
u32 ov45_0222DEE0(void *, u32);
#else
s32 ov45_0222DEE0(void *, u32);
#endif

u32 ov45_0222DD08(u8 *arg0, u32 arg1);

u32 ov45_0222DD08(u8 *arg0, u32 arg1) {
    return ov45_0222DEE0(arg0 + 8, arg1);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
BOOL ov45_0222DEF4(void *, u32);
#else
s32 ov45_0222DEF4(void *, u32);
#endif

BOOL ov45_0222DD14(u8 *arg0, u32 arg1);

BOOL ov45_0222DD14(u8 *arg0, u32 arg1) {
    return ov45_0222DEF4(arg0 + 8, arg1);
}

s32 ov45_0222DF14(u8 *arg0, u32 arg1);

s32 ov45_0222DD20(u8 *arg0, u32 arg1);

s32 ov45_0222DD20(u8 *arg0, u32 arg1) {
    return ov45_0222DF14(arg0 + 8, arg1);
}

s32 ov45_0222DF58(void *arg0, u32 arg1);

s32 ov45_0222DD2C(u8 *arg0, u32 arg1);

s32 ov45_0222DD2C(u8 *arg0, u32 arg1) {
    return ov45_0222DF58(arg0 + 8, arg1);
}

u16 ov45_0222DF50(void *);

u16 ov45_0222DD38(u8 *arg0);

u16 ov45_0222DD38(u8 *arg0) {
    return ov45_0222DF50(arg0 + 8);
}
