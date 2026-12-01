#include "global.h"

#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220C0DC(UnkStruct_ov96_0220BE28 *arg0, Ov96PowerRaceEntry *arg1);

void ov96_0220C0DC(UnkStruct_ov96_0220BE28 *arg0, Ov96PowerRaceEntry *arg1) {
    int new_var;
    ManagedSprite *temp_r0_2;
    unsigned int temp_r1;
    s32 temp_r4;
    u32 temp_r0;
    temp_r0 = arg1->shown;
    if (arg0->shown != temp_r0) {
        temp_r1 = temp_r0 % 10U;
        temp_r4 = temp_r1 >> 1;
        new_var = 0xC - temp_r4;
        temp_r0_2 = arg0->sprites[0];
        if (temp_r1 != 0) {
            ManagedSprite_SetAnimNoRestart(arg0->sprites[0], new_var);
        } else {
            ManagedSprite_SetAnimNoRestart(arg0->sprites[0], 0xD);
        }
        ManagedSprite_SetPositionXY(arg0->sprites[1], (s16)((arg0->b << 6) + 0x48), (s16)((temp_r4 * 3) + 0x30));
        ManagedSprite_SetAnim(arg0->sprites[1], 5);
        ManagedSprite_SetDrawFlag(arg0->sprites[1], 1);
        arg0->shown = arg1->shown;
    }
}
