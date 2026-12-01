#include "global.h"

#include "overlay_112_ir_state.h"
void ov112_021E5D8C(u8 *src, u8 *dest, u32 size, u8 *flags);
s32 ov112_021E5EC4(u8 *, u8 *, s32);

void ov112_021E7594(u8 * arg0, u8 * arg1, u8 * arg2, u8 * arg3) {
    ov112_021FFAA4.unk_2C = arg0;
    ov112_021FFAA4.unk_30 = arg1;
    ov112_021FFAA4.unk_38 = arg2;
    ov112_021FFAA4.unk_34 = arg3;
    ov112_021FFB24.unk1C = 0x52;
    ov112_021FFB24.unk1D = 0x20;
    ov112_021E5EC4(0, 0, 0xD4C);
    ov112_021FFB24.unk3C = 0x382E;
    ov112_021FFB24.unk3A = 0;
    ov112_021FFB24.unk38 = (ov112_021FFB24.unk3C + 0x7F) / 0x80;
    if (ov112_021FFAA4.unk_48 != NULL) {
        ov112_021FFAA4.unk_54 = ov112_021FFAA4.unk_44 + 0x119;
        ov112_021FFAA4.unk_58 = ov112_021FFAA4.unk_48 + 0x8C80;
        ov112_021E5D8C(ov112_021FFAA4.unk_2C, ov112_021FFAA4.unk_58, 0x28BE, ov112_021FFAA4.unk_54);
        ov112_021FFAA4.unk_5C = ov112_021FFAA4.unk_54 + 0x52;
        ov112_021FFAA4.unk_60 = ov112_021FFAA4.unk_58 + 0x2900;
        ov112_021E5D8C(ov112_021FFAA4.unk_30, ov112_021FFAA4.unk_60, 0x224, ov112_021FFAA4.unk_5C);
    }
}
