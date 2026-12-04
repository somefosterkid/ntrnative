#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_mon_icon_work.h"
#include "overlay_96_ov96_rower_work.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"

// Asm-only on the DS (asm/overlay_96_021FD128_021FDE7C_021FE550_021FEECC.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021FEBF0(void *param_1, Ov96Rower *param_2, VecFx32 *param_3, u32 param_4, u8 param_5, PokeathlonTally *param_6, s32 param_7, s32 param_8);
void ov96_021FED3C(Ov96Rower *param_1, VecFx32 *param_2, u32 param_3, s32 param_4, PokeathlonTally *param_5, s32 param_6, u32 param_7);
void ov96_021FEE60(Ov96Rower *arg0, s32 arg1, s32 arg2, PokeathlonTally *arg3, s32 arg4, s32 arg5);
void ov96_021FEECC(Ov96MonIconWork *icons, Ov96Rower *rower, VecFx32 *pos, PokeathlonTally *tally, s32 idx, s32 sub, PokeathlonTally *input, s32 isFirst, s32 isSelf, s32 isCpu);

void ov96_021FEECC(Ov96MonIconWork *icons, Ov96Rower *rower, VecFx32 *pos, PokeathlonTally *tally, s32 idx, s32 sub, PokeathlonTally *input, s32 isFirst, s32 isSelf, s32 isCpu) {
    VecFx32 out;
    s32 outX;
    s32 outY;
    s32 changed = 0;
    u8 mode = (tally->u8s[0x1D] >> (idx * 2)) & 3;
    s32 flag;

    if (rower->unk9F != mode) {
        rower->unk9F = mode;
        rower->unkA0 = 0;
        changed = 1;
    }
    ov96_021EB0A4(rower->unk00[sub], pos->x / 0x1000, pos->y / 0x1000, &outX, &outY);
    out.x = outX << 12;
    out.y = outY << 12;
    out.z = 0;
    flag = (isFirst != 0 && isCpu != 0) ? 1 : 0;
    switch (rower->unk9F) {
    case 1:
        ov96_021FEBF0(icons, rower, &out, idx, sub, input, flag, isSelf);
        break;
    case 2:
        ov96_021FED3C(rower, &out, idx, sub, input, flag | isSelf, isSelf);
        break;
    case 0:
        if (changed != 0) {
            ov96_021FEE60(rower, idx, sub, input, flag | isSelf, isSelf);
        }
        ov96_021EB588(rower->unk70, &out);
        break;
    }
}
#endif
