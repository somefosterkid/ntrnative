#include "global.h"

#include "overlay_112_ir_state.h"

// ov112_021E74A8 and ov112_021E7594 (asm-only on DS): PC form only. Set up the Pokewalker transfer
// buffers (ov112_021FFAA4.unk_44/48) and LZ-pack the three received blocks through ov112_021E5D8C.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov112_021E5D8C(u8 *arg0, u8 *arg1, u16 arg2, u8 *arg3);
s32 ov112_021E5EC4(u8 *, u8 *, u16);

s32 ov112_021E74A8(void *arg0, void *arg1, void *arg2);
void ov112_021E7594(void *arg0, void *arg1, void *arg2, void *arg3);

s32 ov112_021E74A8(void *arg0, void *arg1, void *arg2) {
    s32 temp_r2;

    ov112_021FFAA4.unk_10 = arg0;
    ov112_021FFAA4.unk_2C = arg1;
    ov112_021FFAA4.unk_30 = arg2;
    ov112_021FFB24.unk1C = 0x32;
    ov112_021FFB24.unk1D = 0x20;
    ov112_021E5EC4(0, 0, 0xD4C);
    ov112_021FFB24.unk3C = 0xB732U;
    ov112_021FFB24.unk3A = 0;
    temp_r2 = ov112_021FFB24.unk3C + 0x7F;
    ov112_021FFB24.unk38 = (s16)(temp_r2 / 0x80);
    if (ov112_021FFAA4.unk_48 != NULL) {
        ov112_021FFAA4.unk_4C = ov112_021FFAA4.unk_44;
        ov112_021FFAA4.unk_50 = ov112_021FFAA4.unk_48;
        ov112_021E5D8C(ov112_021FFAA4.unk_10, ov112_021FFAA4.unk_48, 0x8C50, ov112_021FFAA4.unk_44);
        ov112_021FFAA4.unk_54 = ov112_021FFAA4.unk_44 + 0x119;
        ov112_021FFAA4.unk_58 = ov112_021FFAA4.unk_48 + 0x119 * 0x80;
        ov112_021E5D8C(ov112_021FFAA4.unk_2C, ov112_021FFAA4.unk_58, 0x28BE, ov112_021FFAA4.unk_54);
        ov112_021FFAA4.unk_5C = ov112_021FFAA4.unk_54 + 0x52;
        ov112_021FFAA4.unk_60 = ov112_021FFAA4.unk_58 + 0x2900;
        ov112_021E5D8C(ov112_021FFAA4.unk_30, ov112_021FFAA4.unk_60, 0x224, ov112_021FFAA4.unk_5C);
    }
    return 0;
}

void ov112_021E7594(void *arg0, void *arg1, void *arg2, void *arg3) {
    s32 temp_r2;

    ov112_021FFAA4.unk_2C = arg0;
    ov112_021FFAA4.unk_30 = arg1;
    ov112_021FFAA4.unk_38 = arg2;
    ov112_021FFAA4.unk_34 = arg3;
    ov112_021FFB24.unk1C = 0x52;
    ov112_021FFB24.unk1D = 0x20;
    ov112_021E5EC4(0, 0, 0xD4C);
    ov112_021FFB24.unk3C = 0x382EU;
    ov112_021FFB24.unk3A = 0;
    temp_r2 = ov112_021FFB24.unk3C + 0x7F;
    ov112_021FFB24.unk38 = (s16)(temp_r2 / 0x80);
    if (ov112_021FFAA4.unk_48 != NULL) {
        ov112_021FFAA4.unk_54 = ov112_021FFAA4.unk_44 + 0x119;
        ov112_021FFAA4.unk_58 = ov112_021FFAA4.unk_48 + 0x119 * 0x80;
        ov112_021E5D8C(ov112_021FFAA4.unk_2C, ov112_021FFAA4.unk_58, 0x28BE, ov112_021FFAA4.unk_54);
        ov112_021FFAA4.unk_5C = ov112_021FFAA4.unk_54 + 0x52;
        ov112_021FFAA4.unk_60 = ov112_021FFAA4.unk_58 + 0x2900;
        ov112_021E5D8C(ov112_021FFAA4.unk_30, ov112_021FFAA4.unk_60, 0x224, ov112_021FFAA4.unk_5C);
    }
}
#endif
