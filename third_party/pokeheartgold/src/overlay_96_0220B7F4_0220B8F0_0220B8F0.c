#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_021EAC5C(Ov96SpriteSetElem *elem, int animId);

void ov96_0220B8F0(UnkStruct_ov96_0220B7F4 *arg0);

void ov96_0220B8F0(UnkStruct_ov96_0220B7F4 *arg0) {
    s32 sp0;
    SysTask *temp_r0_2;
    s32 var_r4;
    UnkStruct_ov96_0220BE28 *var_r6;

    sp0 = 0;
    var_r6 = arg0->panels;
    for (; sp0 < 3; sp0++) {
        ov96_021EAC5C(var_r6->elems[var_r6->cur], 0xC);
        temp_r0_2 = var_r6->task;
        if (temp_r0_2 != NULL) {
            SysTask_Destroy(temp_r0_2);
            var_r6->task = NULL;
        }
        for (var_r4 = 0; var_r4 < 6; var_r4++) {
            ManagedSprite_SetAnimateFlag(var_r6->sprites[var_r4], 0);
        }
        var_r6++;
    }
}
