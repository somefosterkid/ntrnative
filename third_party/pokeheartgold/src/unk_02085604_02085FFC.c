#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "options.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "unk_struct_02089688.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"

struct TextOBJ;
struct TouchHitboxController;
struct UnkStruct_02012744_t;
int sub_02086D98(int param0, BOOL param1);

void sub_02085FFC(UnkStruct_02089688 *param0);

void sub_02085FFC(UnkStruct_02089688 *param0) {
    int v0;
    int v1;
    int v2;

    param0->unk_268[0].unk_00 = 1;
    param0->unk_268[0].unk_14.unk_04 = 0;

    if (param0->unk_2D4 == 0) {
        v0 = param0->unk_214[0].unk_00 = param0->unk_2D0 - 1;
        v2 = param0->unk_00[v0].unk_04;

        param0->unk_3AC.unk_00 = 1;
        param0->unk_3AC.unk_04 = v2;
        param0->unk_3AC.unk_08 = 1;

        return;
    }

    v0 = param0->unk_214[0].unk_00;
    param0->unk_00[v0].unk_00 = 0;

    ManagedSprite_SetAnim(param0->unk_00[v0].unk_0C, sub_02086D98(param0->unk_00[v0].unk_00, param0->unk_00[v0].unk_08));
    v1 = param0->unk_00[v0].unk_04;

    if (v0 > param0->unk_3F0) {
        v0--;
        ManagedSprite_SetAnim(param0->unk_00[v0].unk_0C, sub_02086D98(param0->unk_00[v0].unk_00, param0->unk_00[v0].unk_08));

        v2 = param0->unk_00[v0].unk_04;

        if (v1 != v2) {
            param0->unk_3AC.unk_00 = 1;
            param0->unk_3AC.unk_04 = v2;
            param0->unk_3AC.unk_08 = 1;
        } else {
            param0->unk_3AC.unk_00 = 2;
            param0->unk_3AC.unk_04 = v0;
        }
    }
}
