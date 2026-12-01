#include "global.h"
#include "overlay_74_mystery_gift_link.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
void sub_02037E1C(s8 arg0);
#else
void sub_02037E1C(u8 arg0);
#endif

extern UnkStruct_ov97_0223F1A4 *ov74_0223D0A4;

void ov74_02229BC0(void (*func)(void), s16 arg1);

void ov74_02229C80(void);

void ov74_02229C60(void);

void ov74_02229C60(void) {
    sub_02037E1C(ov74_0223D0A4->unk_27);
    ov74_02229BC0(ov74_02229C80, 0);
}
