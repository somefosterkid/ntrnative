#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "options.h"
#include "palette.h"
#include "pm_string.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_system.h"
#include "touchscreen.h"
#include "unk_struct_02089688.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"

struct FontOAM;

struct TouchScreenActions;

struct UnkStruct_02012744_t;



void sub_02085C20(UnkStruct_02089688 *param0);

void sub_02086328(UnkStruct_02089688 *param0);

BOOL sub_02085938(UnkStruct_02089688 *param0);

BOOL sub_02085938(UnkStruct_02089688 *param0) {
    switch (param0->unk_2C8) {
    case 0:
        if (IsPaletteFadeFinished() == TRUE) {
            param0->unk_2C8++;
        }
        break;
    default:
        sub_02086328(param0);
        TouchHitboxController_IsTriggered(param0->unk_2EC.unk_14);
        sub_02085C20(param0);
        break;
    }

    return 0;
}
