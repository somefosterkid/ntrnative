#include "global.h"

#include "overlay_74_wifi_state.h"

void *ov74_02231054(void);

UnkStruct_ov97_0223222C *ov74_0223105C(void);

void ov74_022310B8(s16 arg0);

WMscanParam *ov74_022310C4(void);
u32 ov74_022310D0(void);
u32 ov74_022310DC(void);
void *ov74_022310E8(void);
void *ov74_022310F4(void);
WMbssDesc *ov74_02231100(void);
void ov74_0223110C(s16 arg0);
BOOL ov74_02231118(void);

void ov74_02231124(BOOL arg0);
void ov74_02231130(BOOL arg0);

void ov74_0223113C(BOOL arg0);

void ov74_022310B8(s16 arg0) {
    *(s16 *)((u8 *)(ov74_02231054()) + 0x32) = arg0;
}

WMscanParam *ov74_022310C4(void) {
    return ov74_0223105C()->unk_24;
}

u32 ov74_022310D0(void) {
    return ov74_0223105C()->unk_2C;
}

u32 ov74_022310DC(void) {
    return ov74_0223105C()->unk_30;
}

void *ov74_022310E8(void) {
    return ov74_0223105C()->unk_38;
}

void *ov74_022310F4(void) {
    return ov74_0223105C()->unk_3C;
}

WMbssDesc *ov74_02231100(void) {
    return ov74_0223105C()->unk_28;
}

void ov74_0223110C(s16 arg0) {
    ov74_0223105C()->unk_0C = arg0;
}

BOOL ov74_02231118(void) {
    return ov74_0223105C()->unk_14;
}

void ov74_02231124(BOOL arg0) {
    ov74_0223105C()->unk_14 = arg0;
}

void ov74_02231130(BOOL arg0) {
    ov74_0223105C()->unk_18 = arg0;
}

void ov74_0223113C(BOOL arg0) {
    ov74_0223105C()->unk_20 = arg0;
}
