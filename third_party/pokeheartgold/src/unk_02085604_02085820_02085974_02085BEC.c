#include "global.h"

#include "bg_window.h"
#include "obj_char_transfer.h"
#include "options.h"
#include "pm_string.h"
#include "sprite_system.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "unk_struct_02089688.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"

struct TextOBJ;

struct TouchHitboxController;

struct UnkStruct_02012744_t;

void sub_02086BB4(UnkStruct_02089688 *param0);

void sub_02086C8C(UnkStruct_02089688 *param0);

extern BOOL (*const _0210271C[4])(UnkStruct_02089688 *);

BOOL sub_02085BEC(UnkStruct_02089688 *param0);

BOOL sub_02085BEC(UnkStruct_02089688 *param0) {
    BOOL v0 = _0210271C[param0->unk_2C0](param0);

    sub_02086BB4(param0);
    sub_02086C8C(param0);
    SpriteSystem_DrawSprites(param0->unk_2EC.unk_08);

    return v0;
}
