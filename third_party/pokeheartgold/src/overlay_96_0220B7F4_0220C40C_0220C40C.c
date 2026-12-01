#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220C004(UnkStruct_ov96_0220BE28 *arg0, Ov96PowerRaceEntry *arg1);

void ov96_0220C0DC(UnkStruct_ov96_0220BE28 *arg0, Ov96PowerRaceEntry *arg1);

void ov96_0220C3E0(UnkStruct_ov96_0220BE28 *arg0);

void ov96_0220C40C(UnkStruct_ov96_0220BE28 *arg0);

void ov96_0220C40C(UnkStruct_ov96_0220BE28 *arg0) {
    Ov96PowerRaceEntry *data;

    u32 idx;
    data = ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(arg0->course) + 0xF0);
    idx = arg0->a;
    if (arg0->cur == data[idx].val) {
        ov96_0220C004(arg0, &data[idx]);
    } else {
        ManagedSprite_SetDrawFlag(arg0->sprites[2], 0);
        ManagedSprite_SetDrawFlag(arg0->sprites[3], 0);
    }
    ov96_0220C0DC(arg0, &data[idx]);
    if (arg0->busy == 0 && arg0->cur != data[idx].val) {
        if (data[idx].val >= 3) {
            GF_AssertFail();
        }
        arg0->target = data[idx].val;
        ov96_0220C3E0(arg0);
    }
}
