#include "global.h"

#include "overlay_74_mystery_gift_link.h"

s32 ov74_02229DCC(void);

void ov74_02229DE0(int arg0, int arg1, void *arg2, void *arg3);

s32 ov74_02229DCC(void) {
    return 0x358;
}

extern UnkStruct_ov97_0223F1A4 *ov74_0223D0A4;

void *ov74_02229DD4(int param0, void *param1, int param2);

void *ov74_02229DD4(int param0, void *param1, int param2) {
    return &ov74_0223D0A4->unk_68;
}

void ov74_02229DE0(int arg0, int arg1, void *arg2, void *arg3) {
    ov74_0223D0A4->unk_3C1[arg0] = 1;
}
