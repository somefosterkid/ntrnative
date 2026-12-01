#include "global.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"


#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_021E8228.c (tools/pokehg_abi.py)
void ov96_021E8228(PokeathlonCourseData *param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_5);
#else
void ov96_021E8228(PokeathlonCourseData *param_1, u32 param_2, u8 param_3, s32 param_4, u32 param_5);
#endif

void ov96_0220C7FC(UnkStruct_ov96_0220B9A8 *param_1);

void ov96_0220C578(UnkStruct_ov96_0220B9A8 *p, u32 param_2);

void ov96_0220C578(UnkStruct_ov96_0220B9A8 *p, u32 param_2) {
    s32 v;
    switch (param_2) {
    case 2:
        ov96_021E8228(p->course, ov96_021E5F24(p->course) & 0xff, p->sel, 1, 1);
        p->slots[p->sel].raw &= 0xFC03FFFF;
        p->cnt40 = 0;
        break;
    case 3:
        ov96_021E8228(p->course, ov96_021E5F24(p->course) & 0xff, p->sel, 7, 1);
        p->cnt = 0;
        v = p->val - 10;
        if (v > 100) {
            v = 100;
        } else if (v < 0) {
            v = 0;
        }
        p->val = v;
        if (p->flag != 0) {
            ov96_0220C7FC(p);
        }
        p->sel = p->sel + 1;
        if (p->sel >= 3) {
            p->sel = 0;
        }
        break;
    }
    p->mode = param_2;
    p->state = 0;
    p->phase = 0;
}
