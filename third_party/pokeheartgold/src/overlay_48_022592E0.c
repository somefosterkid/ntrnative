#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "math_util.h"
#include "options.h"
#include "overlay_48.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "overlay_45_wifi_plaza_system.h"
#include "overlay_48_unk_struct_ov69_0225ddc8.h"
#include "msgdata.h"
#include "yes_no_prompt.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"
#include "overlay_48_unk_struct_ov69_0225ce64.h"

struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
struct WiFiHistory;
struct YesNoPrompt;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
typedef struct WiFiHistory WiFiHistory;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
u32 ov48_02259B10(const UnkStruct_ov69_0225CA7C *param0, u16 param1, u16 param2);
void ov48_02259B3C(const UnkStruct_ov69_0225CA7C *param0, VecFx32 *param1, int param2);
u32 ov48_02259BBC(const UnkStruct_ov69_0225CA7C *param0);

u32 ov48_0225932C(const UnkStruct_ov69_0225CE64 *param0, u32 param1, UnkStruct_ov66_02231428 param2);

u32 ov48_022592E0(const VecFx32 *param0, const VecFx32 *param1) {
    s32 v0, v1;
    u32 v2;

    v0 = (((param0->x - param1->x) < 0) ? (-(param0->x - param1->x)) : (param0->x - param1->x));
    v1 = (((param0->y - param1->y) < 0) ? (-(param0->y - param1->y)) : (param0->y - param1->y));

    if (v0 > GF_DegreeToSinCosIdxNoWrap(180)) {
        v0 = 0xffff - v0;
    }

    if (v1 > GF_DegreeToSinCosIdxNoWrap(180)) {
        v1 = 0xffff - v1;
    }

    v2 = FX_Sqrt(((v0 * v0) + (v1 * v1)) << 12) >> 12;

    return v2;
}

u32 ov48_0225932C(const UnkStruct_ov69_0225CE64 *param0, u32 param1, UnkStruct_ov66_02231428 param2) {
    s32 v0;
    u16 v1;
    VecFx32 v2;
    VecFx32 v3;
    int v4;

    v0 = param2.unk_00_val2_unk_00 - 4;
    v4 = ov48_02259B10(&param0->unk_288, 219, 3);

    ((v4 < ov48_02259BBC(&param0->unk_288)) ? (void)0 : GF_AssertFail());

    ov48_02259B3C(&param0->unk_288, &v2, v4);
    ov48_02259B3C(&param0->unk_288, &v3, param1);

    v1 = v2.y - v3.y;
    v0 += (v1 * 24) / 0xffff;

    if (v0 < 0) {
        v0 += 24;
    }

    if (v0 >= 24) {
        v0 %= 24;
    }

    return v0;
}
