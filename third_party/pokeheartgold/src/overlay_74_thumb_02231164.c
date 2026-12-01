#include "global.h"

#include "overlay_74_wifi_state.h"

void *ov74_02231154(void);

void ov74_02231164(void);

u32 ov74_022311D8(void);

void ov74_02231164(void) {
    void *dest;

    dest = ov74_02231154();
    MI_CpuFill8(dest, 0U, 0x1C4U);
    *(s16 *)((u8 *)dest + 0x1C0) = 0x118;
}

UnkStruct_ov97_0223222C *ov74_0223105C(void);

UnkStruct_ov97_02232AC8 *ov74_02231184(void);

UnkStruct_ov97_02232AC8 *ov74_02231184(void) {
    return &ov74_0223105C()->unk_254;
}

void ov74_02231194(void);

void ov74_02231194(void) {
    ov74_02231184()->unk_18 = 0;
}

s32 ov74_022311A0(void);

s32 ov74_022311A0(void) {
    return ov74_0223105C()->unk_04;
}

u8 ov74_022311AC(void);

u8 ov74_022311AC(void) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    return ov74_0223105C()->unk_40.unk_00.unk_00.unk_00_0;
#else
    return (u8) * (s32 *)((u8 *)ov74_0223105C() + 0x40);
#endif
}

u32 ov74_022311BC(void);

u32 ov74_022311BC(void) {
    return ov74_0223105C()->unk_40.unk_00.unk_00.unk_00_8;
}

u32 ov74_022311CC(void);

u32 ov74_022311CC(void) {
    return ov74_0223105C()->unk_40.unk_00.unk_04.unk_00_16;
}

u32 ov74_022311D8(void) {
    return sizeof(UnkStruct_ov97_02233268);
}
