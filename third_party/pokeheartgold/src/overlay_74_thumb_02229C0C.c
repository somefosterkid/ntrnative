#include "global.h"

#include "player_data.h"
#include "unk_02034354.h"
#include "unk_02035900.h"
#include "unk_02034B0C.h"
#include "overlay_74_mystery_gift_link.h"

extern UnkStruct_ov97_0223F1A4 *ov74_0223D0A4;

void ov74_02229C0C(void);

s32 ov74_02229BC0(s32 *, s16);
extern s32 ov74_02229C5C;
void ov74_02229C44(void);

void ov74_02229C0C(void) {
    BOOL BVar1;
    PlayerProfile *pPVar2;
    u32 a0;

    for (a0 = 0; (s32)a0 < 0x10; a0++) {
        if ((ov74_0223D0A4->unk_28[a0] == NULL) && (BVar1 = sub_020373B4((u16)a0), BVar1 == 1)) {
            pPVar2 = sub_02034818(a0);
            ov74_0223D0A4->unk_28[a0] = pPVar2;
        }
    }
}

void ov74_02229C44(void) {
    if (sub_02034DB8() != 0) {
        ov74_02229BC0(&ov74_02229C5C, 0);
    }
}
