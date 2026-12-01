#include "global.h"

#include "overlay_74_mystery_gift_link.h"

s32 ov74_02229DCC(void);

void ov74_02229DE0(s32 arg0);

s32 ov74_02229DCC(void) {
    return 0x358;
}

extern UnkStruct_ov97_0223F1A4 *ov74_0223D0A4;

void *ov74_02229DD4(void);

void *ov74_02229DD4(void) {
    return &ov74_0223D0A4->unk_68;
}

void ov74_02229DE0(s32 arg0) {
    ov74_0223D0A4->unk_3C1[arg0] = 1;
}
